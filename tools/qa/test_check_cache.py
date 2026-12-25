#!/usr/bin/env python3
"""Tests for the base cache of tools/qa/check.py.

Run: python -m unittest tools/qa/test_check_cache.py
"""

from pathlib import Path
from unittest import mock
import copy
import json
import os
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check  # noqa: E402


def make_tree(root: Path) -> "check.Tree":
    compiler = root / "mwcceppc.exe"
    compiler.write_bytes(b"compiler")
    sjiswrap = root / "sjiswrap.exe"
    sjiswrap.write_bytes(b"sjiswrap")
    readelf = root / "readelf.exe"
    readelf.write_bytes(b"readelf")
    tools = {
        "wrapper": None,
        "sjiswrap": str(sjiswrap),
        "readelf": str(readelf),
        "symbols": "symbols.txt",
    }
    units = [
        {
            "name": "a.cpp",
            "source": "a.cpp",
            "compiler": str(compiler),
            "cflags": ["-O4"],
        },
        {"name": "b.c", "source": "b.c", "compiler": str(compiler), "cflags": ["-O0"]},
    ]
    return check.Tree("base", root, tools, units)


def make_results(tree, root: Path):
    objects = []
    for unit in tree.units:
        path = root / (unit["name"] + ".o")
        path.write_bytes(b"object")
        objects.append(path)
    diagnostic = check.Diagnostic("a.cpp", 3, "Warning", "msg", "int x;", "x")
    return [
        check.CompileResult(tree.units[0], objects[0], [diagnostic], False),
        check.CompileResult(tree.units[1], None, [], True),
    ]


def make_issues():
    return [
        check.Issue("symbols", ("definition", "foo"), "m", "a.cpp", 0, "a.cpp unknown"),
        check.Issue("symbols", ("order", "bar"), "n"),
    ]


class CacheTestCase(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name).resolve()
        (self.root / "orig" / check.VERSION / "sys").mkdir(parents=True)
        (self.root / "orig" / check.VERSION / "sys" / "main.dol").write_bytes(b"dol")
        patches = [
            mock.patch.object(check, "ROOT", self.root),
            mock.patch.object(check, "BASE_CACHE", self.root / "cache.json"),
        ]
        for patch in patches:
            patch.start()
            self.addCleanup(patch.stop)
        self.tree = make_tree(self.root)

    def key(self, sha="a" * 40, tree=None):
        return check.base_cache_key(sha, tree or self.tree)


class KeyTests(CacheTestCase):
    def test_same_inputs_same_key(self):
        self.assertEqual(self.key(), self.key())
        self.assertEqual(self.key(), self.key(tree=copy.deepcopy(self.tree)))

    def test_base_commit_changes_key(self):
        self.assertNotEqual(self.key("a" * 40), self.key("b" * 40))

    def test_unit_flags_change_key(self):
        tree = copy.deepcopy(self.tree)
        tree.units[0]["cflags"] = ["-O2"]
        self.assertNotEqual(self.key(), self.key(tree=tree))

    def test_unit_list_changes_key(self):
        tree = copy.deepcopy(self.tree)
        tree.units.pop()
        self.assertNotEqual(self.key(), self.key(tree=tree))

    def test_tool_path_changes_key(self):
        tree = copy.deepcopy(self.tree)
        tree.tools["symbols"] = "other.txt"
        self.assertNotEqual(self.key(), self.key(tree=tree))

    def test_compiler_changes_key(self):
        compiler = Path(self.tree.units[0]["compiler"])
        before = self.key()
        compiler.write_bytes(b"a newer compiler")
        self.assertNotEqual(before, self.key())

    def test_compiler_touched_changes_key(self):
        compiler = Path(self.tree.units[0]["compiler"])
        before = self.key()
        stat = compiler.stat()
        os.utime(compiler, ns=(stat.st_atime_ns, stat.st_mtime_ns + 10**9))
        self.assertNotEqual(before, self.key())

    def test_sjiswrap_and_readelf_change_key(self):
        before = self.key()
        Path(self.tree.tools["sjiswrap"]).write_bytes(b"different")
        after_sjiswrap = self.key()
        self.assertNotEqual(before, after_sjiswrap)
        Path(self.tree.tools["readelf"]).write_bytes(b"different too")
        self.assertNotEqual(after_sjiswrap, self.key())

    def test_wrapper_changes_key(self):
        wrapper = self.root / "wrapper.exe"
        wrapper.write_bytes(b"w")
        tree = copy.deepcopy(self.tree)
        tree.tools["wrapper"] = str(wrapper)
        self.assertNotEqual(self.key(), self.key(tree=tree))

    def test_game_files_change_key(self):
        dol = self.root / "orig" / check.VERSION / "sys" / "main.dol"
        before = self.key()
        dol.write_bytes(b"another dol")
        self.assertNotEqual(before, self.key())

    def test_missing_game_files_still_give_a_key(self):
        (self.root / "orig" / check.VERSION / "sys" / "main.dol").unlink()
        self.assertEqual(self.key(), self.key())

    def test_check_py_changes_key(self):
        script = self.root / "check.py"
        script.write_text("one")
        with mock.patch.object(check, "__file__", str(script)):
            before = self.key()
            script.write_text("two")
            after = self.key()
        self.assertNotEqual(before, after)

    def test_cache_version_changes_key(self):
        before = self.key()
        with mock.patch.object(check, "BASE_CACHE_VERSION", 99):
            self.assertNotEqual(before, self.key())

    def test_working_directory_does_not_change_key(self):
        """An absent wrapper must not stamp "", which is the current directory."""
        folder = self.root / "cwd"
        folder.mkdir()
        previous = Path.cwd()
        os.chdir(folder)
        self.addCleanup(os.chdir, previous)
        before = self.key()
        (folder / "new-file").write_text("changes the folder's modification time")
        stat = folder.stat()
        os.utime(folder, ns=(stat.st_atime_ns, stat.st_mtime_ns + 10**9))
        self.assertEqual(before, self.key())


class StorageTests(CacheTestCase):
    def test_round_trip(self):
        results = make_results(self.tree, self.root)
        issues = make_issues()
        check.save_base_cache("k", results, issues)
        cache = check.load_base_cache("k")
        self.assertIsNotNone(cache)
        loaded = check.cached_compiled(self.tree, cache)
        self.assertEqual(loaded, results)
        self.assertEqual(check.cached_symbol_issues(cache), issues)

    def test_round_trip_without_symbols(self):
        check.save_base_cache("k", make_results(self.tree, self.root), None)
        cache = check.load_base_cache("k")
        self.assertIsNotNone(check.cached_compiled(self.tree, cache))
        self.assertIsNone(check.cached_symbol_issues(cache))

    def test_no_symbol_issues_is_not_missing_symbols(self):
        check.save_base_cache("k", make_results(self.tree, self.root), [])
        cache = check.load_base_cache("k")
        self.assertEqual(check.cached_symbol_issues(cache), [])

    def test_non_ascii_text_survives(self):
        results = make_results(self.tree, self.root)
        results[0].diagnostics[0].text = 'char *s = "日本語";'
        check.save_base_cache("k", results, None)
        cache = check.load_base_cache("k")
        self.assertEqual(check.cached_compiled(self.tree, cache), results)

    def test_other_key_is_ignored(self):
        check.save_base_cache("k", make_results(self.tree, self.root), [])
        self.assertIsNone(check.load_base_cache("other"))

    def test_missing_file(self):
        self.assertIsNone(check.load_base_cache("k"))

    def test_unreadable_files_are_ignored(self):
        for text in ["", "{", "[]", "null", '"k"', "\x00\x01", '{"key": ["k"]}']:
            check.BASE_CACHE.write_text(text)
            self.assertIsNone(check.load_base_cache("k"), text)

    def test_malformed_entries_are_ignored(self):
        results = make_results(self.tree, self.root)
        check.save_base_cache("k", results, make_issues())
        good = json.loads(check.BASE_CACHE.read_text())
        broken = [
            lambda d: d.pop("compiled"),
            lambda d: d.update(compiled=None),
            lambda d: d["compiled"][0].pop("object"),
            lambda d: d["compiled"][0]["diagnostics"][0].pop("line"),
            lambda d: d["compiled"][0]["diagnostics"][0].update(extra=1),
            lambda d: d["compiled"][0].update(diagnostics=[1]),
        ]
        for damage in broken:
            data = copy.deepcopy(good)
            damage(data)
            self.assertIsNone(check.cached_compiled(self.tree, data))
        broken_symbols = [
            lambda d: d.pop("symbols"),
            lambda d: d["symbols"][0].pop("key"),
            lambda d: d["symbols"][0].update(key=5),
            lambda d: d["symbols"][0].update(extra=1),
            lambda d: d.update(symbols=[1]),
        ]
        for damage in broken_symbols:
            data = copy.deepcopy(good)
            damage(data)
            self.assertIsNone(check.cached_symbol_issues(data))

    def test_unit_count_mismatch_is_ignored(self):
        check.save_base_cache("k", make_results(self.tree, self.root), [])
        cache = check.load_base_cache("k")
        tree = copy.deepcopy(self.tree)
        tree.units.append(dict(tree.units[0], name="c.cpp"))
        self.assertIsNone(check.cached_compiled(tree, cache))

    def test_missing_object_is_ignored(self):
        results = make_results(self.tree, self.root)
        check.save_base_cache("k", results, [])
        cache = check.load_base_cache("k")
        results[0].object_path.unlink()
        self.assertIsNone(check.cached_compiled(self.tree, cache))

    def test_failed_unit_needs_no_object(self):
        results = make_results(self.tree, self.root)
        check.save_base_cache("k", results, [])
        cache = check.load_base_cache("k")
        loaded = check.cached_compiled(self.tree, cache)
        self.assertTrue(loaded[1].failed)
        self.assertIsNone(loaded[1].object_path)

    def test_cached_units_are_the_trees_units(self):
        check.save_base_cache("k", make_results(self.tree, self.root), [])
        loaded = check.cached_compiled(self.tree, check.load_base_cache("k"))
        self.assertIs(loaded[0].unit, self.tree.units[0])

    def test_save_replaces_and_leaves_no_temporary_file(self):
        results = make_results(self.tree, self.root)
        check.save_base_cache("first", results, None)
        check.save_base_cache("second", results, [])
        self.assertIsNone(check.load_base_cache("first"))
        self.assertIsNotNone(check.load_base_cache("second"))
        self.assertEqual([p.name for p in self.root.glob("*.tmp")], [])


if __name__ == "__main__":
    unittest.main()
