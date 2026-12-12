# Checking packed battle commands

The US battle scripts store 32-bit pointers at byte offsets. DTK 1.7.4 rounds
explicit relocation sites down to whole words during splitting. That can
overwrite adjacent command bytes. Its ELF writer also uses `R_PPC_UADDR32`
for unaligned pointers, while CodeWarrior uses `R_PPC_ADDR32` here.

This optional Linux check uses a separate copy of DTK with a local patch and
the project's stock objdiff. The patch preserves absolute relocation offsets,
skips aligned words overlapping explicit pointers during discovery, and uses
CodeWarrior's relocation type for Metrowerks objects.

## Run the check

Start in the repository root after the [normal US build](../README.md).
Install Rust with Cargo, curl and patch. Run the following in a Bash shell.

```bash
set -eu
ninja all_source build/GXXE01/report.json
work=$(mktemp -d build/packed-tool.XXXXXX)
curl -fsSL https://codeload.github.com/encounter/decomp-toolkit/tar.gz/refs/tags/v1.7.4 -o "$work/dtk.tar.gz"
echo "54d924fc492633e09b755cab5a76a7eb5245728fa0c4e811391989c226d01532  $work/dtk.tar.gz" | sha256sum -c -
tar -xzf "$work/dtk.tar.gz" -C "$work" --strip-components=1
patch -d "$work" -p1 < tools/dtk-1.7.4-packed.patch
CARGO_PROFILE_DEV_DEBUG=0 CARGO_INCREMENTAL=0 nice -n 19 cargo build --locked -j2 --manifest-path "$work/Cargo.toml"
RAYON_NUM_THREADS=2 nice -n 19 python3 tools/check_packed.py "$work/target/debug/dtk"
```

Reuse the final command with the same executable after rebuilding changed
source objects. Each run prints the directory containing the separate
`report.json` and split objects. Keep those files private. Only use the
generated configuration with the patched executable.

## Interpret the result

The checker verifies the retail DOL hash and scans each stream byte by byte
for pointers into known data objects. It calculates destinations and addends
from the DOL and symbol map independently of the compiled source. It rejects
overlapping sites and unexpected counts. DTK handles the aligned references
using the normal project configuration.

| Stream | Pointers | Unaligned | Expected matched bytes |
| --- | ---: | ---: | ---: |
| `fightSeqItem` | 28 | 3 | 325 |
| `fightSeqWaza` | 1,450 | 1,143 | 16,823 |

The command fails if either section falls short of its expected byte count.
The comparison leaves the standard report and badges unchanged. Continue to
use the normal build for the linked DOL hash check.
