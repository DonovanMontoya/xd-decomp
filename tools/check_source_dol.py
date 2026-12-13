"""Compare the GXXE01 source-only link with retail and localize differences."""

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path


def partial_functions(retail, report):
    # DOL headers give file offsets, virtual addresses and lengths for seven
    # text sections followed by eleven data sections. Only allow text ranges.
    header = struct.unpack_from(">54I", retail)
    for unit in report["units"]:
        for func in unit.get("functions", []):
            if func.get("fuzzy_match_percent") == 100:
                continue
            addr = int(func["metadata"]["virtual_address"])
            size = int(func["size"])
            if size <= 0 or size % 4 or addr % 4:
                raise ValueError(f"Invalid function at {addr:#x}")
            for i in range(7):
                start = header[18 + i]
                if start <= addr and addr + size <= start + header[36 + i]:
                    offset = header[i] + addr - start
                    yield offset, offset + size, addr, func["name"]
                    break
            else:
                raise ValueError(f"Function outside retail text at {addr:#x}")


def compare(retail, source, report):
    if len(source) != len(retail) or source[:0x100] != retail[:0x100]:
        raise ValueError("Source DOL size or section layout differs from retail")
    rows = []
    cursor = 0
    for start, end, addr, name in sorted(partial_functions(retail, report)):
        if start < cursor or end > len(retail):
            raise ValueError(f"Invalid or overlapping range for {name}")
        if source[cursor:start] != retail[cursor:start]:
            raise ValueError(f"Unexpected differences before {name} at {addr:#x}")
        changed = [i for i in range(start, end) if retail[i] != source[i]]
        if changed:
            rows.append((len(changed), len({i // 4 for i in changed}), addr, name))
        cursor = end
    if source[cursor:] != retail[cursor:]:
        raise ValueError("Unexpected differences outside partial functions")
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", type=Path, default=Path("build"))
    parser.add_argument(
        "--allow-partial", action="store_true",
        help="allow differences confined to functions marked incomplete by objdiff",
    )
    args = parser.parse_args()
    directory = args.build_dir / "GXXE01"
    retail = Path("orig/GXXE01/sys/main.dol").read_bytes()
    expected = Path("config/GXXE01/build.sha1").read_text().split()[0]
    if hashlib.sha1(retail).hexdigest() != expected:
        raise ValueError("Expected the retail GXXE01 DOL")
    source = (directory / "source.dol").read_bytes()
    report = json.loads((directory / "report.json").read_text())
    print(f"Source DOL SHA1 {hashlib.sha1(source).hexdigest()}")
    rows = compare(retail, source, report)
    if not rows:
        print("Source DOL matches retail byte for byte.")
        return 0
    print("Bytes  Words  Address     Function")
    for count, words, addr, name in sorted(rows):
        print(f"{count:5}  {words:5}  {addr:#010x}  {name}")
    print(f"{sum(r[0] for r in rows)} differing bytes in {sum(r[1] for r in rows)} "
          f"instructions across {len(rows)} functions. All other bytes match.")
    return 0 if args.allow_partial else 1


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, KeyError, ValueError) as error:
        sys.exit(f"Cannot compare source DOL: {error}")
