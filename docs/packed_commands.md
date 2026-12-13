# Checking packed battle commands

The US battle scripts store 32-bit pointers at byte offsets. DTK 1.7.4 only
discovers pointers on word boundaries and rounds explicit relocation sites
down to whole words. The standard objdiff report consequently misses 17,148
bytes of packed data even when both compiled streams link to the retail bytes.

## Run the offline check

From the repository root after the [normal US build](../README.md), run

```sh
ninja all_source build/GXXE01/report.json
python3 tools/check_packed.py
```

The checker uses the PowerPC assembler and objdiff already installed by the
build. For a custom binutils location, pass `--assembler PATH_TO_POWERPC_EABI_AS`.

The checker verifies the retail DOL hash and scans each stream byte by byte
for pointers into known data objects. The DOL and US symbol map supply the
reference bytes, symbol boundaries, relocation sites, destinations and addends.
The checker rejects gaps, overlapping pointers, pointers crossing object
boundaries and unexpected counts.

The assembler creates two comparison objects with `R_PPC_ADDR32` relocations
at the exact byte offsets. Objdiff compares them with the normal compiled C
objects. Every other unit uses its standard comparison files.

| Stream | Pointers | Unaligned | Expected matched bytes |
| --- | ---: | ---: | ---: |
| `fightSeqItem` | 28 | 3 | 325 |
| `fightSeqWaza` | 1,450 | 1,143 | 16,823 |

The command fails if either section falls short of its expected byte count.
It prints the directory under `build/` containing the separate `report.json`
and comparison objects. Keep these files private. The check leaves the
standard report, linked DOL and badges unchanged.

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
