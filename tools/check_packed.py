"""Build and compare GXXE01 packed battle commands.

The build runs this with --emit to assemble the objdiff targets for the two
packed command streams from the retail DOL. Run it by hand from a built
checkout to repeat the comparison in a separate report, or pass a patched DTK
executable to compare against a full resplit instead. Manual runs write into a
new directory under build/.
"""

import argparse
import bisect
import hashlib
import json
import os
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
UNIT_DIR = "main/game/pxdvs/app/fight/fightSeq/"


def packed_streams():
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
        labels = {}
        cursor = start
        first = bisect.bisect_left(addresses, start)
        last = bisect.bisect_left(addresses, end)
        for addr in addresses[first:last]:
            name, size = symbols[addr]
            if addr != cursor or size == 0:
                raise ValueError(f"Invalid symbol boundary for {unit} at {addr:#x}")
            labels[addr] = name, size
            cursor += size
        if cursor != end:
            raise ValueError(f"Incomplete symbols for {unit}")

        pointers = {}
        previous = start - 4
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
            pointers[site] = name, addend
        packed = sum(site % 4 != 0 for site in pointers)
        if (len(pointers), packed) != (count, unaligned):
            raise ValueError(f"Unexpected pointer counts for {unit}: {len(pointers)}, {packed}")
        yield unit, dol[delta + start:delta + end], labels, pointers


def assemble_streams(out, assembler):
    # Build comparison targets only. The assembler emits ADDR32 even for
    # unaligned .4byte expressions, just like MWCC's packed initializers.
    for unit, data, labels, pointers in packed_streams():
        start = STREAMS[unit][0]
        lines = [".data"]
        for address, (name, size) in labels.items():
            lines.extend([
                f".global {name}", f".type {name},@object", f".size {name},{size}", f"{name}:",
            ])
            site = address
            while site < address + size:
                if site in pointers:
                    dest, addend = pointers[site]
                    lines.append(f".4byte {dest}+{addend}")
                    site += 4
                else:
                    lines.append(f".byte {data[site - start]}")
                    site += 1
            if site != address + size:
                raise ValueError(f"Pointer crosses the end of {name}")
        target = out / f"{unit}.o"
        partial = target.with_suffix(".o.tmp")
        subprocess.run(
            [assembler, "-mgekko", "-o", partial, "-"],
            input="\n".join(lines) + "\n", text=True, check=True,
        )
        partial.replace(target)


def split_config():
    original = (CONFIG / "config.yml").read_text()
    marker = "\nadd_relocations:\n"
    if original.count(marker) != 1:
        raise ValueError("Expected one add_relocations list in config.yml")
    extra = []
    for _, _, _, pointers in packed_streams():
        for site, (name, addend) in pointers.items():
            if site % 4:
                suffix = f", addend: {addend}" if addend else ""
                extra.append(f"- {{source: .data:0x{site:08X}, type: abs, target: {name}{suffix}}}")
    return original.replace(marker, marker + "\n".join(extra) + "\n")


def compare(out, resplit):
    project = json.loads(Path("objdiff.json").read_text())
    # The standard objdiff.json already points these units at the build's
    # assembled targets. A resplit uses the patched DTK's split objects.
    split_dir = UNIT_DIR.replace("main/", "obj/", 1)
    targets = {
        UNIT_DIR + name: out / "split" / split_dir / f"{name}.o" if resplit else out / f"{name}.o"
        for name in STREAMS
    }
    for unit in project["units"]:
        if "target_path" in unit:
            path = Path(unit["target_path"])
            if unit["name"] in targets:
                target = targets[unit["name"]]
            elif resplit:
                target = out / "split" / path.relative_to("build/GXXE01")
            else:
                target = path
            unit["target_path"] = str(target.resolve(strict=True))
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
        measures = units[UNIT_DIR + name]
        if int(measures.get("matched_data", 0)) != hi - lo or int(measures["total_data"]) != hi - lo:
            raise ValueError(f"{name} did not match. Check the comparison targets and source objects.")
        print(f"{name} matched all {hi - lo} bytes")
    totals = results["measures"]
    print(f"Matched data {totals['matched_data']} / {totals['total_data']}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dtk", type=Path, nargs="?", help="resplit with a patched DTK v1.7.4")
    parser.add_argument("--assembler", type=Path, help="path to powerpc-eabi-as")
    parser.add_argument("--emit", type=Path, help="only write the comparison targets into this directory")
    args = parser.parse_args()
    if args.dtk and (args.assembler or args.emit):
        parser.error("Choose either an assembler or a patched DTK")
    if args.dtk and (not args.dtk.is_file() or args.dtk.resolve() == Path("build/tools/dtk").resolve()):
        parser.error("Supply a separate patched DTK executable. See docs/packed_commands.md")
    suffix = ".exe" if os.name == "nt" else ""
    assembler = args.assembler or Path(f"build/binutils/powerpc-eabi-as{suffix}")
    if not args.dtk and not assembler.is_file():
        parser.error("Build the US version first or supply --assembler PATH")
    if args.emit:
        args.emit.mkdir(parents=True, exist_ok=True)
        assemble_streams(args.emit, assembler)
        return
    out = Path(tempfile.mkdtemp(prefix="packed-", dir="build"))
    print(f"Writing comparison to {out}", flush=True)
    if args.dtk:
        (out / "config.yml").write_text(split_config())
        subprocess.run(
            [args.dtk.resolve(), "dol", "split", "--no-update", "-j", "2",
             out / "config.yml", out / "split"],
            check=True,
        )
    else:
        assemble_streams(out, assembler)
    compare(out, resplit=args.dtk is not None)


if __name__ == "__main__":
    main()
