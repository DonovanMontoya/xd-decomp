# Packed battle commands

The US battle scripts store 32-bit pointers at byte offsets. DTK 1.7.4 (and
1.9.1) only discovers pointers on word boundaries and rounds explicit
relocation sites down to whole words. Its split objects for these two streams
therefore lack most of their relocations, and objdiff would report 17,148
bytes of packed data as unmatched even though both compiled streams link to
the retail bytes.

## How the build compares them

The US build runs `tools/check_packed.py --emit build/GXXE01/packed` after
compiling. The script verifies the retail DOL hash and scans each stream byte
by byte for pointers into known data objects. The DOL and US symbol map supply
the reference bytes, symbol boundaries, relocation sites, destinations and
addends; nothing is taken from a compiled object. The script rejects gaps,
overlapping pointers, pointers crossing object boundaries and unexpected
counts.

The PowerPC assembler from the build's binutils then writes one object per
stream with `R_PPC_ADDR32` relocations at the exact byte offsets, as MWCC does
for packed initializers. `objdiff.json` uses these objects as the targets for
the two units, and `build/GXXE01/report.json` depends on them. Every other
unit keeps DTK's split object as its target. DTK itself and the linked DOL are
unchanged.

| Stream | Pointers | Unaligned | Bytes |
| --- | ---: | ---: | ---: |
| `fightSeqItem` | 28 | 3 | 325 |
| `fightSeqWaza` | 1,450 | 1,143 | 16,823 |

## Repeat the comparison by hand

From the repository root after the [normal US build](../README.md), run

```sh
python3 tools/check_packed.py
```

It writes fresh targets and a separate `report.json` into a new directory
under `build/`, and fails if either section falls short of its byte count. For
a custom binutils location, pass `--assembler PATH_TO_POWERPC_EABI_AS`. Keep
the generated files private.

## Cross-check with a patched DTK

If a separate local DTK 1.7.4 executable built with
[`tools/dtk-1.7.4-packed.patch`](../tools/dtk-1.7.4-packed.patch) is available,
pass its path to repeat the comparison with a complete retail split.

```sh
python3 tools/check_packed.py PATH_TO_PATCHED_DTK
```

The patch preserves unaligned absolute relocations and skips overlapping
words during discovery. For Metrowerks objects it emits `R_PPC_ADDR32` for
packed pointers. Use the generated configuration only with the patched tool.
