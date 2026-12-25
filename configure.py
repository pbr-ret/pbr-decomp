#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "RPBP01",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.3"
config.objdiff_tag = "v3.6.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-gdwarf-2")
if args.map:
    config.ldflags.append("-mapunused")
    config.ldflags.append("-listclosure")

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

cflags_includes = [
    "-i include",
    "-i libs/MSL/include",
    "-i libs/RVL_SDK/include",
    "-i libs/Runtime/include",
    "-i libs/RevoEX/include",
    "-i libs/MetroTRK/include",
    "-i libs/nw4r/include",
    f"-i build/{config.version}/include",
]

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-str reuse",
    "-enc SJIS",
    *cflags_includes,
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    cflags_base.extend(["-sym dwarf-2", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
    "-fp_contract on",
]

# Metrowerks C library flags
cflags_msl = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-str reuse,pool,readonly",
    "-enc SJIS",
    "-ipa file",
    "-use_lmw_stmw on",
    "-i libs/MSL_C/include",
    "-i libs/MetroTRK/include",
    "-i libs/RVL_SDK/include",
    "-i libs/Runtime/include",
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
    "-DNDEBUG=1",
]

# MetroTRK flags
cflags_trk = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline deferred,auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse,readonly",
    "-use_lmw_stmw on",
    "-sdata 0",
    "-sdata2 0",
    "-i libs/MetroTRK/include",
    "-i libs/RVL_SDK/include",
    "-i libs/MSL_C/include",
    "-i include",
    "-DMETRO_TRK",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
    "-DNDEBUG=1",
]

# RVL SDK flags
cflags_sdk = [
    *cflags_base,
    "-ipa file",
    "-inline auto",
    "-fp_contract off",
]

# NW4R flags
cflags_nw4r = [
    *cflags_sdk,
    "-DREVOLUTION",
]

# Main game flags
cflags_game = [
    *cflags_base,
    "-ipa file",
    "-inline on",
    "-fp_contract off",
    "-RTTI on",
]

# The gs library. Retail groups each header's weak inlines in their own
# .text section after the unit's code, which only -sym on reproduces.
cflags_gs = [
    *cflags_game,
    "-sym on",
]

config.linker_version = "GC/3.0a5.2"

config.src_dir = Path("src")


def RuntimeLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "runtime",
        "objects": objects,
        "src_dir": "libs/Runtime/src",
    }


def MSLLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/3.0a3",
        "cflags": cflags_msl,
        "progress_category": "runtime",
        "objects": objects,
        "src_dir": "libs/MSL_C/src",
    }


def TRKLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/2.7",
        "cflags": cflags_trk,
        "progress_category": "runtime",
        "objects": objects,
        "src_dir": "libs/MetroTRK/src",
    }


# Helper function for RVL SDK libraries
def RVLSDKLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": config.linker_version,
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": objects,
        "src_dir": "libs/RVL_SDK/src",
    }


# VF needs an older compiler than the rest of the SDK, and no floating point:
# with it, structure copies go through FPRs, which the original code never does.
def RVLSDKVFLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        **RVLSDKLib(lib_name, objects),
        "mw_version": "GC/3.0a5",
        "cflags": [*cflags_sdk, "-fp off"],
    }


def Nw4rLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": config.linker_version,
        "cflags": cflags_nw4r,
        "progress_category": "sdk",
        "objects": objects,
        "src_dir": "libs/nw4r/src",
    }


Matching = True  # Object matches and should be linked
NonMatching = False  # Object does not match and should not be linked
Equivalent = (
    config.non_matching
)  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    RuntimeLib(
        "Runtime.PPCEABI.H",
        [
            Object(NonMatching, "global_destructor_chain.c"),
            Object(NonMatching, "__init_cpp_exceptions.cpp"),
        ],
    ),
    MSLLib(
        "MSL_C",
        [
            Object(Matching, "FILE_POS.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/e_acos.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/e_asin.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/e_atan2.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/e_fmod.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/e_pow.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/e_rem_pio2.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/e_sqrt.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/k_cos.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/k_rem_pio2.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/k_sin.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/k_tan.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/s_atan.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/s_copysign.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/s_cos.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/s_floor.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/s_frexp.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/s_ldexp.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/s_sin.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/s_tan.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/w_acos.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/w_asin.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/w_atan2.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/w_fmod.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/w_pow.c"),
            Object(Matching, "MSL_Common_Embedded/Math/Double_precision/w_sqrt.c"),
            Object(Matching, "PPC_EABI/SRC/math_ppc.c"),
            Object(Matching, "ansi_files.c"),
            Object(Matching, "ansi_fp.c"),
            Object(Matching, "arith.c"),
            Object(Matching, "buffer_io.c"),
            Object(Matching, "direct_io.c"),
            Object(Matching, "extras.c"),
            Object(Matching, "file_io.c"),
            Object(Matching, "math_api.c"),
            Object(Matching, "math_sun.c"),
            Object(Matching, "mbstring.c"),
            Object(Matching, "mem.c"),
            Object(Matching, "mem_funcs.c"),
            Object(Matching, "misc_io.c"),
            Object(Matching, "printf.c", mw_version="GC/3.0a5.2"),
            Object(Matching, "scanf.c"),
            Object(Matching, "string.c"),
            Object(Matching, "strtold.c"),
            Object(Matching, "strtoul.c"),
            Object(Matching, "uart_console_io_gcn.c"),
            Object(Matching, "wchar_io.c"),
            Object(Matching, "wstring.c"),
        ],
    ),
    TRKLib(
        "MetroTRK",
        [
            Object(Matching, "debugger/embedded/MetroTRK/Portable/mainloop.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/nubevent.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/nubinit.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/msg.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/msgbuf.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/serpoll.c", extra_cflags=["-sdata 8"]),
            Object(Matching, "debugger/embedded/MetroTRK/Os/dolphin/usr_put.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/dispatch.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/msghndlr.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/support.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/mutex_TRK.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/notify.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Processor/ppc/Generic/flush_cache.c"),
            Object(NonMatching, "debugger/embedded/MetroTRK/Portable/mem_TRK.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/string_TRK.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Processor/ppc/Generic/mpc_7xx_603e.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Export/mslsupp.c"),
            Object(NonMatching, "debugger/embedded/MetroTRK/Os/dolphin/dolphin_trk.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Portable/main_TRK.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Os/dolphin/dolphin_trk_glue.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Os/dolphin/targcont.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Os/dolphin/target_options.c"),
            Object(Matching, "debugger/embedded/MetroTRK/Os/dolphin/UDP_Stubs.c"),
            Object(Matching, "gamedev/cust_connection/cc/exi2/GCN/EXI2_GDEV_GCN/main.c", extra_cflags=["-sdata 8"]),
            Object(Matching, "gamedev/cust_connection/utils/common/CircleBuffer.c"),
            Object(Matching, "gamedev/cust_connection/utils/gc/MWCriticalSection_gc.c"),
        ],
    ),
    RVLSDKLib(
        "os",
        [
            Object(Matching, "os/OSReset.c"),
            Object(Matching, "os/OSRtc.c"),
            Object(Matching, "os/OSSemaphore.c"),
            Object(Matching, "os/OSSync.c"),
            Object(Matching, "os/OSThread.c"),
            Object(Matching, "os/OSAlarm.c"),
            Object(Matching, "os/OSAlloc.c"),
            Object(Matching, "os/OSArena.c"),
            Object(Matching, "os/OSContext.c"),
            Object(Matching, "os/OSError.c"),
            Object(NonMatching, "os/OSExec.c"),
            Object(Matching, "os/OSFatal.c"),
            Object(Matching, "os/OSFont.c"),
            Object(Matching, "os/OSInterrupt.c"),
            Object(Matching, "os/OSLink.c"),
            Object(Matching, "os/OSMessage.c"),
            Object(Matching, "os/OSMemory.c"),
            Object(Matching, "os/OSMutex.c"),
            Object(NonMatching, "os/OSTime.c"),
            Object(Matching, "os/OSUtf.c"),
            Object(Matching, "os/OSIpc.c"),
            Object(Matching, "os/OS.c"),
            Object(Matching, "os/OSAudioSystem.c"),
            Object(Matching, "os/OSCache.c"),
            Object(Matching, "os/OSStateTM.c"),
            Object(Matching, "os/OSPlayRecord.c"),
            Object(Matching, "os/OSStateFlags.c"),
            Object(Matching, "os/OSNet.c"),
            Object(Matching, "os/OSNandbootInfo.c"),
            Object(NonMatching, "os/__ppc_eabi_init.cpp"),
        ],
    ),
    RVLSDKLib(
        "base",
        [
            Object(Matching, "base/PPCArch.c"),
        ],
    ),
    RVLSDKLib(
        "exi",
        [
            Object(Matching, "exi/EXIBios.c", extra_cflags=["-schedule off"]),
            Object(NonMatching, "exi/EXIUart.c"),
        ],
    ),
    RVLSDKLib(
        "si",
        [
            Object(NonMatching, "si/SISamplingRate.c"),
        ],
    ),
    RVLSDKLib(
        "db",
        [
            Object(Matching, "db/db.c"),
        ],
    ),
    RVLSDKLib(
        "vi",
        [
            Object(NonMatching, "vi/vi.c"),
            Object(Matching, "vi/i2c.c"),
            Object(Matching, "vi/vi3in1.c"),
        ],
    ),
    RVLSDKLib(
        "nand",
        [
            Object(Matching, "nand/nand.c"),
            Object(Matching, "nand/NANDOpenClose.c"),
            Object(Matching, "nand/NANDCore.c"),
        ],
    ),
    RVLSDKLib(
        "sc",
        [
            Object(Matching, "sc/scsystem.c"),
            Object(Matching, "sc/scapi.c"),
            Object(Matching, "sc/scapi_prdinfo.c"),
        ],
    ),
    RVLSDKLib(
        "axfx",
        [
            Object(NonMatching, "axfx/AXFXReverbHi.c"),
            Object(NonMatching, "axfx/AXFXReverbHiDpl2.c"),
            Object(NonMatching, "axfx/AXFXDelay.c"),
            Object(NonMatching, "axfx/AXFXChorus.c"),
            Object(NonMatching, "axfx/AXFXSrcCoef.c"),
            Object(NonMatching, "axfx/AXFXHooks.c"),
        ],
    ),
    RVLSDKVFLib(
        "vf",
        [
            Object(Matching, "vf/pf_clib.c"),
            Object(Matching, "vf/pf_code.c"),
            Object(Matching, "vf/pf_service.c"),
            Object(Matching, "vf/pf_str.c"),
            Object(Matching, "vf/pf_w_clib.c"),
            Object(Matching, "vf/pf_driver.c"),
            Object(Matching, "vf/pdm_bpb.c"),
            Object(Matching, "vf/pdm_disk.c"),
            Object(Matching, "vf/pdm_partition.c"),
            Object(Matching, "vf/pdm_mbr.c"),
            Object(Matching, "vf/pdm_dskmng.c"),
            Object(Matching, "vf/pf_cache.c"),
            Object(Matching, "vf/pf_cluster.c"),
            Object(Matching, "vf/pf_dir.c"),
            Object(Matching, "vf/pf_entry.c"),
            Object(Matching, "vf/pf_entry_iterator.c"),
            Object(Matching, "vf/pf_fat.c"),
            Object(Matching, "vf/pf_fat12.c"),
            Object(Matching, "vf/pf_fat16.c"),
            Object(NonMatching, "vf/pf_fat32.c"),
            Object(Matching, "vf/pf_file.c"),
            Object(Matching, "vf/pf_path.c"),
            Object(Matching, "vf/pf_sector.c"),
            Object(NonMatching, "vf/pf_volume.c"),
            Object(NonMatching, "vf/pf_cp932.c"),
            Object(Matching, "vf/pf_api_util.c"),
            Object(Matching, "vf/pf_errnum.c"),
            Object(Matching, "vf/pf_fclose.c"),
            Object(Matching, "vf/pf_finfo.c"),
            Object(Matching, "vf/pf_fopen.c"),
            Object(Matching, "vf/pf_fread.c"),
            Object(Matching, "vf/pf_fseek.c"),
            Object(Matching, "vf/pf_fwrite.c"),
            Object(Matching, "vf/pf_init_prfile2.c"),
            Object(Matching, "vf/pf_filelock.c"),
            Object(Matching, "vf/pf_system.c"),
            Object(Matching, "vf/d_vf.c"),
            Object(Matching, "vf/d_vf_sys.c"),
            Object(Matching, "vf/d_hash.c"),
            Object(Matching, "vf/d_time.c"),
            Object(Matching, "vf/d_common.c"),
            Object(Matching, "vf/nand_drv.c"),
            Object(Matching, "vf/sd_drv.c"),
        ],
    ),
    RVLSDKLib(
        "arc",
        [
            Object(Matching, "arc/arc.c"),
        ],
    ),
    RVLSDKLib(
        "usb",
        [
            Object(Matching, "usb/usb.c"),
        ],
    ),
    RVLSDKLib(
        "dsp",
        [
            Object(Matching, "dsp/dsp.c"),
            Object(Matching, "dsp/dsp_debug.c"),
            Object(Matching, "dsp/dsp_task.c"),
        ],
    ),
    RVLSDKLib(
        "nwc24",
        [
            Object(Matching, "nwc24/NWC24StdApi.c"),
            Object(Matching, "nwc24/NWC24FileApi.c"),
            Object(Matching, "nwc24/NWC24Config.c"),
            Object(Matching, "nwc24/NWC24Manage.c"),
            Object(Matching, "nwc24/NWC24MBoxCtrl.c"),
            Object(Matching, "nwc24/NWC24Mime.c"),
            Object(Matching, "nwc24/NWC24Schedule.c"),
            Object(Matching, "nwc24/NWC24FriendList.c"),
            Object(Matching, "nwc24/NWC24SecretFList.c"),
            Object(Matching, "nwc24/NWC24Time.c"),
            Object(Matching, "nwc24/NWC24Ipc.c"),
            Object(Matching, "nwc24/NWC24Download.c"),
            Object(Matching, "nwc24/NWC24System.c"),
        ],
    ),
    RVLSDKLib(
        "ai",
        [
            Object(Matching, "ai/ai.c"),
        ],
    ),
    RVLSDKLib(
        "ax",
        [
            Object(Matching, "ax/AX.c"),
            Object(Matching, "ax/AXAlloc.c"),
            Object(Matching, "ax/AXAux.c"),
            Object(Matching, "ax/AXCL.c"),
            Object(Matching, "ax/AXOut.c"),
            Object(Matching, "ax/AXSPB.c"),
            Object(Matching, "ax/AXVPB.c"),
            Object(Matching, "ax/AXComp.c"),
            Object(Matching, "ax/AXProf.c"),
        ],
    ),
    RVLSDKLib(
        "mtx",
        [
            Object(NonMatching, "mtx/mtx.c"),
            Object(Matching, "mtx/mtxvec.c"),
            Object(Matching, "mtx/mtx44.c"),
            Object(NonMatching, "mtx/vec.c"),
            Object(NonMatching, "mtx/quat.c"),
        ],
    ),
    RVLSDKLib(
        "gx",
        [
            Object(Matching, "gx/GXInit.c"),
            Object(Matching, "gx/GXFifo.c"),
            Object(Matching, "gx/GXAttr.c"),
            Object(Matching, "gx/GXMisc.c"),
            Object(Matching, "gx/GXGeometry.c"),
            Object(Matching, "gx/GXFrameBuf.c"),
            Object(NonMatching, "gx/GXLight.c"),
            Object(Matching, "gx/GXTexture.c"),
            Object(Matching, "gx/GXBump.c"),
            Object(Matching, "gx/GXTev.c"),
            Object(Matching, "gx/GXPixel.c"),
            Object(Matching, "gx/GXDraw.c"),
            Object(Matching, "gx/GXDisplayList.c"),
            Object(NonMatching, "gx/GXTransform.c"),
            Object(Matching, "gx/GXPerf.c"),
        ],
    ),
    RVLSDKLib(
        "dvd",
        [
            Object(Matching, "dvd/dvd.c"),
            Object(Matching, "dvd/dvdqueue.c"),
            Object(Matching, "dvd/dvderror.c"),
            Object(Matching, "dvd/dvdidutils.c"),
            Object(Matching, "dvd/dvdFatal.c"),
            Object(Matching, "dvd/dvd_broadway.c"),
            Object(Matching, "dvd/dvdfs.c"),
        ],
    ),
    RVLSDKLib(
        "mem",
        [
            Object(Matching, "mem/mem_heapCommon.c"),
            Object(Matching, "mem/mem_expHeap.c"),
            Object(Matching, "mem/mem_frameHeap.c"),
            Object(Matching, "mem/mem_allocator.c"),
            Object(Matching, "mem/mem_list.c"),
        ],
    ),
    RVLSDKLib(
        "cx",
        [
            Object(Matching, "cx/CXUncompression.c"),
        ],
    ),
    RVLSDKLib(
        "ipc",
        [
            Object(Matching, "ipc/ipcMain.c"),
            Object(Matching, "ipc/memory.c"),
            Object(Matching, "ipc/ipcProfile.c"),
            Object(Matching, "ipc/fs.c"),
        ],
    ),
    RVLSDKLib(
        "wpad",
        [
            Object(Matching, "wpad/WPADEncrypt.c"),
            Object(Matching, "wpad/debug_msg.c"),
            Object(Matching, "wpad/WPAD.c"),
        ],
    ),
    RVLSDKLib(
        "euart",
        [
            Object(Matching, "euart/euart.c"),
        ],
    ),
    Nw4rLib(
        "nw4r_ut",
        [
            Object(Matching, "ut/ut_list.cpp"),
            Object(Matching, "ut/ut_LinkList.cpp"),
            Object(Matching, "ut/ut_binaryFileFormat.cpp"),
            Object(Matching, "ut/ut_CharStrmReader.cpp"),
            Object(Matching, "ut/ut_TagProcessorBase.cpp"),
            Object(Matching, "ut/ut_IOStream.cpp"),
            Object(Matching, "ut/ut_FileStream.cpp"),
            Object(Matching, "ut/ut_DvdFileStream.cpp"),
            Object(Matching, "ut/ut_DvdLockedFileStream.cpp"),
            Object(Matching, "ut/ut_Font.cpp"),
            Object(Matching, "ut/ut_RomFont.cpp"),
            Object(Matching, "ut/ut_ResFontBase.cpp"),
            Object(Matching, "ut/ut_ResFont.cpp"),
            Object(Matching, "ut/ut_CharWriter.cpp"),
            Object(Matching, "ut/ut_TextWriterBase.cpp"),
        ],
    ),
    Nw4rLib(
        "nw4r_snd",
        [
            Object(Matching, "snd/snd_AxManager.cpp"),
            Object(Matching, "snd/snd_AxVoice.cpp"),
            Object(Matching, "snd/snd_AxVoiceManager.cpp"),
            Object(Matching, "snd/snd_AxfxImpl.cpp"),
            Object(Matching, "snd/snd_Bank.cpp"),
            Object(Matching, "snd/snd_BankFile.cpp"),
            Object(Matching, "snd/snd_BasicPlayer.cpp"),
            Object(Matching, "snd/snd_BasicSound.cpp"),
            Object(Matching, "snd/snd_Channel.cpp"),
            Object(Matching, "snd/snd_DisposeCallbackManager.cpp"),
            Object(Matching, "snd/snd_DvdSoundArchive.cpp"),
            Object(Matching, "snd/snd_EnvGenerator.cpp"),
            Object(Matching, "snd/snd_ExternalSoundPlayer.cpp"),
            Object(Matching, "snd/snd_FrameHeap.cpp"),
            Object(Matching, "snd/snd_FxChorus.cpp"),
            Object(Matching, "snd/snd_FxDelay.cpp"),
            Object(Matching, "snd/snd_FxReverbHi.cpp"),
            Object(Matching, "snd/snd_FxReverbHiDpl2.cpp"),
            Object(Matching, "snd/snd_FxReverbStd.cpp"),
            Object(Matching, "snd/snd_InstancePool.cpp"),
            Object(Matching, "snd/snd_Lfo.cpp"),
            Object(Matching, "snd/snd_MemorySoundArchive.cpp"),
            Object(NonMatching, "snd/snd_MidiSeqPlayer.cpp"),
            Object(Matching, "snd/snd_MmlParser.cpp"),
            Object(Matching, "snd/snd_MmlSeqTrack.cpp"),
            Object(Matching, "snd/snd_MmlSeqTrackAllocator.cpp"),
            Object(Matching, "snd/snd_NandSoundArchive.cpp"),
            Object(Matching, "snd/snd_RemoteSpeaker.cpp"),
            Object(Matching, "snd/snd_RemoteSpeakerManager.cpp"),
            Object(Matching, "snd/snd_SeqFile.cpp"),
            Object(Matching, "snd/snd_SeqPlayer.cpp"),
            Object(NonMatching, "snd/snd_SeqSound.cpp"),
            Object(Matching, "snd/snd_SeqSoundHandle.cpp"),
            Object(Matching, "snd/snd_SeqTrack.cpp"),
            Object(Matching, "snd/snd_Sound3DListener.cpp"),
            Object(Matching, "snd/snd_Sound3DManager.cpp"),
            Object(Matching, "snd/snd_SoundArchive.cpp"),
            Object(Matching, "snd/snd_SoundArchiveFile.cpp"),
            Object(Matching, "snd/snd_SoundArchiveLoader.cpp"),
            Object(Matching, "snd/snd_SoundArchivePlayer.cpp"),
            Object(Matching, "snd/snd_SoundHandle.cpp"),
            Object(Matching, "snd/snd_SoundHeap.cpp"),
            Object(Matching, "snd/snd_SoundPlayer.cpp"),
            Object(Matching, "snd/snd_SoundStartable.cpp"),
            Object(Matching, "snd/snd_SoundSystem.cpp"),
            Object(Matching, "snd/snd_SoundThread.cpp"),
            Object(Matching, "snd/snd_StrmChannel.cpp"),
            Object(Matching, "snd/snd_StrmFile.cpp"),
            Object(Matching, "snd/snd_StrmPlayer.cpp"),
            Object(Matching, "snd/snd_StrmSound.cpp"),
            Object(Matching, "snd/snd_StrmSoundHandle.cpp"),
            Object(Matching, "snd/snd_Task.cpp"),
            Object(Matching, "snd/snd_TaskManager.cpp"),
            Object(Matching, "snd/snd_TaskThread.cpp"),
            Object(Matching, "snd/snd_Voice.cpp"),
            Object(Matching, "snd/snd_VoiceManager.cpp"),
            Object(Matching, "snd/snd_Util.cpp"),
            Object(Matching, "snd/snd_WaveFile.cpp"),
            Object(Matching, "snd/snd_WaveSound.cpp"),
            Object(Matching, "snd/snd_WaveSoundHandle.cpp"),
            Object(Matching, "snd/snd_WsdFile.cpp"),
            Object(Matching, "snd/snd_WsdPlayer.cpp"),
            Object(Matching, "snd/snd_adpcm.cpp"),
        ],
    ),
    Nw4rLib(
        "nw4r_math",
        [
            Object(Matching, "math/math_triangular.cpp"),
        ],
    ),
    Nw4rLib(
        "nw4r_lyt",
        [
            Object(Matching, "lyt/lyt_pane.cpp"),
            Object(Matching, "lyt/lyt_group.cpp"),
            Object(Matching, "lyt/lyt_layout.cpp"),
            Object(Matching, "lyt/lyt_picture.cpp"),
            Object(Matching, "lyt/lyt_textBox.cpp"),
            Object(Matching, "lyt/lyt_window.cpp"),
            Object(Matching, "lyt/lyt_bounding.cpp"),
            Object(Matching, "lyt/lyt_material.cpp"),
            Object(Matching, "lyt/lyt_texMap.cpp"),
            Object(Matching, "lyt/lyt_drawInfo.cpp"),
            Object(Matching, "lyt/lyt_animation.cpp"),
            Object(Matching, "lyt/lyt_resourceAccessor.cpp"),
            Object(Matching, "lyt/lyt_arcResourceAccessor.cpp"),
            Object(Matching, "lyt/lyt_common.cpp"),
        ],
    ),
    {
        "lib": "game",
        "mw_version": config.linker_version,
        "cflags": cflags_game,
        "progress_category": "game",
        "objects": [
            Object(NonMatching, "main.cpp"),
            Object(Matching, "ds/battle/battle_io_command.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/battle/battle_display.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/battle/battle_main.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/battle/battle_system.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/battle/battle_controller.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/battle/battle_controller_player.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/battle/battle_lib.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/battle/battle_script.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/DSbridge.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(NonMatching, ".unsorted/800559D4.cpp"),
            Object(Matching, ".unsorted/8005B4A4.cpp"),
            Object(Matching, ".unsorted/80177C24.cpp"),
        ],
    },
    {
        "lib": "gs",
        "mw_version": config.linker_version,
        "cflags": cflags_gs,
        "progress_category": "game",
        "objects": [
            Object(Matching, "gs/operators.cpp"),
            Object(Matching, "gs/GSmem.cpp"),
            Object(Matching, "gs/cache/GScache.cpp"),
            Object(Matching, "gs/cache/GScacheScratchpad.cpp"),
            Object(Matching, "gs/cache/GScachePool.cpp"),
            Object(Matching, "gs/GSfile.cpp"),
            Object(NonMatching, "gs/GSnand.cpp"),  # 801DCE6C
            Object(Matching, "gs/scene/GSanimationPlayer.cpp"),  # 801DD5C8
            Object(Matching, "gs/scene/GSanimationObject.cpp"),  # 801DD8C0
            Object(NonMatching, "gs/scene/GScamera.cpp"),
            Object(NonMatching, "gs/scene/GSvolume.cpp"),
            Object(NonMatching, "gs/GSsceneData.cpp"),  # 801E0A54
            Object(Matching, "gs/scene/GSjoint.cpp"),
            Object(NonMatching, "gs/scene/GSlensFlare.cpp"),
            Object(NonMatching, "gs/scene/GSlight.cpp"),
            Object(NonMatching, "gs/scene/GSmaterial.cpp"),
            Object(NonMatching, "gs/scene/GSmesh.cpp"),
            Object(NonMatching, "gs/scene/GSmodel.cpp"),
            Object(NonMatching, "gs/scene/GSnull.cpp"),
            Object(NonMatching, "gs/GSobject.cpp"),  # 801F40E0
            Object(NonMatching, "gs/scene/GSparticle.cpp"),
            Object(Matching, "gs/GSscene.cpp"),  # 801FA094
            Object(NonMatching, "gs/GShierarchyModule.cpp"),  # 802000BC
            Object(NonMatching, "gs/GSmenuModule.cpp"),
            Object(NonMatching, "gs/math/GSboundingBox.cpp"),
            Object(Matching, "gs/math/GSmtx44.cpp"),  # 80223694
            Object(Matching, "gs/math/GSrand.cpp"),  # 80223830
            Object(Matching, "gs/math/GStrig.cpp"),
            Object(Matching, "gs/math/GSquat.cpp"),
            Object(Matching, "gs/math/GSmathInit.cpp"),
            Object(Matching, "gs/GStask.cpp"),
            Object(Matching, "gs/GSthread.cpp"),
            Object(Matching, "gs/GStimeline.cpp"),
            Object(NonMatching, ".unsorted/80226364.cpp"),
            Object(NonMatching, "gs/render/GSrender.cpp"),
            Object(NonMatching, "gs/render/8023234C.cpp"),
            Object(NonMatching, "gs/render/8023283C.cpp"),
            Object(NonMatching, "gs/render/80232D24.cpp"),
            Object(NonMatching, "gs/render/802353F8.cpp"),
            Object(Matching, "gs/render/GSrenderLight.cpp"),
            Object(NonMatching, "gs/render/80235A74.cpp"),
            Object(Matching, "gs/render/GSmodelViewStack.cpp"),
            Object(Matching, "gs/render/GSrenderModule.cpp"),
            Object(NonMatching, "gs/render/GSrenderPass.cpp"),
            Object(NonMatching, "gs/render/80237794.cpp"),
            Object(NonMatching, "gs/render/802377BC.cpp"),
            Object(NonMatching, "gs/render/GSrenderTarget.cpp"),
            Object(Matching, "gs/render/8023B64C.cpp"),
            Object(NonMatching, "gs/render/8023B9F4.cpp"),
            Object(NonMatching, "gs/render/GStexture.cpp"),
            Object(NonMatching, "gs/render/8023EA44.cpp"),
            Object(NonMatching, "gs/GSvideo.cpp"),
            Object(NonMatching, "gs/input/GSinput.cpp"),
            Object(NonMatching, "gs/input/802448E8.cpp"),
            Object(Matching, "gs/fsys/GSfsysMem.cpp"),
            Object(Matching, "gs/fsys/GSfsysChunk.cpp"),
            Object(Matching, "gs/fsys/GSfsysCache.cpp"),
            Object(Matching, "gs/fsys/GSfsysRead.cpp"),
            Object(Matching, "gs/fsys/GSfsysStream.cpp"),
            Object(NonMatching, "gs/fsys/80247038.cpp"),
            Object(NonMatching, "gs/fsys/GSfsys.cpp"),
            Object(Matching, ".unsorted/80249B7C.cpp"),
            Object(Matching, ".unsorted/80249BA0.cpp"),
            Object(Matching, "gs/debug/regionOverride.cpp"),
            Object(Matching, "gs/GSlinkedList.cpp"),  # 80249BF0
            Object(Matching, ".unsorted/8025B6AC.cpp"),
        ],
    },
    {
        "lib": "unsorted",
        "mw_version": config.linker_version,
        "cflags": cflags_game,
        "progress_category": "unsorted",
        "objects": [
            Object(NonMatching, ".unsorted/8000748C.cpp"),
            Object(Matching, ".unsorted/80007940.cpp"),
            Object(Matching, ".unsorted/800079C0.cpp"),
            Object(Matching, ".unsorted/80007A40.cpp"),
            Object(Matching, ".unsorted/80007AC4.cpp"),
            Object(NonMatching, ".unsorted/800097D8.cpp"),
            Object(NonMatching, ".unsorted/8000A7C4.cpp"),
            Object(NonMatching, ".unsorted/8000AAC4.cpp"),
            Object(NonMatching, ".unsorted/8000ADC0.cpp"),
            Object(NonMatching, ".unsorted/80024914.cpp"),
            Object(Matching, ".unsorted/80025390.cpp"),
            Object(Matching, ".unsorted/800284B0.cpp"),
            Object(NonMatching, ".unsorted/8002A910.cpp"),
            Object(Matching, ".unsorted/8002ABE8.cpp"),
            Object(Matching, ".unsorted/8002BB44.cpp"),
            Object(Matching, ".unsorted/8002CB00.cpp"),
            Object(Matching, ".unsorted/8002DE2C.cpp"),
            Object(NonMatching, ".unsorted/80030134.cpp"),
            Object(NonMatching, ".unsorted/80030320.cpp"),
            Object(NonMatching, ".unsorted/80030BA0.cpp"),
            Object(Matching, ".unsorted/800310D8.cpp"),
            Object(NonMatching, ".unsorted/80031544.cpp"),
            Object(NonMatching, ".unsorted/800321E4.cpp"),
            Object(NonMatching, ".unsorted/800324A8.cpp"),
            Object(NonMatching, ".unsorted/80032BC8.cpp"),
            Object(Matching, ".unsorted/80032E60.cpp"),
            Object(NonMatching, ".unsorted/80032FE8.cpp"),
            Object(Matching, ".unsorted/80035CB0.cpp"),
            Object(NonMatching, ".unsorted/80036F88.cpp"),
            Object(NonMatching, ".unsorted/8003E03C.cpp"),
            Object(NonMatching, ".unsorted/8003E854.cpp"),
            Object(NonMatching, ".unsorted/800400E8.cpp"),
            Object(NonMatching, ".unsorted/800447E4.cpp"),
            Object(NonMatching, ".unsorted/80044F28.cpp"),
            Object(Matching, ".unsorted/800477E8.cpp"),
            Object(Matching, ".unsorted/800478C0.cpp"),
            Object(NonMatching, ".unsorted/80048728.cpp"),
            Object(NonMatching, ".unsorted/80049084.cpp"),
            Object(NonMatching, ".unsorted/8004ACF4.cpp"),
            Object(NonMatching, ".unsorted/8004D724.cpp"),
            Object(NonMatching, ".unsorted/8004DE88.cpp"),
            Object(NonMatching, ".unsorted/8004E9F0.cpp"),
            Object(NonMatching, ".unsorted/8004F37C.cpp"),
            Object(Matching, ".unsorted/8005018C.cpp"),
            Object(NonMatching, ".unsorted/80050324.cpp"),
            Object(NonMatching, ".unsorted/80055504.cpp"),
            Object(Matching, ".unsorted/800598F8.cpp"),
            Object(NonMatching, ".unsorted/8005A588.cpp"),
            Object(NonMatching, ".unsorted/8005CEAC.cpp", extra_cflags=["-O4,s"]),
            Object(Matching, ".unsorted/8006A878.cpp"),
            Object(NonMatching, ".unsorted/8006E554.cpp"),
            Object(NonMatching, ".unsorted/8007CFB0.cpp"),
            Object(NonMatching, ".unsorted/8007F8C4.cpp"),
            Object(Matching, ".unsorted/8008A2D4.cpp"),
            Object(Matching, ".unsorted/8008D8CC.cpp"),
            Object(Matching, ".unsorted/80091268.cpp"),
            Object(Matching, ".unsorted/80094DC0.cpp"),
            Object(NonMatching, ".unsorted/8009598C.cpp"),
            Object(Matching, ".unsorted/8009A2BC.cpp"),
            Object(Matching, ".unsorted/8009C1A8.cpp"),
            Object(NonMatching, ".unsorted/8009F6C4.cpp"),
            Object(Matching, ".unsorted/800AA038.cpp"),
            Object(NonMatching, ".unsorted/800AA470.cpp", extra_cflags=["-O4,s"]),
            Object(NonMatching, ".unsorted/800B9E10.cpp"),
            Object(NonMatching, ".unsorted/800C5968.cpp", extra_cflags=["-O4,s"]),
            Object(NonMatching, ".unsorted/800D7C90.cpp", extra_cflags=["-O4,s"]),
            Object(NonMatching, ".unsorted/800E4234.cpp", extra_cflags=["-O4,s"]),
            Object(NonMatching, ".unsorted/800E96C4.cpp"),
            Object(NonMatching, ".unsorted/800F8AC4.cpp"),
            Object(NonMatching, ".unsorted/80104354.cpp", extra_cflags=["-O4,s"]),
            Object(NonMatching, ".unsorted/801166F8.cpp"),
            Object(NonMatching, ".unsorted/8011B19C.cpp"),
            Object(Matching, ".unsorted/8011C954.cpp"),
            Object(Matching, ".unsorted/8011C974.cpp"),
            Object(Matching, ".unsorted/8011E1FC.cpp", extra_cflags=["-O4,s"]),
            Object(Matching, ".unsorted/8012F0D8.cpp"),
            Object(Matching, ".unsorted/80131CF0.cpp"),
            Object(NonMatching, ".unsorted/8013A930.cpp", extra_cflags=["-O4,s"]),
            Object(Matching, ".unsorted/8013F044.cpp"),
            Object(Matching, ".unsorted/8014FEA8.cpp"),
            Object(Matching, ".unsorted/80151474.cpp"),
            Object(NonMatching, ".unsorted/80155B50.cpp"),
            Object(NonMatching, ".unsorted/80157854.cpp"),
            Object(NonMatching, ".unsorted/801581B8.cpp"),
            Object(NonMatching, ".unsorted/80158E50.cpp"),
            Object(NonMatching, ".unsorted/8015D390.cpp"),
            Object(Matching, ".unsorted/80162784.cpp"),
            Object(Matching, ".unsorted/80162B70.cpp"),
            Object(Matching, ".unsorted/8016340C.cpp"),
            Object(Matching, ".unsorted/80163674.cpp"),
            Object(Matching, ".unsorted/80164CE8.cpp"),
            Object(Matching, ".unsorted/80164E3C.cpp"),
            Object(Matching, ".unsorted/80164FA0.cpp"),
            Object(Matching, ".unsorted/80165534.cpp"),
            Object(Matching, ".unsorted/80166D6C.cpp"),
            Object(Matching, ".unsorted/80167298.cpp"),
            Object(Matching, ".unsorted/80167820.cpp"),
            Object(Matching, ".unsorted/80167994.cpp"),
            Object(Matching, ".unsorted/801679F8.cpp"),
            Object(Matching, ".unsorted/801682D0.cpp"),
            Object(Matching, ".unsorted/80168798.cpp"),
            Object(Matching, ".unsorted/80168C1C.cpp"),
            Object(Matching, ".unsorted/80169268.cpp"),
            Object(NonMatching, ".unsorted/801697AC.cpp"),
            Object(Matching, ".unsorted/8016A25C.cpp"),
            Object(Matching, ".unsorted/8016E2B8.cpp"),
            Object(Matching, ".unsorted/8016EFCC.cpp"),
            Object(NonMatching, ".unsorted/801708DC.cpp"),
            Object(Matching, ".unsorted/80176EB4.cpp"),
            Object(Matching, ".unsorted/8017B4B8.cpp"),
            Object(Matching, ".unsorted/8017C588.cpp"),
            Object(Matching, ".unsorted/8017C980.cpp", extra_cflags=["-O4,s"]),
            Object(Matching, ".unsorted/8017CC8C.cpp", extra_cflags=["-O4,s"]),
            Object(Matching, ".unsorted/8017E3F4.cpp", extra_cflags=["-O4,s"]),
            Object(Matching, ".unsorted/8017E954.cpp", extra_cflags=["-O4,s"]),
            Object(Matching, ".unsorted/80185AE0.cpp", extra_cflags=["-O4,s"]),
            Object(Matching, ".unsorted/8018777C.cpp", extra_cflags=["-O4,s"]),
            Object(Matching, ".unsorted/8019A8B0.cpp"),
            Object(Matching, ".unsorted/8019BEC4.cpp", extra_cflags=["-O4,s"]),
            Object(Matching, ".unsorted/801A0C34.cpp"),
            Object(NonMatching, ".unsorted/801A5A54.cpp", extra_cflags=["-O4,s", "-inline off"]),
            Object(NonMatching, ".unsorted/801BF200.cpp"),
            Object(
                Matching,
                ".unsorted/801C6B64.cpp",
                cflags=cflags_runtime,
                mw_version=config.linker_version,
            ),
            Object(
                Matching,
                ".unsorted/801C7830.cpp",
                cflags=cflags_runtime,
                mw_version=config.linker_version,
            ),
            Object(
                Matching,
                ".unsorted/801C9584.cpp",
                cflags=[*cflags_msl, "-lang=c"],
                mw_version="GC/3.0a3",
            ),
            Object(
                Matching,
                ".unsorted/801CA0F4.cpp",
                cflags=[*cflags_msl, "-lang=c"],
                mw_version="GC/3.0a3",
            ),
            Object(
                Matching,
                ".unsorted/801CCBCC.cpp",
                cflags=[*cflags_msl, "-lang=c"],
                mw_version="GC/3.0a3",
            ),
            Object(
                Matching,
                ".unsorted/801CFC00.cpp",
                cflags=[*cflags_msl, "-lang=c"],
                mw_version="GC/3.0a3",
            ),
            Object(
                Matching,
                ".unsorted/801D8C30.cpp",
                cflags=[*cflags_trk, "-lang=c"],
                mw_version="GC/2.7",
            ),
            # Two files of one library: without -ipa file, which would inline exi2.c into DebuggerDriver.c.
            Object(
                Matching,
                ".unsorted/801D9F70.cpp",
                cflags=[*cflags_base, "-inline auto", "-fp_contract off", "-lang=c"],
                mw_version="GC/3.0a3",
            ),
            Object(Matching, ".unsorted/801E07E8.cpp"),
            Object(Matching, ".unsorted/801E0810.cpp"),
            Object(NonMatching, ".unsorted/801FA38C.cpp"),
            Object(NonMatching, ".unsorted/801FB42C.cpp"),
            Object(NonMatching, ".unsorted/801FF308.cpp"),
            Object(NonMatching, ".unsorted/80204058.cpp"),
            Object(NonMatching, ".unsorted/80205954.cpp"),
            Object(NonMatching, ".unsorted/802078B8.cpp"),
            Object(NonMatching, ".unsorted/80207C4C.cpp"),
            Object(NonMatching, ".unsorted/8020B4F8.cpp"),
            Object(NonMatching, ".unsorted/8020CA38.cpp"),
            Object(NonMatching, ".unsorted/8020D250.cpp"),
            Object(NonMatching, ".unsorted/8020EB1C.cpp"),
            Object(NonMatching, ".unsorted/8020F998.cpp"),
            Object(NonMatching, ".unsorted/80211564.cpp"),
            Object(NonMatching, ".unsorted/80211A04.cpp"),
            Object(NonMatching, ".unsorted/80213694.cpp"),
            Object(NonMatching, ".unsorted/80219E48.cpp"),
            Object(NonMatching, ".unsorted/8021C220.cpp"),
            Object(NonMatching, ".unsorted/8021CAA0.cpp"),
            Object(NonMatching, ".unsorted/8021D0E0.cpp"),
            Object(NonMatching, ".unsorted/8021D424.cpp"),
            Object(NonMatching, ".unsorted/8021EA48.cpp"),
            Object(NonMatching, ".unsorted/8021FB44.cpp"),
            Object(NonMatching, ".unsorted/80220DC4.cpp"),
            Object(NonMatching, ".unsorted/802233C8.cpp"),
            Object(NonMatching, ".unsorted/802236C0.cpp"),
            Object(NonMatching, ".unsorted/8022494C.cpp"),
            Object(NonMatching, ".unsorted/80224B10.cpp"),
            Object(NonMatching, ".unsorted/80225E44.cpp"),
            Object(NonMatching, ".unsorted/8022773C.cpp"),
            Object(Matching, ".unsorted/80228970.cpp"),
            Object(NonMatching, ".unsorted/80228B0C.cpp"),
            Object(NonMatching, ".unsorted/8022910C.cpp"),
            Object(NonMatching, ".unsorted/8022D72C.cpp"),
            Object(NonMatching, ".unsorted/80230BD4.cpp"),
            Object(NonMatching, ".unsorted/80240060.cpp"),
            Object(NonMatching, ".unsorted/8024052C.cpp"),
            Object(NonMatching, ".unsorted/80249D38.cpp"),
            Object(NonMatching, ".unsorted/80250F18.cpp"),
            Object(Matching, ".unsorted/80253FEC.cpp"),
            Object(Matching, ".unsorted/80254260.cpp"),
            Object(NonMatching, ".unsorted/80254460.cpp"),
            Object(NonMatching, ".unsorted/8025716C.cpp"),
            Object(NonMatching, ".unsorted/80259AA4.cpp"),
            Object(NonMatching, ".unsorted/8025A710.cpp"),
            Object(NonMatching, ".unsorted/8025AD84.cpp"),
            Object(NonMatching, ".unsorted/8025B164.cpp"),
            Object(NonMatching, ".unsorted/8025B6E8.cpp"),
            Object(Matching, ".unsorted/8025D3B8.cpp"),
            Object(Matching, ".unsorted/8025D7CC.cpp"),
            Object(Matching, ".unsorted/8025DCC0.cpp"),
            Object(NonMatching, ".unsorted/8025DF80.cpp"),
            Object(Matching, ".unsorted/8025E348.cpp"),
            Object(Matching, ".unsorted/8025E86C.cpp"),
            Object(Matching, ".unsorted/8025EC68.cpp"),
            Object(Matching, ".unsorted/8025F07C.cpp"),
            Object(Matching, ".unsorted/8025FFF8.cpp"),
            Object(Matching, ".unsorted/802609E0.cpp"),
            Object(NonMatching, ".unsorted/8026138C.cpp"),
            Object(Matching, ".unsorted/80262B00.cpp"),
            Object(NonMatching, ".unsorted/80262E90.cpp"),
            Object(Matching, ".unsorted/80263CBC.cpp"),
            Object(Matching, ".unsorted/802674CC.cpp"),
            Object(Matching, ".unsorted/8038F1CC.cpp"),
            Object(NonMatching, ".unsorted/8038F424.cpp"),
            Object(NonMatching, ".unsorted/8039A068.cpp"),
            Object(NonMatching, ".unsorted/8026BB40.cpp"),
            Object(Matching, ".unsorted/8026FC14.cpp"),
            Object(Matching, ".unsorted/80272BCC.cpp"),
            Object(Matching, ".unsorted/80275DEC.cpp"),
            Object(Matching, ".unsorted/80276120.cpp"),
            Object(NonMatching, ".unsorted/8027738C.cpp"),
            Object(NonMatching, ".unsorted/80277498.cpp"),
            Object(NonMatching, ".unsorted/8027C5C0.cpp"),
            Object(Matching, ".unsorted/8027CCC4.cpp"),
            Object(NonMatching, ".unsorted/8027CE24.cpp"),
            Object(Matching, ".unsorted/8027D5D8.cpp"),
            Object(NonMatching, ".unsorted/80281F38.cpp"),
            Object(NonMatching, ".unsorted/8028680C.cpp"),
            Object(NonMatching, ".unsorted/8029259C.cpp", extra_cflags=["-inline auto"]),
            Object(NonMatching, ".unsorted/80294B5C.cpp", extra_cflags=["-inline auto"]),
            Object(NonMatching, ".unsorted/802959F8.cpp", extra_cflags=["-inline auto"]),
            Object(Matching, ".unsorted/802973F8.cpp"),
            Object(Matching, ".unsorted/80297890.cpp"),
            Object(NonMatching, ".unsorted/8029B918.cpp"),
            Object(Matching, ".unsorted/802A2904.cpp", extra_cflags=["-inline auto"]),
            Object(Matching, ".unsorted/802A5B28.cpp"),
            Object(Matching, ".unsorted/802AD0D4.cpp"),
            Object(Matching, ".unsorted/802B2D18.cpp"),
            Object(NonMatching, ".unsorted/802B4CC0.cpp"),
            Object(Matching, ".unsorted/802EA66C.cpp"),
            Object(Matching, ".unsorted/802EC97C.cpp"),
            Object(NonMatching, ".unsorted/802ED204.cpp"),
            Object(NonMatching, ".unsorted/8031C124.cpp"),
            Object(Matching, ".unsorted/803D9EB4.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/trainer_info.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/field_battle_data_transfer.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(NonMatching, "ds/pokemon.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/party.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/trainer_data.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/move_table.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/charcode_util.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/overlay_manager.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, ".unsorted/803DEEA4.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/strbuf.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/charcode.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/message_util.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/string_template.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/message.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/convert_pokemon.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
            Object(Matching, "ds/convert_save.cpp", extra_cflags=["-O4,s", "-inline noauto"]),
        ],
    },
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("runtime", "MetroWerks Runtime"),
    ProgressCategory("sdk", "RVL SDK"),
    ProgressCategory("unsorted", "Unsorted"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
