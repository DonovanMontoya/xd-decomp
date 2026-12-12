"""Compare GXXE01 packed battle commands with a packed-pointer-aware DTK.

Run from a built checkout with python3 tools/check_packed.py PATH_TO_PATCHED_DTK.
All generated files go into a new directory under build/.
"""

import argparse
import bisect
import hashlib
import json
import re
import struct
import subprocess
import tempfile
from pathlib import Path

CONFIG = Path("config/GXXE01")
# Retail region bounds from splits.txt and audited counts of pointer operands.
STREAMS = {
    "fightSeqItem": (0x80413F40, 0x80414085, 28, 3),
    "fightSeqWaza": (0x80414090, 0x80418247, 1450, 1143),
}


def packed_relocations():
    dol = Path("orig/GXXE01/sys/main.dol").read_bytes()
    if hashlib.sha1(dol).hexdigest() != "ff9e752ead9914af0b363ae6c831a34ccce189d2":
        raise ValueError("Expected the retail GXXE01 DOL")
    header = struct.unpack_from(">54I", dol)
    sections = list(zip(header[:18], header[18:36], header[36:]))
    symbols = {}
    pattern = r"^(\S+) = \.\w+:0x([0-9a-fA-F]+); // type:object size:0x([0-9a-fA-F]+)"
    for name, address, size in re.findall(pattern, (CONFIG / "symbols.txt").read_text(), re.M):
        symbols[int(address, 16)] = (name, int(size, 16))
    addresses = sorted(symbols)

    # Scan the original directly. No information from a compiled object is used
    # to select relocation sites, targets or addends.
    for unit, (start, end, count, unaligned) in STREAMS.items():
        delta = next(
            offset - addr for offset, addr, size in sections
            if addr <= start < end <= addr + size
        )
        previous = start - 4
        total = packed = 0
        for site in range(start, end - 3):
            dest = struct.unpack_from(">I", dol, delta + site)[0]
            index = bisect.bisect_right(addresses, dest) - 1
            if index < 0:
                continue
            addr = addresses[index]
            name, size = symbols[addr]
            addend = dest - addr
            if addend >= size:
                continue
            if site < previous + 4:
                raise ValueError(f"Overlapping pointers in {unit} at {site:#x}")
            previous = site
            total += 1
            if site % 4:
                packed += 1
                suffix = f", addend: {addend}" if addend else ""
                yield f"- {{source: .data:0x{site:08X}, type: abs, target: {name}{suffix}}}"
        if (total, packed) != (count, unaligned):
            raise ValueError(f"Unexpected pointer counts for {unit}: {total}, {packed}")


def split_config():
    original = (CONFIG / "config.yml").read_text()
    marker = "\nadd_relocations:\n"
    if original.count(marker) != 1:
        raise ValueError("Expected one add_relocations list in config.yml")
    extra = "\n".join(packed_relocations())
    return original.replace(marker, marker + extra + "\n")


def compare(out):
    project = json.loads(Path("objdiff.json").read_text())
    for unit in project["units"]:
        if "target_path" in unit:
            path = Path(unit["target_path"]).relative_to("build/GXXE01")
            unit["target_path"] = str((out / "split" / path).resolve(strict=True))
        if "base_path" in unit:
            unit["base_path"] = str(Path(unit["base_path"]).resolve(strict=True))
    (out / "objdiff.json").write_text(json.dumps(project))
    report = out / "report.json"
    subprocess.run(
        ["build/tools/objdiff-cli", "report", "generate", "-p", out, "-o", report],
        check=True,
    )
    results = json.loads(report.read_text())
    units = {u["name"]: u["measures"] for u in results["units"]}
    for name, (lo, hi, _, _) in STREAMS.items():
        measures = units[f"main/game/pxdvs/app/fight/fightSeq/{name}"]
        if int(measures.get("matched_data", 0)) != hi - lo or int(measures["total_data"]) != hi - lo:
            raise ValueError(f"{name} did not match. Check the toolkit patch and source objects.")
        print(f"{name} matched all {hi - lo} bytes")
    totals = results["measures"]
    print(f"Matched data {totals['matched_data']} / {totals['total_data']}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dtk", type=Path, help="DTK v1.7.4 with the packed pointer patch")
    args = parser.parse_args()
    if not args.dtk.is_file() or args.dtk.resolve() == Path("build/tools/dtk").resolve():
        parser.error("Supply a separate patched DTK executable. See docs/packed_commands.md")
    config = split_config()
    out = Path(tempfile.mkdtemp(prefix="packed-", dir="build"))
    print(f"Writing comparison to {out}", flush=True)
    (out / "config.yml").write_text(config)
    subprocess.run(
        [args.dtk.resolve(), "dol", "split", "--no-update", "-j", "2",
         out / "config.yml", out / "split"],
        check=True,
    )
    compare(out)


if __name__ == "__main__":
    main()
