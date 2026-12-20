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
    EXE,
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
    "GXXE01",  # 0
    "NXXJ01"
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
    help="path to ninja binary (optional)"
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
config.binutils_tag = "2.42-1"
config.compilers_tag = "20250812"
config.dtk_tag = "v1.7.4"
config.objdiff_tag = "v3.4.0"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.0-beta.4"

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
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

if config.version == "GXXE01":
    from tools.check_packed import STREAMS as PACKED_STREAMS
    from tools.extract_pokecolo_assets import ASSET_GROUPS

    config.source_dol = True
    extractor = Path("tools/extract_pokecolo_assets.py")
    retail_dol = Path("orig/GXXE01/sys/main.dol")
    config.reconfig_deps.append(extractor)
    config.custom_build_rules = [
        {
            "name": "retail_assets",
            "command": '$python "$extractor" --dol "$dol" --group "$group" --output-dir "$asset_dir"',
            "description": "Extract private $group initializers",
            "restat": True,
        }
    ]
    config.custom_build_steps = {"pre-compile": []}
    for group, assets in ASSET_GROUPS.items():
        asset_dir = config.out_path() / "include/game" / group
        config.custom_build_steps["pre-compile"].append(
            {
                "rule": "retail_assets",
                "outputs": [asset_dir / (name + ".inc") for name, _, _ in assets],
                "inputs": [retail_dol],
                "implicit": [extractor],
                "variables": {
                    "extractor": extractor,
                    "dol": retail_dol,
                    "group": group,
                    "asset_dir": asset_dir,
                },
            }
        )

    # The battle command streams hold 32-bit pointers at byte offsets, which
    # DTK's split drops. Assemble their objdiff targets from the retail DOL
    # with the relocations at the exact offsets (docs/packed_commands.md).
    packed_checker = Path("tools/check_packed.py")
    packed_dir = config.out_path() / "packed"
    binutils_dir = config.binutils_path or config.build_dir / "binutils"
    config.reconfig_deps.append(packed_checker)
    config.custom_build_rules.append(
        {
            "name": "packed_targets",
            "command": '$python "$checker" --assembler "$assembler" --emit "$out_dir"',
            "description": "Assemble packed battle command targets",
        }
    )
    config.custom_build_steps["post-compile"] = [
        {
            "rule": "packed_targets",
            "outputs": [packed_dir / f"{name}.o" for name in PACKED_STREAMS],
            "inputs": [retail_dol, Path("config/GXXE01/symbols.txt")],
            "implicit": [packed_checker, binutils_dir],
            "variables": {
                "checker": packed_checker,
                "assembler": binutils_dir / f"powerpc-eabi-as{EXE}",
                "out_dir": packed_dir,
            },
        }
    ]
    for name in PACKED_STREAMS:
        config.objdiff_target_overrides[f"game/pxdvs/app/fight/fightSeq/{name}.c"] = (
            packed_dir / f"{name}.o"
        )

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    # "-W all",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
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
]

# Runtime and MSL headers form a separate libc environment.
cflags_msl = [flag for flag in cflags_runtime if not flag.startswith("-i ")]
cflags_msl += [
    "-DPLATFORM_GCN=1",
    "-i include/PowerPC_EABI_Support/compat",
    "-i include/PowerPC_EABI_Support/MSL_C/MSL_Common/Include",
    "-i include/PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Include",
    "-i include/PowerPC_EABI_Support/MSL_C/PPC_EABI/Include",
    "-i include/PowerPC_EABI_Support/Runtime/Inc",
]

# Input handling uses the original unoptimized recipe and MSL math inlines.
cflags_xd_input = [
    *cflags_runtime,
    "-O0",
    "-opt peephole,schedule",
    "-inline deferred,noauto",
    "-DPLATFORM_GCN=1",
    "-DMSL_INLINE=inline",
    "-DMSL_USE_INLINES=1",
    "-i include/PowerPC_EABI_Support/MSL_C/MSL_Common/Include",
    "-i include/PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Include",
]

# Accessor units use balanced optimization with automatic inlining.
cflags_xd_app_balanced = [flag for flag in cflags_runtime if not flag.startswith("-O")]
cflags_xd_app_balanced += ["-O4"]

# Battle objects use balanced optimization, without inherited speed flags.
cflags_xd_app_fight = [flag for flag in cflags_runtime
                       if not flag.startswith(("-O", "-inline"))]
cflags_xd_app_fight += ["-O4", "-inline noauto"]

#pokemon object
cflags_xd_app_pokemon = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-O4",
    "-inline noauto",
]
cflags_xd_app_pokemon.remove("-O4,p")
cflags_xd_app_pokemon.remove("-inline auto")

# Gimmick objects were built unoptimized, without contracted floating-point ops.
cflags_xd_gimmick = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O0,p",
    "-inline off",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract off",
    "-str reuse",
    "-multibyte",
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
    "-DNDEBUG=1",
    "-gccinc",
    "-common off",
]

# THP was built with an older SDK compiler that predates GCC-style includes.
cflags_thp = [
    "-nodefaults",
    "-proc gekko",
    "-O4,p",
    "-inline auto",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-RTTI off",
    "-str reuse,pool",
    "-sdata 8",
    "-sdata2 8",
    "-maxerrors 1",
    "-i src/game/pxdvs/GSAPI/GSmovie",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

cflags_trk = [
    *cflags_base,
    "-i include/runtime_libs",
    "-i include/libc",
    "-i include/dolphin",
    "-DPLATFORM_GCN=1",
    "-use_lmw_stmw on",
    "-rostr",
    "-str reuse",
    "-gccinc",
    "-common off",
    "-inline deferred,auto",
    "-char signed",
    "-sdata 0",
    "-sdata2 0",
]

cflags_dolphin = [
    *cflags_base,
    "-char unsigned",
    "-sym on",
    "-fp_contract off",
    "-warn pragmas",
    "-requireprotos",
    "-D__GEKKO__",
    "-i include/libc",
    "-ir src/dolphin",
]

cflags_dolphin_exibios = cflags_dolphin[:]
cflags_dolphin_exibios.remove("-O4,p")  # need to remove this flag for EXIBios.c

cflags_musyx = [
    "-proc gekko",
    "-nodefaults",
    "-nosyspath",
    "-i include",
    "-i extern/musyx/include",
    "-i include/libc",
    "-inline auto,depth=4",
    "-O4,p",
    "-fp hard",
    "-enum int",
    "-sym on",
    "-Cpp_exceptions off",
    "-str reuse,pool,readonly",
    "-fp_contract off",
    "-DMUSY_TARGET=MUSY_TARGET_DOLPHIN",
]

cflags_musyx_debug = [
    "-proc gecko",
    "-fp hard",
    "-nodefaults",
    "-nosyspath",
    "-i include",
    "-i extern/musyx/include",
    "-i include/libc",
    "-g",
    "-sym on",
    "-D_DEBUG=1",
    "-fp hard",
    "-enum int",
    "-Cpp_exceptions off",
    "-DMUSY_TARGET=MUSY_TARGET_DOLPHIN",
]

config.linker_version = "GC/2.6"


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object], patch=2 if config.version == "NXXJ01" else 1) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": [*cflags_dolphin, f"-DSDK_REVISION={patch}"],
        "progress_category": "sdk",
        "objects": objects,
    }


def MusyX(objects, mw_version="GC/1.3.2", debug=False, major=2, minor=0, patch=3 if version_num == 7 else 0):
    cflags = cflags_musyx if not debug else cflags_musyx_debug
    return {
        "lib": "musyx",
        "mw_version": mw_version,
        "src_dir": "extern/musyx/src",
        "host": False,
        "cflags": [
            *cflags,
            f"-DMUSY_VERSION_MAJOR={major}",
            f"-DMUSY_VERSION_MINOR={minor}",
            f"-DMUSY_VERSION_PATCH={patch}",
        ],
        "progress_category": "sdk",
        "objects": objects,
        "shift_jis": False,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    DolphinLib(
        "base",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/base/PPCArch.c"),
        ],
    ),
    DolphinLib(
        "os",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OS.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSAlarm.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSArena.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSAudioSystem.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSCache.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSContext.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSError.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSExec.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSFatal.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSFont.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSInterrupt.c"),
            Object(MatchingFor("GXXE01"), "dolphin/os/OSLink.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSMemory.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSMutex.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSReboot.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSReset.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSResetSW.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSRtc.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSSync.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSThread.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/OSTime.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/__start.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/os/__ppc_eabi_init.c"),
        ],
    ),
    DolphinLib(
        "db",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/db/db.c"),
        ],
    ),
    DolphinLib(
        "mtx",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/mtx/mtx.c", extra_cflags=["-char signed"]),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/mtx/mtxvec.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/mtx/mtx44.c", extra_cflags=["-char signed"]),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/mtx/vec.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/mtx/quat.c"),
        ],
    ),
    DolphinLib(
        "dvd",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/dvd/dvdlow.c", extra_cflags=["-char signed"]),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/dvd/dvdfs.c", extra_cflags=["-char signed"]),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/dvd/dvd.c", extra_cflags=["-char signed"]),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/dvd/dvdqueue.c", extra_cflags=["-char signed"]),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/dvd/dvderror.c", extra_cflags=["-char signed"]),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/dvd/dvdidutils.c", extra_cflags=["-char signed"]),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/dvd/dvdFatal.c", extra_cflags=["-char signed"]),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/dvd/fstload.c", extra_cflags=["-char signed"]),
        ],
    ),
    DolphinLib(
        "vi",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/vi/vi.c"),
        ],
    ),
    DolphinLib(
        "pad",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/pad/Pad.c"),
        ],
    ),
    DolphinLib(
        "ai",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/ai/ai.c"),
        ],
    ),
    DolphinLib(
        "ar",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/ar/ar.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/ar/arq.c"),
        ],
    ),
    DolphinLib(
        "dsp",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/dsp/dsp.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/dsp/dsp_debug.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/dsp/dsp_task.c"),
        ],
    ),
    DolphinLib(
        "card",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDBios.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDUnlock.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDRdwr.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDBlock.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDDir.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDCheck.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDMount.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDFormat.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDOpen.c", extra_cflags=["-char signed"]),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDCreate.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDRead.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDWrite.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDDelete.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDStat.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDStatEx.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/card/CARDNet.c"),
        ],
    ),
    DolphinLib(
        "gx",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXInit.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXFifo.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXAttr.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXMisc.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXGeometry.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXFrameBuf.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXLight.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXTexture.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXBump.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXTev.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXPixel.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXDraw.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXDisplayList.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXTransform.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/gx/GXPerf.c"),
        ], patch=2
    ),
    DolphinLib(
        "perf",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/perf/perf.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/perf/perfdraw.c"),
        ],
    ),
    DolphinLib(
        "amcstubs",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/amcstubs/AmcExi2Stubs.c"),
        ],
    ),
    DolphinLib(
        "odenotstub",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/odenotstub/odenotstub.c"),
        ],
    ),
    DolphinLib(
        "OdemuExi2",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/OdemuExi2Lib/DebuggerDriver.c", extra_cflags=["-inline auto,deferred"]),
        ],
    ),
    DolphinLib(
        "exi",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/exi/EXIUart.c"),
        ],
    ),
    {
        "lib": "Dolphin EXIBios",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_dolphin_exibios,
        "progress_category": "sdk",
        "objects": [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/exi/EXIBios.c", extra_cflags=["-O3,p"]),
        ],
    },
    DolphinLib(
        "si",
        [
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/si/SIBios.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "dolphin/si/SISamplingRate.c"),
        ],
    ),
    {
        "lib": "TRK_MINNOW_DOLPHIN",
        "mw_version": config.linker_version,
        "cflags": cflags_trk,
        "progress_category": "sdk",
        "host": False,
        "objects": [
            # debugger
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/mainloop.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/nubevent.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/nubinit.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/msg.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/msgbuf.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/serpoll.c", extra_cflags=["-sdata 8"]),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Os/dolphin/usr_put.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/dispatch.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/msghndlr.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/support.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/mutex_TRK.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/notify.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Processor/ppc/Generic/flush_cache.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/mem_TRK.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Processor/ppc/Export/targsupp.s"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Processor/ppc/Generic/mpc_7xx_603e.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Processor/ppc/Generic/__exception.s"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Os/dolphin/dolphin_trk.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Portable/main_TRK.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Os/dolphin/dolphin_trk_glue.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Os/dolphin/targcont.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Os/dolphin/target_options.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Export/mslsupp.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/debugger/embedded/MetroTRK/Os/dolphin/UDP_Stubs.c"),

            # gamedev
            Object(MatchingFor("GXXE01"), "runtime_libs/gamedev/cust_connection/cc/exi2/GCN/EXI2_DDH_GCN/main_ddh.c", extra_cflags=["-sdata 8"]),
            Object(MatchingFor("GXXE01"), "runtime_libs/gamedev/cust_connection/utils/common/CircleBuffer.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/gamedev/cust_connection/cc/exi2/GCN/EXI2_GDEV_GCN/main_gdev.c", extra_cflags=["-sdata 8"]),
            Object(MatchingFor("GXXE01"), "runtime_libs/gamedev/cust_connection/utils/common/MWTrace.c"),
            Object(MatchingFor("GXXE01"), "runtime_libs/gamedev/cust_connection/utils/gc/MWCriticalSection_gc.c"),
        ],
    },
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": "GC/2.6",
        "cflags": [*cflags_msl, "-inline deferred,auto"],
        "progress_category": "sdk",
        "host": False,
        "objects": [
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/Runtime/Src/__mem.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/Runtime/Src/__va_arg.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/Runtime/Src/global_destructor_chain.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/Runtime/Src/CPlusLibPPC.cp"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/Runtime/Src/NMWException.cp", extra_cflags=["-Cpp_exceptions on"]),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/Runtime/Src/runtime.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/Runtime/Src/__init_cpp_exceptions.cpp"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/Runtime/Src/Gecko_ExceptionPPC.cp"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/Runtime/Src/GCN_mem_alloc.c", extra_cflags=["-str reuse,nopool,readonly"]),
        ],
    },
    {
        "lib": "MSL_C",
        "mw_version": "GC/2.6",
        "cflags": [*cflags_msl, "-inline deferred,auto"],
        "progress_category": "sdk",
        "host": False,
        "objects": [
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/abort_exit.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/alloc.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/errno.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/ansi_files.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Src/ansi_fp.c", extra_cflags=["-inline deferred,auto"]),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/arith.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/buffer_io.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/PPC_EABI/Src/critical_regions.gamecube.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/ctype.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/locale.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/direct_io.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/file_io.c", extra_cflags=["-inline deferred,auto"]),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/FILE_POS.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/mbstring.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/mem.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/mem_funcs.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/misc_io.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/printf.c", extra_cflags=["-inline deferred,auto"]),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/float.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/qsort.c", extra_cflags=["-char signed"]),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/scanf.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/string.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/strtold.c", extra_cflags=["-lang c++", "-char signed"]),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/strtoul.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/wchar_io.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/PPC_EABI/Src/uart_console_io_gcn.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_acos.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_asin.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_atan2.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_exp.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_fmod.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_log.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_pow.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_rem_pio2.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_cos.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_rem_pio2.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_sin.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_tan.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_atan.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_ceil.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_copysign.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_cos.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_floor.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_frexp.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_ldexp.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_modf.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_sin.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_tan.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_acos.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_asin.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_atan2.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_exp.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_fmod.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_log.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_pow.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_sqrt.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/PPC_EABI/Src/math_ppc.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_sqrt.c"),
            Object(MatchingFor("GXXE01"), "PowerPC_EABI_Support/MSL_C/MSL_Common/Src/extras.c"),
        ],
    },
    MusyX(
        # debug=True,
        # mw_version="GC/1.2.5n",
        major=2,
        minor=0,
        patch=3,
        objects=[
            Object(MatchingFor("GXXE01"), "musyx/runtime/seq.c", src_dir="src" if config.version == "GXXE01" else None),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/synth.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/seq_api.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/snd_synthapi.c"),
            Object(MatchingFor("GXXE01"), "musyx/runtime/stream.c", src_dir="src" if config.version == "GXXE01" else None),
            Object(MatchingFor("GXXE01"), "musyx/runtime/synthdata.c", src_dir="src" if config.version == "GXXE01" else None),
            Object(MatchingFor("GXXE01"), "musyx/runtime/synthmacros.c", src_dir="src" if config.version == "GXXE01" else None, extra_cflags=["-DMUSY_FILTER_LEGACY_OPCODE_ORDER=1"] if config.version == "GXXE01" else []),
            Object(MatchingFor("GXXE01"), "musyx/runtime/synthvoice.c", src_dir="src" if config.version == "GXXE01" else None),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/synth_ac.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/synth_dbtab.c"),
            Object(MatchingFor("GXXE01"), "musyx/runtime/synth_adsr.c", src_dir="src" if config.version == "GXXE01" else None),
            Object(MatchingFor("GXXE01"), "musyx/runtime/synth_vsamples.c"),
            Object(MatchingFor("GXXE01"), "musyx/runtime/s_data.c", src_dir="src" if config.version == "GXXE01" else None),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/hw_dspctrl.c"),
            Object(MatchingFor("GXXE01"), "musyx/runtime/hw_volconv.c", src_dir="src" if config.version == "GXXE01" else None),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/snd3d.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/snd_init.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/snd_math.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/snd_midictrl.c"),
            Object(MatchingFor("GXXE01"), "musyx/runtime/snd_service.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/hardware.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/dsp_import.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/hw_aramdma.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/hw_dolphin.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/hw_memory.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "musyx/runtime/StdReverb/reverb_fx.c"),
            Object(MatchingFor("GXXE01"), "musyx/runtime/StdReverb/reverb.c", src_dir="src" if config.version == "GXXE01" else None),
        ]
    ),
    {
        "lib": "gba",
        "mw_version": "GC/1.2.5n" if config.version == "GXXE01" else config.linker_version,
        "cflags": ([flag for flag in cflags_runtime if flag != "-gccinc"] + ["-i include/libc"]
                   if config.version == "GXXE01" else cflags_runtime),
        "progress_category": "sdk",
        "objects": [
            Object(MatchingFor("GXXE01"), "gba/GBA.c"),
            Object(MatchingFor("GXXE01"), "gba/GBARead.c"),
            Object(MatchingFor("GXXE01"), "gba/GBAWrite.c"),
            Object(MatchingFor("GXXE01"), "gba/GBAXfer.c"),
        ]
    },
    {
        "lib": "dbgMenu",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "game",
        "objects": [
            Object(MatchingFor("GXXE01"), "game/dbgMenuCamera.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuFight.cpp", extra_cflags=["-lang c", "-opt nopeephole", "-inline noauto", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuFlag.cpp", extra_cflags=["-lang c", "-opt nopeephole", "-inline noauto", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuPokemon.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuHero.cpp", extra_cflags=["-lang c", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuFloor.cpp", extra_cflags=["-lang c", "-opt nopeephole", "-inline noauto", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuGSgfx.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuGSvtr.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuMemcard.cpp", extra_cflags=["-lang c", "-opt nopeephole", "-inline noauto", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuMsg.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuPeople.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuSoundTest.cpp", extra_cflags=["-lang c", "-opt nopeephole", "-inline noauto", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuWazaViewer.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuWaza.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuFightTrainer.cpp", extra_cflags=["-lang c", "-opt nopeephole", "-inline noauto", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuFightWaza.cpp", extra_cflags=["-lang c", "-opt nopeephole", "-inline noauto", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuLog.cpp", extra_cflags=["-lang c", "-opt nopeephole", "-inline noauto", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuFieldCamera.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuItemCreate.cpp", extra_cflags=["-lang c", "-opt nopeephole", "-inline noauto", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuRelive.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuToolBattle.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuSub.cpp", extra_cflags=["-opt nopeephole", "-inline noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/dbgMenuMenu.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
        ]
    },
    {
        "lib": "menu",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "game",
        "objects": [
            Object(MatchingFor("GXXE01"), "game/menuData.c"),
            Object(MatchingFor("GXXE01"), "game/menuTool.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuColosseumBattleConnection.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuSeq.c"),
            Object(MatchingFor("GXXE01"), "game/menuSprite.c"),
            Object(MatchingFor("GXXE01"), "game/menuPokeCoupon.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuKeyDisc.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPocketBattleDisk.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/menuWorldMapMX.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuItemMX.cpp"),
            Object(MatchingFor("GXXE01"), "game/menuPokemon.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuFightStatus.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuFight.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPocketTool.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPocket.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuTop.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuNameEntry.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuPokemonStatus.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuItemTool.cpp"),
            Object(MatchingFor("GXXE01"), "game/menuSaveLoad.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPda.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuReliveHall.cpp", extra_cflags=["-inline noauto,deferred", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPdaSearcher.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPdaMailXD.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPdaMailList.XD.cpp", extra_cflags=["-inline noauto", "-lang c++", "-opt nopeephole", "-use_lmw_stmw on"]),
            Object(MatchingFor("GXXE01"), "game/menuColosseumBattle.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuCB_BattleResult.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuCB_BattleStart.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuCB_Bios.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuCB_Common.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuCB_Debug.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuCB_ItemList.cpp"),
            Object(MatchingFor("GXXE01"), "game/menuCB_PokemonEntry.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuCB_Rule.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuCB_Battle.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuToolBattle.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuGBAC.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPdaDPMonitor.cpp", extra_cflags=["-inline noauto", "-lang c", "-opt nopeephole", "-use_lmw_stmw on"]),
            Object(MatchingFor("GXXE01"), "game/menuPdaDPMonitorList.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPdaSub.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPdaMemoXD.cpp", extra_cflags=["-inline noauto,deferred", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPdaMemoListXD.cpp", extra_cflags=["-inline noauto", "-lang c", "-opt nopeephole", "-use_lmw_stmw on"]),
            Object(MatchingFor("GXXE01"), "game/menuPcBoxPokemon.cpp", extra_cflags=["-inline noauto,deferred", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuField.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuScript.cpp", extra_cflags=["-inline noauto,deferred", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuReliveMeter.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuShop.cpp", extra_cflags=["-inline noauto", "-lang c", "-opt nopeephole", "-use_lmw_stmw on"]),
            Object(MatchingFor("GXXE01"), "game/menuPocketCologne.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuItemPda.cpp"),
            Object(MatchingFor("GXXE01"), "game/menuSub.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/menuPdaMemoWaveXD.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuInterrupt.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPcBoxNew.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPcBoxDouguNew.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuCB_externDB.cpp", extra_cflags=["-lang c", "-opt nopeephole", "-inline deferred,noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuDataBios.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPanel.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuCB_Sub1.cpp", extra_cflags=["-lang c", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuLogoDemo.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/menuHologram.cpp", extra_cflags=["-inline noauto,deferred", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuBingo.cpp", extra_cflags=["-lang c++", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuItemBT.c"),
            Object(MatchingFor("GXXE01"), "game/menuReliveHallTutorial.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuPokemonChange.cpp", extra_cflags=["-inline deferred,noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuWorldMapMoveDemo.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuWorldMapModel.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuItem.c"),
            Object(MatchingFor("GXXE01"), "game/menuBattleDisk.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuItemXD.c"),
            Object(MatchingFor("GXXE01"), "game/menuOrreColosseum.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuTitle.cpp", extra_cflags=["-opt nopeephole", "-inline noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/menuUseItem.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/menuItemDebugRelease.c"),
            Object(MatchingFor("GXXE01"), "game/menuMewWaza.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuMoveDemo.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/menuTitleOption.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
        ],
    },
    {
        "lib": "game_unsorted",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "game",
        "objects": [
            Object(MatchingFor("GXXE01"), "game/character.cpp"),
            Object(MatchingFor("GXXE01"), "game/relglobal.c"),
            Object(MatchingFor("GXXE01"), "game/pause.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/time.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/main.cpp", extra_cflags=["-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/sysvars.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/flashmenuTest.cpp", extra_cflags=["-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/gbaPokemon.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/gbaCommand.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/agbCommunication.cpp", extra_cflags=["-inline noauto,deferred", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/floorRead.cpp", extra_cflags=["-inline off", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pokecolo.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pokeconv.cpp", extra_cflags=["-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/wazaconv.cpp", extra_cflags=["-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/floorLayerConfig.cpp", extra_cflags=["-opt nopeephole", "-str reuse,nopool,readonly"]),
        ]
    },
    {
        "lib": "xd_GSAPI",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "game",
        "objects": [
            # GSmemman
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmemman/GSmemman.cpp", extra_cflags=["-O0", "-opt peephole,schedule", "-inline deferred,noauto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmemman/memOverride.cpp", extra_cflags=["-O0", "-opt peephole,schedule", "-inline deferred,noauto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmemman/OSAlloc.cpp", extra_cflags=["-O0", "-opt peephole,schedule", "-inline deferred,noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmemman/sysdolmem.cpp", extra_cflags=["-O0", "-opt peephole,schedule", "-inline deferred,noauto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmemman/poolAlloc.cpp", extra_cflags=["-O0", "-opt peephole,schedule", "-inline deferred,noauto"]),

            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GScamera/GScamera.cpp", extra_cflags=["-inline auto,deferred", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSlight/GSlight.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmaterial/GSmaterial.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),

            # GSmath
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmath/GSmtx.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmath/GSmtx44.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmath/GSquat.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmath/init.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmath/GSbezier.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmath/GSlerp.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmath/GSutil.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmath/GSvec.cpp"),

            # GSmodel
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmodel/effects.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmodel/blend.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmodel/bound.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmodel/animation.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmodel/GSmodel.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmodel/GSmodelExt.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmodel/parse.cpp", extra_cflags=["-inline deferred,noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmodel/part.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmodel/save_state.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmodel/shadow.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmodel/bank.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),

            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSpart/GSpart.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSscratch/GSscratch.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GStexture/GStexture.cpp", extra_cflags=["-O4", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSthread/GSthread.cpp", extra_cflags=["-inline off", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSinput/GSinput.cpp", cflags=cflags_xd_input),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSres/GSres.cpp", extra_cflags=["-str reuse,nopool,readonly"]),

            # GSmsg
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmsg/GSmsg.cpp", extra_cflags=["-inline noauto,deferred", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmsg/sprite.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),

            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgapp/GSgapp.cpp"),

            # GScolsys
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GScolsys/GScolsys2.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GScolsys/GScolsys2Draw.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GScolsys/GScolsys2Walk.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GScolsys/GScolsys2Hit.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GScolsys/GScolsys2Util.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GScolsys/GScolsys2Human.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GScolsys/GScolsys2Thru.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GScolsys/GScolsys2Check.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GScolsys/GScolsys2Sun.cpp"),

            # GSparticle
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/GSparticle.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/peParticle.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/peNode.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/peBank.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/peEmitter.cpp", extra_cflags=["-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/peModel.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/peContainer.cpp", extra_cflags=["-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/peDistortion.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/peParticleStrip.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/peSpline.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/particleEngine.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSparticle/peShape.cpp"),

            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSeffect/GSeffect.cpp"),

            # GSsnd
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSsnd/GSsnd.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSsnd/sndStream.cpp"),

            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSdvd/GSdvd.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSfilter/GSfilter.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSspline/GSspline.cpp"),

            # GSfsys
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSfsys/fsysStream.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSfsys/fsysBlock.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSfsys/fsysCache.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSfsys/fsysRead.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSfsys/fsysAlloc.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSfsys/GSfsys2.cpp"),

            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSflag/GSflag.cpp", extra_cflags=["-inline noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSbound/GSbound.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSvtr/GSvtr.cpp", extra_cflags=["-str reuse,nopool,readonly"]),

            # GSmovie
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmovie/movieStream.cpp", cflags=cflags_xd_app_balanced, extra_cflags=["-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmovie/GSmovie.cpp", cflags=cflags_xd_app_balanced, extra_cflags=["-inline auto,deferred", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmovie/THPDraw.cpp", cflags=cflags_xd_app_balanced),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmovie/THPDec.cpp",
                   source="game/pxdvs/GSAPI/GSmovie/THPDec.c",
                   mw_version="GC/1.2.5n", cflags=cflags_thp),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSmovie/THPAudio.cpp",
                   source="game/pxdvs/GSAPI/GSmovie/THPAudio.c",
                   mw_version="GC/1.2.5n", cflags=cflags_thp),

            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSlensFlare/GSlensFlare.cpp"),

            # GSScript
            # Debug symbols keep header-defined virtual methods in their own text section.
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSScript/tiga.cpp",
                   extra_cflags=["-str reuse,nopool,readonly", "-sym on"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSScript/tvariant.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSScript/chank.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSScript/defobj.cpp", extra_cflags=["-str reuse,nopool,readonly"]),

            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSnetwork/GSnetwork.cpp"),

            # GSprim
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSprim/GSprim.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSprim/2d.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSprim/text.cpp"),

            # GSshape
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSshape/shapeAnim.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSshape/shapeObject.cpp", extra_cflags=[
                "-inline deferred,auto", "-str reuse,nopool,readonly",
                '-pragma "opt_unroll_instr_count 127"',  # SetVertexColorAlpha processes eight vertices per iteration.
            ]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSshape/shapeRender.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSshape/GSshape.cpp", extra_cflags=["-inline deferred,auto", "-str reuse,nopool,readonly"]),

            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSstream/GSstream.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSlogM/GSlog.cpp"),

            # GSgfxM
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/backfb.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/GSgfx.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/layer.cpp", extra_cflags=["-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/render.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/perfbar.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/token.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/project.cpp", extra_cflags=["-inline deferred,auto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/halt.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/video.cpp", extra_cflags=["-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/gpu.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/vf.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/dl.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/layerState.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/matrixStack.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/layerFunc.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/renderModule.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/c_func.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/layerConfig.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/light_gfxm.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/layerEffect.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/gamecube.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/screenshot.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/capture.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/GSAPI/GSgfxM/reset.cpp"),
        ]
    },
    {
        "lib": "xd_app",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "game",
        "objects": [
            # kaisuu
            Object(MatchingFor("GXXE01", "NXXJ01"), "game/pxdvs/app/kaisuu/kaisuuData.c"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "game/pxdvs/app/kaisuu/kaisuu.cpp"),
            Object(MatchingFor("GXXE01", "NXXJ01"), "game/pxdvs/app/kaisuu/kaisuuBios.cpp"),

            # menu
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/menu/winSprite.cpp", extra_cflags=["-inline noauto,deferred", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/menu/menu.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/menu/menuFace.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/menu/menuFaceBios.cpp", extra_cflags=["-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/menu/menuModel.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/menu/menuOffScreen.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-use_lmw_stmw on"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/menu/window.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-use_lmw_stmw on", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/menu/cursorBios.cpp", extra_cflags=["-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/menu/winMsg.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-use_lmw_stmw on"]),

            # zokusei
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/zokusei/zokusei.cpp", extra_cflags=["-opt level=0"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/zokusei/zokuseiBios.cpp", extra_cflags=["-O1,p", "-opt level=0"]),

            # floor
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floor.cpp", extra_cflags=["-inline off,deferred", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorEvent.cpp", extra_cflags=["-inline noauto", "-use_lmw_stmw on", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorCharacterBios.cpp", extra_cflags=["-inline off", "-use_lmw_stmw off", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorDataBios.cpp", extra_cflags=["-inline noauto", "-use_lmw_stmw off", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorFieldCamera.cpp", extra_cflags=["-inline off", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorFieldCameraEditor.cpp", extra_cflags=["-inline off", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorOffscreen.cpp", extra_cflags=["-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorManager.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorModule.cpp", extra_cflags=["-inline off", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorStack.cpp", extra_cflags=["-inline off", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorLoad.cpp", extra_cflags=["-inline noauto", "-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorScript.cpp", extra_cflags=["-inline off", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/floor/floorsound.cpp", extra_cflags=["-inline off", "-opt nopeephole", "-str reuse,nopool,readonly"]),

            # joutai
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/joutai/joutaiData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/joutai/joutai.cpp", extra_cflags=["-inline noauto", "-bool off"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/joutai/joutaiBios.cpp"),

            # waza
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/waza/waza.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/waza/wazaFuncData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/waza/wazaBios.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/waza/wazaDB.cpp"),

            # hero
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/hero/hero.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/hero/heroBios.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/hero/heroMove.cpp", extra_cflags=["-inline noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/hero/heroPokemonGet.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/hero/heroMemberFunctions.cpp"),

            # sex
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/sex/sexdata.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/sex/sex.cpp"),

            # msgctrl
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/msgctrl/msgctrlcode.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/msgctrl/msgctrl.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),

            Object(MatchingFor("GXXE01"), "game/pxdvs/app/dbgMenu/dbgMenu.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pcbox/pcbox.cpp", extra_cflags=["-inline deferred,auto"]),

            # gamedata
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/gamedata/gamedatasaveBios.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/gamedata/gamedataBios.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/gamedata/gamedata.cpp", extra_cflags=["-inline auto,deferred"]),

            Object(MatchingFor("GXXE01"), "game/pxdvs/app/status/status.cpp"),

            # kouka
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/kouka/koukaData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/kouka/koukaLinkData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/kouka/kouka.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/kouka/koukaBios.cpp"),

            # tenkou
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/tenkou/tenkouData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/tenkou/tenkouBios.cpp"),

            # tikei
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/tikei/tikeiData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/tikei/tikeiBios.cpp"),

            # effects
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/effects/filter.cpp", extra_cflags=["-inline noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/effects/envMap.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/effects/blur.cpp", extra_cflags=["-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/effects/glow.cpp"),

            # item
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/item/itemBallData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/item/itemSoubiData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/item/tasteData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/item/itemWazaMachineNo.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/item/itemParam.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/item/item.cpp", extra_cflags=["-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/item/itemBios.cpp", extra_cflags=["-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/item/itemDB.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/item/itemUse2Pokemon.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/item/itemFightItem.cpp"),

            Object(MatchingFor("GXXE01"), "game/pxdvs/app/sound/sound.cpp", extra_cflags=["-inline off"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/camera/camera.cpp", extra_cflags=["-str reuse,nopool,readonly"]),

            # battleGrid
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/battleGrid/battleGrid.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/battleGrid/wazaSequenceCamera.cpp", extra_cflags=["-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/battleGrid/wazaSequenceCameraData.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/battleGrid/battleCamera.cpp"),

            # fade
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fade/fade.cpp", extra_cflags=["-inline noauto,deferred", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fade/fade_effect.cpp", extra_cflags=["-opt nopeephole", "-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fade/fade_fluid.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),

            # script
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/script/appScript.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/script/objCamera.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/script/objFloor.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/script/objHero.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/script/objMenu.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/script/objPeople.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/script/script.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/script/scriptModel.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/script/contSave.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-opt nopeephole"]),

            # memcard
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/memcard/memcard.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/memcard/savedata.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/memcard/savedataBios.cpp"),

            # recovery
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/recovery/recovery.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/recovery/recoveryEvent.cpp", cflags=cflags_xd_app_fight),

            # mail
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/mail/mailMain.cpp", extra_cflags=["-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/mail/mail.cpp", extra_cflags=["-opt nopeephole", "-inline auto,deferred"]),

            # wazaSequence
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/wazaViewer.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/wazaWZXData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/trainerPKXData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/pokemonPKXData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/wazaGenericWZXData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/wazaExtWZXData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/pokemonWazaWZXData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/unknownPokemonPKXData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/rarePokemonPKXData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/wazaSequence.cpp", extra_cflags=["-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/wazaSequenceSys.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/modelSequence.cpp", extra_cflags=["-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/nullSequence.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/wazaResourceData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/wazaSequenceEntry.cpp", extra_cflags=["-inline auto,deferred", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/deoxyspokemonPKXData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/rareDeoxysPokemonPKXData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/pachiru.cpp", extra_cflags=["-inline noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/leaffx.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/billboard.cpp", extra_cflags=["-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/wazaeffects.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/wazaSequence/boneFill.cpp", extra_cflags=["-inline noauto"]),

            Object(MatchingFor("GXXE01"), "game/pxdvs/app/etctools/etctools.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/sodateya/sodateya.cpp", cflags=cflags_xd_app_balanced),

            # fight
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightMain.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightKind.cpp", cflags=cflags_xd_app_balanced),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTarget.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightType.cpp", cflags=cflags_xd_app_balanced),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightWaza.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightWazaBios.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightEncount.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightEncountBios.cpp", cflags=cflags_xd_app_balanced),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightFloor.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightFloorBios.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightFloorDB.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSideBios.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSide.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSideDB.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainer.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-inline noauto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerBios.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerDB.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerEnemy.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightItemBios.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightItem.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightPokemon.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightPokemonBios.cpp", cflags=[flag for flag in cflags_xd_app_balanced if not flag.startswith("-inline")] + ["-inline all"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightPokemonEnemy.cpp", cflags=cflags_xd_app_balanced),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightActionBios.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightAction.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightActionFlow.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-inline noauto,deferred", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightActionDisp.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightKouka.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightKoukaBios.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightJouken.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightJoukenBios.cpp", cflags=cflags_xd_app_balanced),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightAbicnt.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fight.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightEncountWipeData.c"),

            # fightData
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightJoukenData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightJoukenLinkData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTargetData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightActionKindData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightActionData_waza.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightKoukaData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightWazaCriticalData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightActionData_kaisi.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightAbicntData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightActionData_turn.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightActionData_item.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightActionData_syuuryou.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightWazaHitKakurituData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAi_ComboId.c"),

            # fightAi2
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAi2.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAiWazaHit.cpp", cflags=cflags_xd_app_fight),

            # fightSeq
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSeq/fightSeqItem.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSeq/fightSeqWaza.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSeq/fightSeqWSWaza.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSeq/fightSeqBasis.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSeq/fightSeqItemseq.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSeq/fightSeqMsg.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSeq/fightSeqSpAction.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSeq/fightSeqStatus.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSeq/fightSeqWazaseq.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSeq/fightSeq.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightSeq/fightWazaWzx.cpp", cflags=cflags_xd_app_fight),

            Object(MatchingFor("GXXE01"), "game/pxdvs/app/toolentry/toolentry.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-inline off"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/tableRes/tableResBios.cpp"),

            # pokemonRelive
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonRelive.cpp", extra_cflags=["-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonWazaSequenceDisplay.cpp"),

            Object(MatchingFor("GXXE01"), "game/pxdvs/app/memo/memo.cpp", cflags=cflags_xd_app_balanced),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/evolution/evolution.cpp", extra_cflags=["-inline off"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/charName/charNameBios.cpp", extra_cflags=["-opt nopeephole"]),

            # fightGSfloor
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightGSfloor.cpp", cflags=cflags_xd_app_fight),

            # fightMenu
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightMenu.cpp", cflags=cflags_xd_app_fight),

            # fightTimer
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTimer/fightTimer.cpp", extra_cflags=["-inline off"]),

            Object(MatchingFor("GXXE01"), "game/pxdvs/app/d2present/d2present.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/effectEditor/effectEditor.cpp"),

            # flashmenu
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/flashmenu/flashmenu.cpp", extra_cflags=["-opt nopeephole", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/flashmenu/flashcalc.cpp", extra_cflags=["-inline noauto", "-opt nopeephole"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/flashmenu/vecGraph.cpp", extra_cflags=["-opt nopeephole", "-inline noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/flashmenu/flashsystem.cpp", extra_cflags=["-inline auto,deferred", "-opt nopeephole"]),

            # deck
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/deck/deck.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/deck/deckGroupData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/deck/deckDataVirtualBios.cpp"),

            Object(MatchingFor("GXXE01"), "game/pxdvs/app/reliveHall/reliveHall.cpp", extra_cflags=["-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/ant/ant.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/mball/mballBios.cpp"),

            # ribbon
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/ribbon/ribbon.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/ribbon/exribbon.cpp", cflags=cflags_xd_app_fight),

            # light
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/light/lightEditor.cpp", extra_cflags=["-inline on,noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/light/light.cpp", extra_cflags=["-inline off", "-str reuse,nopool,readonly"]),

            Object(MatchingFor("GXXE01"), "game/pxdvs/app/esaba/esaba.cpp"),

            # undertaker
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/underTaker/undertaker.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/underTaker/undertakerBios.cpp"),

            # people
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/people/peopleInfoBios.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/people/peopleBios.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/people/people.cpp", extra_cflags=["-str reuse,nopool,readonly", "-inline noauto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/people/peopleViewer.cpp", extra_cflags=["-inline noauto", "-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/people/peoplePartAnimation.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/people/peopleSave.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/people/peopleTalk.cpp", extra_cflags=["-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/people/peopleWalkList.cpp", extra_cflags=["-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/people/peopleMemberFunc.cpp", extra_cflags=["-inline off"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/people/peopleColision.cpp"),

            # mewwaza
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/mewwaza/mewwazadata.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/mewwaza/mewwaza.cpp", cflags=cflags_xd_app_fight),

            # fightAiM
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAi.cpp", cflags=cflags_xd_app_fight, extra_cflags=["-inline noauto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAiCombo.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAiItem.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAiIrekae.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAiComboFunc.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAiWaza.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAiWazaDamage.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAiWazaDamageFightPokemon.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAiWazaValue.cpp", cflags=cflags_xd_app_fight),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAi_ExpectWazaDat.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/fight/fightTrainerAiComboContinueFunc.cpp", cflags=cflags_xd_app_fight),
        ]
    },
    {
        "lib": "xd_app_pokemon",
        "mw_version": config.linker_version,
        "cflags": cflags_xd_app_pokemon,
        "progress_category": "game",
        "objects": [
            # pokemon
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonGrowData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonTokuseiData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonFriendFilterData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonNakigoeData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonWaveDispData.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemon.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonBios.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonDB.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonEvolution.cpp", extra_cflags=["-inline noauto"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonStatusFightoutPokemon.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonStatusFightPokemon.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/pokemonStatusPokemon.cpp"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/darkPokemon.cpp", extra_cflags=["-inline on,noauto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/darkPokemonList.c"),
            Object(MatchingFor("GXXE01"), "game/pxdvs/app/pokemon/darkPokemonBios.cpp"),
        ]
    },
    {
        "lib": "maximum_GSAPI",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "game",
        "objects": [
            # hsdparticle_gs
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/particle/pslist.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/particle/particle.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/particle/psappsrt.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/particle/psdisp.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/particle/psdisptev.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/particle/psinterpret.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/particle/generator.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),

            # hsdbase_gs
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/wobj.cpp", extra_cflags=["-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/archive.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/bytecode.cpp", extra_cflags=['-lang c', '-str reuse,nopool,readonly']),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/class.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/cobj.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/debug.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/displayfunc.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/dobj.cpp", extra_cflags=["-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/fobj.cpp", extra_cflags=['-DMUST_MATCH', '-lang c', '-inline auto,deferred', '-str reuse,nopool,readonly']),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/fog.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/hash.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/id.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/initialize.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/jobj.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/list.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/lobj.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/memory.cpp", extra_cflags=["-str reuse,nopool,readonly"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/mobj.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/mtx_base.cpp", extra_cflags=['-str reuse,nopool,readonly']),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/objalloc.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/object.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/pobj.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/quatlib.cpp"),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/random.cpp"),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/robj.cpp", extra_cflags=["-str reuse,nopool,readonly", "-lang c", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/shadow_base.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/spline.cpp"),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/state.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/tev.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/texp.cpp", extra_cflags=["-str reuse,nopool,readonly", "-lang c", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/texpdag.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/texpopt.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/tobj.cpp", extra_cflags=["-lang c", "-str reuse,nopool,readonly", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/util.cpp", extra_cflags=["-str reuse,nopool,readonly", "-lang c", "-inline auto,deferred"]),
            Object(MatchingFor("GXXE01"), "game/maximum/GSAPI/baselib/aobj.cpp", extra_cflags=['-lang c', '-str reuse,nopool,readonly', '-inline auto,deferred', '-lang c++']),
        ]
    },
    {
        "lib": "maximum_app",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "game",
        "objects": [
            Object(MatchingFor("GXXE01"), "game/maximum/app/bingo/bingoBios.cpp", cflags=cflags_xd_app_balanced),
            Object(MatchingFor("GXXE01"), "game/maximum/app/gimmick/gimmickBox.cpp", cflags=cflags_xd_gimmick),
        ]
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
    ProgressCategory("sdk", "SDK Code"),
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
