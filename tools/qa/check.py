#!/usr/bin/env python3
"""Quality checks for a change, compared with its base.

Every check runs on the working tree (HEAD plus uncommitted changes) and on
the base commit, and fails only on problems the change introduces. Problems
already present in the base are counted, and listed with --show-inherited.

Checks that need only the compilers (no game files):
  diagnostics  compiler warnings and errors with extra warning flags, and
               calls without a prototype in C units (-requireprotos)
  symbols      each compiled object against symbols.txt and splits.txt:
               scope (static or global), names missing from symbols.txt,
               definitions outside the unit's address range, functions out of
               address order, and undefined names that nothing provides
  format       clang-format (the major version pinned in tools/qa/requirements.txt)
               on the changed files under src/ and include/
  lint         tools/qa/lint.py on the lines added

Checks that need the game files (--with-dol):
  regressions  objdiff report of the base against the change: a function that
               was 100% and no longer is, or a unit that loses matched or
               linked code or data, fails
  apply        `dtk dol apply`: symbols.txt must already agree with the names,
               sizes and scopes of the linked objects

Usage:
  python tools/qa/check.py [--base REF] [--with-dol] [--only CHECK,...]
                           [--configure-args "ARGS"] [--show-inherited]
  python tools/qa/check.py --base none     report everything, compare nothing

The base defaults to the merge base of HEAD and origin/main. The base tree is
checked out in build/qa/base. When the game files are in orig/, both trees are
split before anything is compiled, for the headers config.yml extracts from
the game; without them, units that include such a header do not compile in
either tree. Exit status: 0 when the change adds no problem,
1 otherwise.
"""

from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, Iterator, List, Optional, Set, Tuple
import argparse
import dataclasses
import hashlib
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
import sysconfig

ROOT = Path(__file__).resolve().parents[2]
QA_DIR = ROOT / "build" / "qa"
VERSION = "RPBP01"

# Warnings that point at real defects and stay quiet on correct original code.
# `-W all` is not used: it reports every implicit integer conversion, which
# the original code is full of. None of these flags changes the object code.
WARNING_FLAGS = [
    "-w missingreturn,hidevirtual,possible,unusedexpr,filecaps,sysfilecaps,tokenpasting",
]
# Compiler intrinsics: -requireprotos reports them, but they need no declaration.
INTRINSICS = {
    "__abs",
    "__labs",
    "__fabs",
    "__fabsf",
    "__fnabs",
    "__fnabsf",
    "__cntlzw",
    "__rlwinm",
    "__rlwimi",
    "__rlwnm",
    "__lhbrx",
    "__lwbrx",
    "__sthbrx",
    "__stwbrx",
    "__dcbf",
    "__dcbi",
    "__dcbst",
    "__dcbt",
    "__dcbtst",
    "__dcbz",
    "__eieio",
    "__isync",
    "__sync",
    "__mulhw",
    "__mulhwu",
    "__fmadd",
    "__fmadds",
    "__fmsub",
    "__fmsubs",
    "__fnmadd",
    "__fnmadds",
    "__fnmsub",
    "__fnmsubs",
    "__fres",
    "__frsqrte",
    "__fsel",
    "__fsels",
    "__setflm",
    "__mffs",
    "__mtfsf",
    "__mtfsfi",
    "__mtfsb0",
    "__mtfsb1",
    "__alloca",
    "__memcpy",
}
REQUIREMENTS = ROOT / "tools" / "qa" / "requirements.txt"
FORMAT_PATHS = ["src", "include"]
SOURCE_SUFFIXES = {".c", ".cpp", ".cp", ".h", ".hpp", ".inc"}
ALL_CHECKS = ["diagnostics", "symbols", "format", "lint", "regressions", "apply"]
DOL_CHECKS = {"regressions", "apply"}
# Helpers made by the DECOMP_FORCE_* macros of include/decomp.h: they only
# pull literals or functions into the object, and the linker strips them.
FORCE_HELPER = re.compile(r"^(FORCE(ACTIVE|LITERAL|DTOR)\w*|fake_function)$")
FORCE_EXPANSION = re.compile(r"LINE__\)\(\)\s*\{")  # the compiler may cut the start
# Undefined names the linker provides itself.
LINKER_NAMES = re.compile(
    r"^(_SDA2?_BASE_|_stack_(addr|end)|_db_stack_(addr|end)|"
    r"__ArenaLo|__ArenaHi|_f_\w+|_e_\w+|__(init|fini)_\w+_table)$"
)


# --------------------------------------------------------------------------
# Results


@dataclass(frozen=True)
class Issue:
    check: str
    key: Tuple[str, ...]  # identifies the problem in both trees
    message: str
    path: str = ""
    line: int = 0
    detail: str = ""  # pairs an issue with the same one in the base first


@dataclass
class CheckResult:
    name: str
    new: List[Issue] = field(default_factory=list)
    inherited: List[Issue] = field(default_factory=list)
    notes: List[str] = field(default_factory=list)
    skipped: Optional[str] = None
    failed: bool = False  # the check itself could not run


def compare(name: str, head: List[Issue], base: Optional[List[Issue]]) -> CheckResult:
    """Issues of the head that the base does not have, counting repeats.

    Issues with the same key are paired by detail first, so that when a file
    gains a problem the new one is reported rather than an old one."""
    result = CheckResult(name)
    if base is None:
        result.new = list(head)
        return result
    remaining = Counter(issue.key for issue in base)
    details = Counter((issue.key, issue.detail) for issue in base)
    unpaired = []
    for issue in head:
        if details[(issue.key, issue.detail)] > 0:
            details[(issue.key, issue.detail)] -= 1
            remaining[issue.key] -= 1
            result.inherited.append(issue)
        else:
            unpaired.append(issue)
    for issue in unpaired:
        if remaining[issue.key] > 0:
            remaining[issue.key] -= 1
            result.inherited.append(issue)
        else:
            result.new.append(issue)
    return result


# --------------------------------------------------------------------------
# Trees


def run(
    cmd: List[str], cwd: Path, check: bool = True, **kwargs
) -> subprocess.CompletedProcess:
    return subprocess.run(
        cmd, cwd=cwd, check=check, text=True, capture_output=True, **kwargs
    )


def git(*args: str, cwd: Path = ROOT) -> str:
    return run(["git", *args], cwd).stdout.strip()


def resolve_base(base: Optional[str]) -> Optional[str]:
    if base == "none":
        return None
    if (
        base is None or base == "" or set(base) == {"0"}
    ):  # a new branch has no "before" commit
        try:
            return git("merge-base", "HEAD", "origin/main")
        except subprocess.CalledProcessError:
            sys.exit("error: no merge base with origin/main; pass --base")
    try:
        return git("rev-parse", "--verify", base + "^{commit}")
    except subprocess.CalledProcessError:
        sys.exit(f"error: unknown base {base}")


def checkout_base(sha: str) -> Path:
    path = QA_DIR / "base"
    if path.exists():
        try:
            same = git("rev-parse", "HEAD", cwd=path) == sha
            clean = git("status", "--porcelain", "--untracked-files=no", cwd=path) == ""
        except subprocess.CalledProcessError:
            same = clean = False
        if same and clean:
            return path
        unlink_orig(path)
        run(["git", "worktree", "remove", "--force", str(path)], ROOT, check=False)
        shutil.rmtree(path, ignore_errors=True)
        run(["git", "worktree", "prune"], ROOT)
    QA_DIR.mkdir(parents=True, exist_ok=True)
    run(["git", "worktree", "add", "--detach", str(path), sha], ROOT)
    return path


def is_link(path: Path) -> bool:
    """A symbolic link, or a junction (Windows only)."""
    return path.is_symlink() or (os.name == "nt" and path.is_junction())


def link_orig(source: Path, target: Path) -> None:
    """Make `target` stand for the game file or folder `source`. Windows allows
    symbolic links only in Developer Mode or an elevated shell; without them a
    folder gets a junction and a file a hard link, and a copy is the last
    resort."""
    try:
        target.symlink_to(source, target_is_directory=source.is_dir())
        return
    except OSError:
        if os.name != "nt":
            raise
    if source.is_dir():
        junction = ["cmd", "/c", "mklink", "/J", str(target), str(source)]
        if run(junction, ROOT, check=False).returncode == 0:
            return
        print(f"note: copying {source} to {target}")
        shutil.copytree(source, target)
        return
    try:
        os.link(source, target)
    except OSError:
        print(f"note: copying {source} to {target}")
        shutil.copy2(source, target)


def unlink_orig(tree_root: Path) -> None:
    """Remove what link_orig put in a tree's orig/, without following links,
    so that deleting the tree can never reach the game files in the real
    orig/."""
    folder = tree_root / "orig" / VERSION
    if is_link(folder) or not folder.is_dir():
        return
    for entry in folder.iterdir():
        if entry.name == ".gitkeep":
            continue
        if is_link(entry) and os.name == "nt" and entry.is_dir():
            os.rmdir(entry)  # removes a Windows folder link, not its contents
        elif is_link(entry) or entry.is_file():
            entry.unlink()  # a link, a hard link or a copy
        elif entry.is_dir():
            shutil.rmtree(entry)  # a copy


@dataclass
class Tree:
    label: str
    root: Path
    tools: dict
    units: List[dict]

    @property
    def out(self) -> Path:
        return QA_DIR / self.label


def load_tree(label: str, root: Path, configure_args: List[str]) -> Tree:
    output = QA_DIR / f"{label}-units.json"
    output.parent.mkdir(parents=True, exist_ok=True)
    script = ROOT / "tools" / "qa" / "units.py"
    result = run(
        [sys.executable, str(script), str(output), *configure_args], root, check=False
    )
    if result.returncode != 0:
        sys.exit(
            f"error: could not read the units of {root}:\n{result.stdout}{result.stderr}"
        )
    data = json.loads(output.read_text())
    (root / "build" / VERSION / "include").mkdir(parents=True, exist_ok=True)
    return Tree(label, root, data["tools"], data["units"])


def configure_args_for_base(head: Tree, configure_args: List[str]) -> List[str]:
    """Point the base at the head's compilers and binutils, so the base tree
    needs no download."""
    args = list(configure_args)
    if "--compilers" not in args:
        args += ["--compilers", head.tools["compilers"]]
    if "--binutils" not in args:
        args += ["--binutils", head.tools["binutils"]]
    return args


# --------------------------------------------------------------------------
# Compiling


@dataclass
class Diagnostic:
    path: str
    line: int
    kind: str  # "Warning" or "Error"
    message: str
    text: str  # the source line, stripped
    marked: str = ""  # the part of the line the compiler points at


MESSAGE_START = "### mwcceppc.exe Compiler:"
NOISE = ("Too many errors", "Errors caused tool", "User break")


def parse_diagnostics(output: str, root: Path) -> List[Diagnostic]:
    """Parse mwcc messages:

    ### mwcceppc.exe Compiler:
    #    File: libs\\RVL_SDK\\src\\os\\OSReset.c
    # ---------------------------------------
    #     250:     void *buf;
    # Warning:          ^
    #   (10185) variable 'buf' is not initialized before being used

    Later messages for the same file leave out the File line."""
    diagnostics = []
    path = ""
    for block in output.split(MESSAGE_START)[1:]:
        lines = [
            line[1:] if line.startswith("#") else line for line in block.splitlines()
        ]
        line_number, source, kind, marked, message = 0, "", "", "", []
        for index, line in enumerate(lines):
            location = re.match(r"\s*(?:File|In):\s*(.+?)\s*$", line)
            if location:
                path = normalize_path(location.group(1), root)
                continue
            match = re.match(r"\s*(\d+):\s?(.*)$", line)
            if match:
                line_number, source = int(match.group(1)), line
                continue
            match = re.match(r"\s*(Warning|Error)\s*:", line)
            if match:
                kind = match.group(1)
                carets = re.search(r"\^+", line[match.end() :])
                if carets:
                    start = match.end() + carets.start()
                    marked = source[start : start + len(carets.group())].strip()
                message = [
                    m.strip()
                    for m in lines[index + 1 :]
                    if m.strip() and not m.strip().startswith(NOISE)
                ]
                break
        if kind:
            text = re.sub(r"^\s*\d+:\s?", "", source).strip()
            diagnostics.append(
                Diagnostic(path, line_number, kind, " ".join(message), text, marked)
            )
    return diagnostics


def normalize_path(path: str, root: Path) -> str:
    path = path.replace("\\", "/")
    try:
        return (
            Path(path).resolve().relative_to(root.resolve()).as_posix()
            if Path(path).is_absolute()
            else path
        )
    except ValueError:
        return path


@dataclass
class CompileResult:
    unit: dict
    object_path: Optional[Path]
    diagnostics: List[Diagnostic]
    failed: bool


def compile_command(
    tree: Tree, unit: dict, flags: List[str], output: Path
) -> List[str]:
    command = []
    if tree.tools["wrapper"]:
        command.append(tree.tools["wrapper"])
    if unit["shift_jis"]:
        command.append(tree.tools["sjiswrap"])
    command.append(unit["compiler"])
    for flag in flags:
        command += shlex.split(flag)
    return command + ["-c", unit["source"], "-o", str(output)]


def compile_unit(tree: Tree, unit: dict) -> CompileResult:
    base_flags = [f for f in unit["cflags"] if not f.startswith("-maxerrors")] + [
        "-maxerrors 0"
    ]
    stem = tree.out / "obj" / unit["name"]
    stem.parent.mkdir(parents=True, exist_ok=True)
    object_path = stem.with_suffix(".o")
    object_path.unlink(missing_ok=True)

    result = run(
        compile_command(tree, unit, base_flags + WARNING_FLAGS, object_path),
        tree.root,
        check=False,
    )
    diagnostics = parse_diagnostics(result.stdout + result.stderr, tree.root)
    failed = result.returncode != 0 or not object_path.exists()
    if failed and not any(d.kind == "Error" for d in diagnostics):
        diagnostics.append(
            Diagnostic(
                unit["source"],
                0,
                "Error",
                "compilation failed: " + (result.stdout + result.stderr).strip()[-300:],
                "",
            )
        )

    if unit["source"].endswith(".c") and not failed:
        protos_path = stem.with_suffix(".protos.o")
        result = run(
            compile_command(tree, unit, base_flags + ["-requireprotos"], protos_path),
            tree.root,
            check=False,
        )
        protos_path.unlink(missing_ok=True)
        for diagnostic in parse_diagnostics(result.stdout + result.stderr, tree.root):
            if "prototype" not in diagnostic.message or diagnostic.marked in INTRINSICS:
                continue
            if diagnostic.kind == "Error" and diagnostic.marked:
                diagnostic.message = f"call to {diagnostic.marked}, which has no prototype (-requireprotos)"
            else:
                diagnostic.message = (
                    "function defined without a prototype in a header (-requireprotos)"
                )
            diagnostics.append(diagnostic)
    return CompileResult(unit, None if failed else object_path, diagnostics, failed)


def compile_tools(tree: Tree, readelf: bool) -> List[Tuple[str, str, str]]:
    """(name, path run, path ninja fetches) of the tools the compiler-only
    checks run."""
    tools = []
    if tree.tools["wrapper"]:
        tools.append(("compiler wrapper", tree.tools["wrapper"], tree.tools["wrapper"]))
    if any(unit["shift_jis"] for unit in tree.units):
        tools.append(("sjiswrap", tree.tools["sjiswrap"], tree.tools["sjiswrap"]))
    compilers = tree.tools["compilers"]
    if not Path(compilers).is_dir():
        tools.append(("compilers", compilers, compilers))
    else:
        for compiler in sorted({unit["compiler"] for unit in tree.units}):
            tools.append(("compiler", compiler, compilers))
    if readelf:
        tools.append(("binutils", tree.tools["readelf"], tree.tools["binutils"]))
    return tools


def exit_if_missing(tools: List[Tuple[str, str, str]]) -> None:
    """Stop with the ninja targets that fetch the missing tools, rather than a
    traceback once a check runs them."""
    lines, targets = [], []
    for name, path, fetched in tools:
        if shutil.which(path) or Path(path).exists():
            continue
        lines.append(f"  {name}: {path}")
        try:
            target = Path(fetched).resolve().relative_to(ROOT / "build").as_posix()
        except ValueError:
            continue  # given to configure.py, or a command such as wine
        if f"build/{target}" not in targets:
            targets.append(f"build/{target}")
    if not lines:
        return
    message = "error: tools needed by the checks are missing:\n" + "\n".join(lines)
    if targets:
        message += (
            f"\nFetch them with `ninja {' '.join(targets)}` after `python configure.py`"
        )
        message += ", or pass their location with --configure-args."
    else:
        message += "\nCheck the paths passed with --configure-args."
    sys.exit(message)


def compile_tree(tree: Tree, jobs: int) -> List[CompileResult]:
    with ThreadPoolExecutor(jobs) as pool:
        return list(pool.map(lambda unit: compile_unit(tree, unit), tree.units))


# --------------------------------------------------------------------------
# Cache of the base tree's results

BASE_CACHE = QA_DIR / "base-cache.json"
BASE_CACHE_VERSION = 1


def file_stamp(path: str) -> list:
    try:
        info = Path(path).stat()
    except OSError:
        return [path, None, None]  # a command such as wine, or a missing file
    return [path, info.st_size, info.st_mtime_ns]


def base_cache_key(base_sha: str, base: Tree) -> str:
    """Identifies everything the base's compile and symbol results depend on:
    the base commit, this script, the units and flags, the compilers and
    binutils, and the game files that split the headers."""
    tools = base.tools
    paths = [tools["sjiswrap"], tools["readelf"]]
    if tools["wrapper"]:
        paths.append(tools["wrapper"])
    paths += sorted({unit["compiler"] for unit in base.units})
    paths.append(str(ROOT / "orig" / VERSION / "sys" / "main.dol"))
    parts = {
        "version": BASE_CACHE_VERSION,
        "sha": base_sha,
        "check.py": hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
        "trees": {"tools": tools, "units": base.units},
        "files": [file_stamp(path) for path in paths],
    }
    text = json.dumps(parts, sort_keys=True)
    return hashlib.sha256(text.encode()).hexdigest()


def load_base_cache(key: str) -> Optional[dict]:
    try:
        data = json.loads(BASE_CACHE.read_text())
    except (OSError, ValueError):
        return None
    return data if isinstance(data, dict) and data.get("key") == key else None


def save_base_cache(
    key: str, compiled: List[CompileResult], symbols: Optional[List[Issue]]
) -> None:
    data = {
        "key": key,
        "compiled": [
            {
                "object": str(r.object_path) if r.object_path else None,
                "diagnostics": [dataclasses.asdict(d) for d in r.diagnostics],
                "failed": r.failed,
            }
            for r in compiled
        ],
        "symbols": (
            None if symbols is None else [dataclasses.asdict(i) for i in symbols]
        ),
    }
    BASE_CACHE.parent.mkdir(parents=True, exist_ok=True)
    temporary = BASE_CACHE.with_suffix(f".{os.getpid()}.tmp")
    temporary.write_text(json.dumps(data))
    temporary.replace(BASE_CACHE)


def cached_compiled(tree: Tree, cache: dict) -> Optional[List[CompileResult]]:
    """The cached compile results, or None when they don't fit the tree, an
    object file is gone or the entries are malformed."""
    try:
        entries = cache["compiled"]
        if len(entries) != len(tree.units):
            return None
        results = []
        for unit, entry in zip(tree.units, entries):
            path = Path(entry["object"]) if entry["object"] else None
            if path is not None and not path.exists():
                return None
            diagnostics = [Diagnostic(**d) for d in entry["diagnostics"]]
            results.append(CompileResult(unit, path, diagnostics, entry["failed"]))
        return results
    except (KeyError, TypeError, ValueError):
        return None


def cached_symbol_issues(cache: dict) -> Optional[List[Issue]]:
    try:
        entries = cache["symbols"]
        if entries is None:
            return None
        return [Issue(**{**e, "key": tuple(e["key"])}) for e in entries]
    except (KeyError, TypeError, ValueError):
        return None


# --------------------------------------------------------------------------
# Check: diagnostics


def diagnostic_issues(results: List[CompileResult]) -> List[Issue]:
    """Diagnostics as issues keyed by file, kind and message, so that moving or
    reformatting code does not make them new. A diagnostic in a header shows
    up once per unit that includes it, so repeats are counted within a unit
    only."""
    best: Dict[Tuple[str, ...], List[Diagnostic]] = {}
    for result in results:
        groups: Dict[Tuple[str, ...], List[Diagnostic]] = defaultdict(list)
        for d in result.diagnostics:
            if FORCE_EXPANSION.search(d.text):
                continue  # inside a DECOMP_FORCE_* macro, on purpose
            message = re.sub(r"^\(\d+\)\s*", "", d.message)
            groups[(d.path, d.kind, message)].append(d)
        for key, group in groups.items():
            if len(group) > len(best.get(key, [])):
                best[key] = group
    issues = []
    for key, group in best.items():
        for d in group:
            issues.append(
                Issue(
                    "diagnostics",
                    key,
                    f"{d.kind.lower()}: {d.message}  [{d.text}]",
                    d.path,
                    d.line,
                    re.sub(r"\s+", "", d.text),
                )
            )
    return issues


# --------------------------------------------------------------------------
# Check: symbols


@dataclass
class Symbol:
    name: str
    section: str
    address: int
    scope: str
    kind: str


def load_symbols(path: Path) -> Dict[str, List[Symbol]]:
    symbols: Dict[str, List[Symbol]] = defaultdict(list)
    pattern = re.compile(r"^(\S+) = (\.?\w+):0x([0-9A-Fa-f]+);\s*//(.*)$")
    for line in path.read_text().splitlines():
        match = pattern.match(line)
        if not match:
            continue
        attributes = match.group(4)
        scope = re.search(r"\bscope:(\w+)", attributes)
        kind = re.search(r"\btype:(\w+)", attributes)
        symbols[match.group(1)].append(
            Symbol(
                match.group(1),
                match.group(2),
                int(match.group(3), 16),
                scope.group(1) if scope else "global",
                kind.group(1) if kind else "",
            )
        )
    return symbols


def load_splits(path: Path) -> Dict[str, List[Tuple[str, int, int]]]:
    splits: Dict[str, List[Tuple[str, int, int]]] = defaultdict(list)
    unit = None
    for line in path.read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            unit = line[:-1]
            continue
        match = re.match(
            r"\s+(\S+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", line
        )
        if match and unit and unit != "Sections":
            splits[unit].append(
                (match.group(1), int(match.group(2), 16), int(match.group(3), 16))
            )
    return splits


# Problems of a symbol's definition; a symbol has at most one of them.
DEFINITION_KINDS = ("unknown", "outside", "scope")


@dataclass
class ElfSymbol:
    name: str
    value: int
    kind: str  # FUNC, OBJECT, ...
    bind: str  # global, local, weak
    section: str  # section name, or "UND"
    index: int  # section index; an object can have several sections of one name
    size: int = 0


def read_elf_symbols(readelf: str, path: Path) -> List[ElfSymbol]:
    sections = {}
    output = run([readelf, "-SW", str(path)], ROOT).stdout
    for match in re.finditer(r"^\s*\[\s*(\d+)\]\s+(\S+)", output, re.M):
        sections[match.group(1)] = match.group(2)
    symbols = []
    output = run([readelf, "-sW", str(path)], ROOT).stdout
    for line in output.splitlines():
        fields = line.split()
        if len(fields) < 8 or not fields[0].rstrip(":").isdigit():
            continue
        _, value, size, kind, bind, _, ndx, name = fields[:8]
        section = "UND" if ndx == "UND" else sections.get(ndx, ndx)
        index = int(ndx) if ndx.isdigit() else -1
        symbols.append(
            ElfSymbol(
                name, int(value, 16), kind, bind.lower(), section, index, int(size, 0)
            )
        )
    return symbols


def read_relocations(readelf: str, path: Path) -> Iterator[Tuple[str, int, str]]:
    """Each relocation of an object as (section, offset, symbol name).

    The section is the one the relocation applies to (`.text` for
    `.rela.text`), and the offset is where it applies within that section.
    """
    section = None
    output = run([readelf, "-rW", str(path)], ROOT).stdout
    for line in output.splitlines():
        header = re.match(r"^Relocation section '\.rela(\S+)'", line)
        if header:
            section = header.group(1)
            continue
        fields = line.split()
        # An entry line starts with a hex offset; this skips the column header.
        if (
            section is None
            or len(fields) < 5
            or not re.match(r"^[0-9a-f]+$", fields[0])
        ):
            continue
        yield section, int(fields[0], 16), fields[4]


def symbol_referrers(
    readelf: str, path: Path, elf_symbols: List[ElfSymbol]
) -> Dict[str, Set[Tuple[str, str]]]:
    """Map each symbol an object refers to onto the (name, binding) of the
    symbols whose bytes refer to it.

    A relocation outside every sized symbol, or inside a compiler-generated
    one (whose name rarely appears in symbols.txt), maps to ("", "") so that
    it is never taken for a stripped referrer.
    """
    spans: Dict[str, List[ElfSymbol]] = defaultdict(list)
    for symbol in elf_symbols:
        if symbol.kind in ("FUNC", "OBJECT") and symbol.size > 0:
            spans[symbol.section].append(symbol)
    referrers: Dict[str, Set[Tuple[str, str]]] = defaultdict(set)
    for section, offset, name in read_relocations(readelf, path):
        holders = [
            symbol
            for symbol in spans[section]
            if symbol.value <= offset < symbol.value + symbol.size
        ]
        if not holders or is_compiler_name(holders[0].name):
            referrers[name].add(("", ""))
        else:
            referrers[name].add((holders[0].name, holders[0].bind))
    return referrers


def referenced_names(readelf: str, path: Path) -> Set[str]:
    """Names that an object's code or data refers to.

    Relocations from debug information and exception tables are left out:
    the linker drops those entries along with the function they describe,
    so they never keep a function in the link.
    """
    return {
        name
        for section, _, name in read_relocations(readelf, path)
        if not section.startswith((".debug", ".line", "extab", "extabindex"))
    }


def is_compiler_name(name: str) -> bool:
    return (
        name.startswith("@")
        or "$" in name
        or name.startswith(".")
        or FORCE_HELPER.match(name) is not None
    )


def symbol_issues(tree: Tree, results: List[CompileResult], jobs: int) -> List[Issue]:
    symbols = load_symbols(Path(tree.tools["symbols"]))
    splits = load_splits(Path(tree.tools["splits"]))
    readelf = tree.tools["readelf"]
    issues: List[Issue] = []

    per_unit: Dict[str, List[ElfSymbol]] = {}
    defined: Set[str] = set()
    compiled = [result for result in results if result.object_path is not None]
    with ThreadPoolExecutor(jobs) as pool:  # one readelf process per object
        all_symbols = list(
            pool.map(lambda r: read_elf_symbols(readelf, r.object_path), compiled)
        )
    for result, elf_symbols in zip(compiled, all_symbols):
        per_unit[result.unit["name"]] = elf_symbols
        defined.update(
            s.name for s in elf_symbols if s.section != "UND" and s.bind != "local"
        )

    for result in results:
        unit = result.unit
        unit_name = unit["name"]
        if unit_name not in per_unit:
            continue
        ranges = splits.get(unit_name, [])

        def in_unit(symbol: Symbol) -> bool:
            return any(start <= symbol.address < end for _, start, end in ranges)

        used: Optional[Set[str]] = None

        text_order: List[Tuple[str, int, int, int, str]] = (
            []
        )  # (section, index, offset, address, name)
        for sym in per_unit[unit_name]:
            if sym.kind not in ("FUNC", "OBJECT") or is_compiler_name(sym.name):
                continue
            if sym.section == "UND":
                continue
            candidates = symbols.get(sym.name, [])
            local = [s for s in candidates if in_unit(s)]
            where = f"{unit['source']}: {sym.name}"
            if not candidates:
                if unit["source"].startswith("libs/"):
                    # Library sources keep functions and data the game never
                    # uses, which the linker strips. A wrong name still shows
                    # as unmatched code or data in the objdiff report.
                    continue
                if sym.kind == "FUNC" and sym.bind == "weak":
                    # A weak inline that nothing in the unit calls (such as
                    # the destructor of a member's class, which a constructor
                    # makes MWCC emit) is stripped by the linker. A unit that
                    # does call it still reports it here.
                    if used is None:
                        used = referenced_names(readelf, result.object_path)
                    if sym.name not in used:
                        continue
                issues.append(
                    Issue(
                        "symbols",
                        (unit_name, "unknown", sym.name),
                        f"{where} is not in symbols.txt (wrong name, or code the game does not have)",
                        unit["source"],
                    )
                )
                continue
            if not local:
                if sym.bind == "weak" and any(
                    s.scope == "weak"
                    and any(
                        section == s.section and s.address < start
                        for section, start, _ in ranges
                    )
                    for s in candidates
                ):
                    # A weak inline copy: the linker keeps the first one in link
                    # order, which symbols.txt places in an earlier unit.
                    continue
                stripped_static = (
                    sym.kind == "FUNC"
                    and sym.bind == "local"
                    and unit["source"].startswith("libs/")
                )  # a stripped library static sharing another unit's name
                if ranges and not stripped_static:
                    issues.append(
                        Issue(
                            "symbols",
                            (unit_name, "outside", sym.name),
                            f"{where} belongs to another unit (symbols.txt places it at "
                            f"0x{candidates[0].address:08X})",
                            unit["source"],
                        )
                    )
                continue
            target = local[0]
            if target.scope != sym.bind:
                issues.append(
                    Issue(
                        "symbols",
                        (unit_name, "scope", sym.name),
                        f"{where} is {sym.bind} in the object but scope:{target.scope} in symbols.txt",
                        unit["source"],
                    )
                )
            if sym.kind == "FUNC":
                text_order.append(
                    (
                        sym.section,
                        sym.index,
                        sym.value,
                        target.address,
                        sym.name,
                    )
                )

        # The linker places sections of the same name one after another in
        # index order (with -sym on, each header's inline functions get their
        # own .text section), so they are checked as one run.
        text_order.sort()
        previous = None
        previous_section = None
        for section, _, _, address, function in text_order:
            if section != previous_section:
                previous, previous_section = None, section
            if previous and address < previous[0]:
                issues.append(
                    Issue(
                        "symbols",
                        (unit_name, "order", function),
                        f"{unit['source']}: {function} (0x{address:08X}) is defined after "
                        f"{previous[1]} (0x{previous[0]:08X}); keep address order",
                        unit["source"],
                    )
                )
            previous = (address, function)

        referrers: Optional[Dict[str, Set[Tuple[str, str]]]] = None
        for sym in per_unit[unit_name]:
            if sym.section != "UND" or not sym.name or is_compiler_name(sym.name):
                continue
            if (
                sym.name in symbols
                or sym.name in defined
                or LINKER_NAMES.match(sym.name)
            ):
                continue
            if unit["source"].startswith("libs/"):
                # Library code the game does not have is stripped by the linker,
                # and so are its references; symbols.txt names what was kept. A
                # name no relocation uses cannot reach the link at all.
                if referrers is None:
                    referrers = symbol_referrers(
                        readelf, result.object_path, per_unit[unit_name]
                    )
                users = referrers.get(sym.name, set())
                if not any(
                    user == ""
                    or (
                        # a static's name may also belong to another unit
                        any(in_unit(s) for s in symbols.get(user, []))
                        if bind == "local"
                        else user in symbols
                    )
                    for user, bind in users
                ):
                    continue
            hint = (
                " (an uppercase name is usually a missing macro)"
                if re.match(r"^[A-Z0-9_]+$", sym.name)
                else ""
            )
            issues.append(
                Issue(
                    "symbols",
                    (unit_name, "unresolved", sym.name),
                    f"{unit['source']}: uses {sym.name}, which neither symbols.txt nor any unit "
                    f"defines{hint}",
                    unit["source"],
                )
            )
    # Keyed without the unit, which goes in the detail: renaming or splitting
    # a unit keeps its problems inherited. A definition has one problem at a
    # time, so a symbol whose problem changes kind (not in symbols.txt, then
    # in another unit's range once named) keeps it inherited too; the kind
    # pairs it with the same problem in the base first. Placeholder units
    # (src/.unsorted) all get `version` and its initializer from common.hpp;
    # their addresses are only known once the file is identified.
    return [
        dataclasses.replace(
            issue,
            key=(
                "definition" if issue.key[1] in DEFINITION_KINDS else issue.key[1],
                issue.key[2],
            ),
            detail=f"{issue.key[0]} {issue.key[1]}",
        )
        for issue in issues
        if not (
            issue.path.startswith("src/.unsorted/")
            and issue.key[1] in ("unknown", "outside")
            and (issue.key[2] == "version" or issue.key[2].startswith("__sinit_"))
        )
    ]


# --------------------------------------------------------------------------
# Check: format


def changed_files(base: Optional[str], paths: List[str]) -> List[str]:
    if base is None:
        files = git("ls-files", "--", *paths).splitlines()
    else:
        files = git(
            "diff", "--name-only", "--diff-filter=d", base, "--", *paths
        ).splitlines()
        files += git(
            "ls-files", "--others", "--exclude-standard", "--", *paths
        ).splitlines()
    return sorted(
        {f for f in files if Path(f).suffix in SOURCE_SUFFIXES and (ROOT / f).exists()}
    )


def pinned_clang_format() -> str:
    """The clang-format version pinned in tools/qa/requirements.txt."""
    match = re.search(
        r"^clang-format==(\d+(?:\.\d+)*)", REQUIREMENTS.read_text(), re.MULTILINE
    )
    if match is None:
        sys.exit(f"error: no clang-format version in {REQUIREMENTS}")
    return match.group(1)


def find_clang_format(pinned: str) -> Tuple[Optional[str], str]:
    """The clang-format to use, and its version. CLANG_FORMAT is used when it
    has the pinned major version. Otherwise the pinned version is preferred,
    from the Python environment (`pip install -r tools/qa/requirements.txt`)
    and then from PATH, over another release of the same major version."""
    major = pinned.split(".")[0]
    scripts = [sysconfig.get_path("scripts")]
    scripts.append(
        sysconfig.get_path("scripts", sysconfig.get_preferred_scheme("user"))
    )
    candidates = [
        os.environ.get("CLANG_FORMAT"),
        *(str(Path(folder) / "clang-format") for folder in scripts if folder),
        "clang-format",
        f"clang-format-{major}",
    ]
    found: List[Tuple[str, str]] = []
    for candidate in candidates:
        path = shutil.which(candidate) if candidate else None
        if path is None:
            continue
        output = run([path, "--version"], ROOT, check=False).stdout
        match = re.search(r"version (\d+(?:\.\d+)*)", output)
        if match and match.group(1).split(".")[0] == major:
            if candidate == os.environ.get("CLANG_FORMAT") or match.group(1) == pinned:
                return path, match.group(1)
            found.append((path, match.group(1)))
    return found[0] if found else (None, "")


def check_format(base: Optional[str]) -> CheckResult:
    result = CheckResult("format")
    pinned = pinned_clang_format()
    clang_format, version = find_clang_format(pinned)
    if clang_format is None:
        result.failed = True
        result.notes.append(
            f"clang-format {pinned.split('.')[0]} not found (set CLANG_FORMAT, or "
            "`pip install -r tools/qa/requirements.txt`)"
        )
        return result
    if version != pinned:
        result.notes.append(
            f"using {clang_format} {version}; tools/qa/requirements.txt pins {pinned}"
        )
    # Whole files, not only the changed lines: a change to a file that is not
    # formatted yet (some of src/gs and include/gs today) formats all of it.
    files = changed_files(base, FORMAT_PATHS)
    for path in files:
        check = run([clang_format, "--dry-run", "--Werror", path], ROOT, check=False)
        if check.returncode != 0:
            first = re.search(rf"^{re.escape(path)}:(\d+):", check.stderr, re.M)
            line = int(first.group(1)) if first else 0
            result.new.append(
                Issue(
                    "format",
                    (path,),
                    f"{path}: not formatted (run {clang_format} -i {path})",
                    path,
                    line,
                )
            )
    result.notes.append(f"{len(files)} changed file(s) checked")
    return result


# --------------------------------------------------------------------------
# Check: lint


def check_lint(base: Optional[str]) -> CheckResult:
    result = CheckResult("lint")
    lint = ROOT / "tools" / "qa" / "lint.py"
    args = ["--all", "src", "include"] if base is None else [base]
    output = run([sys.executable, str(lint), *args], ROOT, check=False)
    text = output.stdout + output.stderr
    for line in text.splitlines():
        match = re.match(r"^(ERROR|ERR)\s+(\S+?):(\d+):\s*(.*)$", line)
        if match:
            result.new.append(
                Issue(
                    "lint",
                    (match.group(2), match.group(4)),
                    f"error: {match.group(4)}",
                    match.group(2),
                    int(match.group(3)),
                )
            )
    warnings = sum(1 for line in text.splitlines() if line.startswith("WARN"))
    if warnings:
        result.notes.append(f"{warnings} fakematch warning(s): list each one in the PR")
    if output.returncode != 0 and not result.new:
        result.failed = True
        result.notes.append(text.strip()[-500:])
    return result


# --------------------------------------------------------------------------
# Checks that need the game files


def ninja(tree_root: Path, *targets: str) -> None:
    result = subprocess.run(["ninja", *targets], cwd=tree_root, text=True)
    if result.returncode != 0:
        sys.exit(f"error: `ninja {' '.join(targets)}` failed in {tree_root}")


def has_game_files() -> bool:
    return (ROOT / "orig" / VERSION / "sys" / "main.dol").exists()


def split_tree(tree: Tree, configure_args: List[str]) -> None:
    """Configure a tree and split the game in it. The split also writes the
    headers that config.yml extracts from the game, which some units include,
    so it runs before any unit is compiled."""
    if tree.root != ROOT:
        # Link the top-level entries: orig/ may hold directories or symlinks
        # to them, which a recursive walk would not follow.
        orig = ROOT / "orig" / VERSION
        for source in orig.iterdir():
            if source.name == ".gitkeep":
                continue
            target = tree.root / "orig" / VERSION / source.name
            if not target.exists() and not is_link(target):
                target.parent.mkdir(parents=True, exist_ok=True)
                link_orig(source.resolve(), target)
        result = run(
            [sys.executable, "configure.py", *configure_args], tree.root, check=False
        )
        if result.returncode != 0:
            sys.exit(
                f"error: configure.py failed in {tree.root}:\n{result.stdout}{result.stderr}"
            )
    ninja(tree.root, f"build/{VERSION}/config.json")


def prepare_dol_tree(tree: Tree) -> Path:
    """Build a tree that split_tree has prepared; return its report.json."""
    report = tree.root / "build" / VERSION / "report.json"
    ninja(tree.root)
    ninja(tree.root, str(report.relative_to(tree.root)))
    return report


def measures(entry: Optional[dict]) -> dict:
    return (entry or {}).get("measures", entry or {})


def check_regressions(
    objdiff: str, head_report: Path, base_report: Optional[Path]
) -> CheckResult:
    result = CheckResult("regressions")
    if base_report is None:
        result.skipped = "no base to compare with"
        return result
    exit_if_missing([("objdiff-cli", objdiff, objdiff)])
    changes_path = QA_DIR / "report_changes.json"
    run(
        [
            objdiff,
            "report",
            "changes",
            "--format",
            "json",
            str(base_report),
            str(head_report),
            "-o",
            str(changes_path),
        ],
        ROOT,
    )
    changes = json.loads(changes_path.read_text())

    # (measure, total): a unit may lose matched or linked code only by
    # moving it to another unit, which takes it out of the unit's total too.
    pairs = [
        ("matched_code", "total_code"),
        ("matched_data", "total_data"),
        ("complete_code", "total_code"),
        ("complete_data", "total_data"),
        ("matched_functions", "total_functions"),
    ]

    def compare_measures(label: str, entry: dict) -> None:
        before, after = measures(entry.get("from")), measures(entry.get("to"))
        if not before:
            return
        for key, total in pairs:
            lost = float(before.get(key, 0)) - float(after.get(key, 0))
            moved = float(before.get(total, 0)) - float(after.get(total, 0))
            if lost > max(moved, 0):
                result.new.append(
                    Issue(
                        "regressions",
                        (label, key),
                        f"{label}: {key} {before.get(key, 0)} -> {after.get(key, 0)} "
                        f"({total} {before.get(total, 0)} -> {after.get(total, 0)})",
                    )
                )

    # Functions that appear at an address, in any unit: a function that left
    # a unit is compared with the one now at its address.
    units = changes.get("units", [])
    arrived: Dict[int, Tuple[str, dict]] = {}
    for unit in units:
        for function in unit.get("functions", []) or []:
            address = (function.get("metadata") or {}).get("virtual_address")
            if (
                function.get("from") is None
                and function.get("to") is not None
                and address is not None
            ):
                arrived[address] = (unit.get("name", "?"), function)

    compare_measures("total", changes)
    for unit in units:
        name = unit.get("name", "?")
        compare_measures(name, unit)
        for function in unit.get("functions", []) or []:
            before = (function.get("from") or {}).get("fuzzy_match_percent")
            after = (function.get("to") or {}).get("fuzzy_match_percent")
            address = (function.get("metadata") or {}).get("virtual_address")
            label = function.get("name", "?")
            if function.get("to") is None and address in arrived:
                other_unit, other = arrived[address]
                after = (other.get("to") or {}).get("fuzzy_match_percent")
                where = "" if other_unit == name else f"{other_unit}: "
                label = f"{label} -> {where}{other.get('name')}"
            if before is None:
                continue
            after = float(after or 0)
            if float(before) >= 100.0 and after < 100.0:
                result.new.append(
                    Issue(
                        "regressions",
                        (name, function.get("name", "?")),
                        f"{name}: {label} was 100% and is now {after:.2f}%",
                    )
                )
            elif after < float(before):
                result.notes.append(
                    f"{name}: {label} {float(before):.2f}% -> {after:.2f}% (explain in the PR)"
                )
    if os.environ.get("QA_ACCEPT_REGRESSIONS") == "1" and result.new:
        result.notes.append(
            f"{len(result.new)} regression(s) accepted by a maintainer (QA_ACCEPT_REGRESSIONS)"
        )
        result.inherited, result.new = result.new, []
    return result


def unlinked_complete_units(report: Path) -> List[str]:
    data = json.loads(report.read_text())
    names = []
    for unit in data.get("units", []):
        unit_measures = unit.get("measures", {})
        metadata = unit.get("metadata", {})
        if metadata.get("auto_generated") or metadata.get("complete"):
            continue
        if float(unit_measures.get("total_code", 0) or 0) == 0:
            continue
        if float(unit_measures.get("fuzzy_match_percent", 0)) >= 100.0:
            names.append(unit["name"])
    return names


def apply_drift(tree_root: Path) -> Set[Tuple[str, str]]:
    """Lines `dtk dol apply` would change in symbols.txt, as (old, new)."""
    config = tree_root / "config" / VERSION
    # Restore the bytes and the times, so the next ninja run does not see
    # splits.txt or symbols.txt as changed and split again.
    saved = {
        path: (path.read_bytes(), path.stat())
        for path in config.rglob("*")
        if path.is_file()
    }
    try:
        ninja(tree_root, "apply")
        after = (config / "symbols.txt").read_text().splitlines()
    finally:
        for path, (data, stat) in saved.items():
            path.write_bytes(data)
            os.utime(path, ns=(stat.st_atime_ns, stat.st_mtime_ns))
    before = saved[config / "symbols.txt"][0].decode().splitlines()
    return pair_symbol_lines(before, after)


SYMBOL_LINE = re.compile(r"(\S+) = ([^:\s]+):(0x[0-9A-Fa-f]+);")


def pair_symbol_lines(before: List[str], after: List[str]) -> Set[Tuple[str, str]]:
    """Changed symbols.txt lines as (old, new), "" for a side that has none.

    Lines are paired by section and address, not by a text diff: a diff pairs
    lines by how alike they look, and renamed lines at nearby addresses can
    look more alike than the old and new line of the same symbol. Several
    symbols at one address are paired by name first, then in file order."""

    def by_address(lines: List[str]) -> Dict[Tuple[str, str], List[str]]:
        groups: Dict[Tuple[str, str], List[str]] = defaultdict(list)
        for line in lines:
            match = SYMBOL_LINE.match(line)
            key = (match[2], match[3].lower()) if match else ("", line)
            groups[key].append(line)
        return groups

    def name(line: str) -> str:
        match = SYMBOL_LINE.match(line)
        return match[1] if match else line

    old_groups, new_groups = by_address(before), by_address(after)
    drift = set()
    for key in old_groups.keys() | new_groups.keys():
        old_lines, new_lines = old_groups.get(key, []), new_groups.get(key, [])
        old = [line for line in old_lines if line not in new_lines]
        new = [line for line in new_lines if line not in old_lines]
        for line in list(old):
            same = next((other for other in new if name(other) == name(line)), None)
            if same is not None:
                drift.add((line, same))
                old.remove(line)
                new.remove(same)
        for i in range(max(len(old), len(new))):
            drift.add((old[i] if i < len(old) else "", new[i] if i < len(new) else ""))
    return drift


def check_apply(head_root: Path, base_root: Optional[Path]) -> CheckResult:
    head = apply_drift(head_root)
    base = apply_drift(base_root) if base_root else None
    issues = [
        Issue(
            "apply",
            apply_key(pair),
            f"symbols.txt: `{pair[0]}` should be `{pair[1]}`",
        )
        for pair in sorted(head)
    ]
    base_issues = (
        None if base is None else [Issue("apply", apply_key(pair), "") for pair in base]
    )
    return compare("apply", issues, base_issues)


def apply_key(pair: Tuple[str, str]) -> Tuple[str, ...]:
    """Compiler-generated names (@123) are numbered per unit, and the numbers
    shift when an included header changes, so they are compared without."""
    return tuple(re.sub(r"@\d+", "@", line) for line in pair)


# --------------------------------------------------------------------------
# Output


def escape_data(text: str) -> str:
    """Escape a workflow command's message."""
    return text.replace("%", "%25").replace("\r", "%0D").replace("\n", "%0A")


def escape_property(text: str) -> str:
    """Escape a workflow command's property value."""
    return escape_data(text).replace(":", "%3A").replace(",", "%2C")


def annotation(issue: Issue) -> str:
    """A GitHub Actions error annotation; file-level issues have no line."""
    properties = []
    if issue.path:
        properties.append(f"file={escape_property(issue.path)}")
        if issue.line:
            properties.append(f"line={issue.line}")
    where = " " + ",".join(properties) if properties else ""
    return f"::error{where}::{escape_data(f'{issue.check}: {issue.message}')}"


def report(
    results: List[CheckResult], show_inherited: bool, summary: Optional[Path]
) -> bool:
    github = os.environ.get("GITHUB_ACTIONS") == "true"
    ok = True
    lines = [
        "## Quality checks",
        "",
        "| Check | New | Inherited | Result |",
        "|---|---|---|---|",
    ]
    for result in results:
        if result.skipped:
            print(f"[skip] {result.name}: {result.skipped}")
            lines.append(f"| {result.name} | | | skipped: {result.skipped} |")
            continue
        status = "FAIL" if (result.new or result.failed) else "ok"
        ok = ok and status == "ok"
        print(
            f"[{status}] {result.name}: {len(result.new)} new, {len(result.inherited)} inherited"
        )
        for issue in result.new:
            location = (
                f"{issue.path}:{issue.line}: " if issue.path and issue.line else ""
            )
            print(f"    {location}{issue.message}")
            if github:
                print(annotation(issue))
        if show_inherited:
            for issue in result.inherited:
                print(f"    (inherited) {issue.message}")
        for note in result.notes:
            print(f"    note: {note}")
        lines.append(
            f"| {result.name} | {len(result.new)} | {len(result.inherited)} | {status} |"
        )
    if summary:
        with summary.open("a") as handle:
            handle.write("\n".join(lines) + "\n")
    return ok


# --------------------------------------------------------------------------


def main() -> None:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument(
        "--base",
        help="base commit (default: merge base with origin/main; `none`: no comparison)",
    )
    parser.add_argument(
        "--with-dol",
        action="store_true",
        help="also run the checks that need the game files",
    )
    parser.add_argument(
        "--only", help="comma-separated checks to run: " + ",".join(ALL_CHECKS)
    )
    parser.add_argument(
        "--configure-args",
        default="",
        help='arguments for configure.py, e.g. "--compilers /compilers"',
    )
    parser.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    parser.add_argument(
        "--show-inherited",
        action="store_true",
        help="also list problems the base already has",
    )
    parser.add_argument(
        "--summary",
        type=Path,
        default=os.environ.get("GITHUB_STEP_SUMMARY") or None,
        help="append a Markdown summary to this file",
    )
    args = parser.parse_args()

    checks = (
        args.only.split(",")
        if args.only
        else [c for c in ALL_CHECKS if args.with_dol or c not in DOL_CHECKS]
    )
    unknown = set(checks) - set(ALL_CHECKS)
    if unknown:
        sys.exit(f"error: unknown check(s): {', '.join(sorted(unknown))}")
    configure_args = shlex.split(args.configure_args)
    base_sha = resolve_base(args.base)
    print(f"base: {base_sha or 'none'}")

    needs_trees = {"diagnostics", "symbols", "regressions", "apply"} & set(checks)
    head = load_tree("head", ROOT, configure_args) if needs_trees else None
    base = None
    if base_sha and needs_trees:
        base = load_tree(
            "base",
            checkout_base(base_sha),
            configure_args_for_base(head, configure_args),
        )
        for tool in (
            "wrapper",
            "sjiswrap",
            "binutils",
            "readelf",
        ):  # the base tree has no downloaded tools
            base.tools[tool] = head.tools[tool]
    if needs_trees and has_game_files():
        split_tree(head, configure_args)
        if base:
            split_tree(base, configure_args_for_base(head, configure_args))
    elif DOL_CHECKS & set(checks):
        sys.exit(f"error: --with-dol needs the game files in orig/{VERSION}")

    results: List[CheckResult] = []
    if {"diagnostics", "symbols"} & set(checks):
        exit_if_missing(compile_tools(head, "symbols" in checks))
        head_compiled = compile_tree(head, args.jobs)
        base_compiled = None
        base_symbols = None
        cache_key = base_cache_key(base_sha, base) if base else None
        cache = load_base_cache(cache_key) if base else None
        if cache:
            base_compiled = cached_compiled(base, cache)
            if base_compiled is not None:
                base_symbols = cached_symbol_issues(cache)
                print(
                    f"reusing the base's compile results from {BASE_CACHE}",
                    file=sys.stderr,
                )
        cache_stale = base_compiled is None or (
            "symbols" in checks and base_symbols is None
        )
        if base and base_compiled is None:
            base_compiled = compile_tree(base, args.jobs)
        if "diagnostics" in checks:
            diagnostics = compare(
                "diagnostics",
                diagnostic_issues(head_compiled),
                diagnostic_issues(base_compiled) if base_compiled else None,
            )
            # Without its object, a unit's -requireprotos pass is skipped too,
            # so the change gets the problems of that unit as new.
            diagnostics.notes += [
                f"{result.unit['source']} does not compile in the base"
                for result in base_compiled or []
                if result.failed
            ]
            results.append(diagnostics)
        if "symbols" in checks:
            if base and base_symbols is None:
                base_symbols = symbol_issues(base, base_compiled, args.jobs)
            results.append(
                compare(
                    "symbols",
                    symbol_issues(head, head_compiled, args.jobs),
                    base_symbols,
                )
            )
        if base and cache_stale:
            save_base_cache(cache_key, base_compiled, base_symbols)
    if "format" in checks:
        results.append(check_format(base_sha))
    if "lint" in checks:
        results.append(check_lint(base_sha))
    if DOL_CHECKS & set(checks):
        head_report = prepare_dol_tree(head)
        base_report = prepare_dol_tree(base) if base else None
        if "regressions" in checks:
            results.append(
                check_regressions(head.tools["objdiff"], head_report, base_report)
            )
        if "apply" in checks:
            results.append(check_apply(head.root, base.root if base else None))
        complete = CheckResult("complete")
        complete.notes += [
            f"{name} is 100% but not marked Matching"
            for name in unlinked_complete_units(head_report)
        ]
        results.append(complete)

    sys.exit(0 if report(results, args.show_inherited, args.summary) else 1)


if __name__ == "__main__":
    main()
