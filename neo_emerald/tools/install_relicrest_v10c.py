#!/usr/bin/env python3
"""Run the approved V10C installer from its original ZIP, preserving existing gameplay."""
import argparse
import json
import pathlib
import struct
import subprocess
import sys
import tempfile
import zipfile

DISTRICTS = ("Central", "Academic", "Excavation", "Residential", "Ancient", "PyramidEntry")


def read_json(path):
    return json.loads(path.read_text())


def prepare(pack, repo):
    maps = {}
    for district in DISTRICTS:
        directory = pack / district
        layout = read_json(directory / "layout.json")
        data = read_json(directory / "map.json")
        width, height = layout["width"], layout["height"]
        blocks = (directory / "map.bin").read_bytes()
        if len(blocks) != width * height * 2 or len((directory / "border.bin").read_bytes()) != 8:
            raise ValueError(f"{district}: invalid map or border length")
        if (width + 15) * (height + 14) > 10240:
            raise ValueError(f"{district}: exceeds engine map buffer")
        maps[data["id"]] = data
        if district == "Central":
            # Keep the existing one-time Skull Fossil encounter when replacing the old town.
            old = read_json(repo / "data/maps/Relicrest/map.json")
            script = "Relicrest_EventScript_FossilPhilosopher"
            if not any(o["script"] == script for o in data["object_events"]):
                npc = dict(next(o for o in old["object_events"] if o["script"] == script))
                npc.update(x=28, y=29, elevation=3)
                occupied = {(o["x"], o["y"]) for o in data["object_events"] + data["warp_events"]}
                if (28, 29) in occupied or struct.unpack_from("<H", blocks, (29 * width + 28) * 2)[0] >> 10 != 12:
                    raise ValueError("Fossil philosopher placement is not clear at elevation 3")
                data["object_events"].append(npc)
                (directory / "map.json").write_text(json.dumps(data, indent=2) + "\n")
    for mid, data in maps.items():
        for index, warp in enumerate(data["warp_events"]):
            if warp["dest_map"] not in maps:
                continue
            back = maps[warp["dest_map"]]["warp_events"][int(warp["dest_warp_id"])]
            if back["dest_map"] != mid or int(back["dest_warp_id"]) != index:
                raise ValueError(f"{mid} warp {index}: not reciprocal")
    return maps


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=pathlib.Path)
    parser.add_argument("repo", type=pathlib.Path)
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()
    repo = args.repo.resolve()
    with tempfile.TemporaryDirectory(prefix="neo-relicrest-") as tmp:
        pack = pathlib.Path(tmp)
        with zipfile.ZipFile(args.archive) as archive:
            if archive.testzip() is not None:
                raise ValueError("Archive CRC verification failed")
            for member in archive.infolist():
                name = pathlib.PurePosixPath(member.filename)
                if name.is_absolute() or ".." in name.parts or "\\" in member.filename:
                    raise ValueError(f"Unsafe archive member: {member.filename}")
            archive.extractall(pack)
        maps = prepare(pack, repo)
        print(f"Verified {len(maps)} map bundles, buffer bounds and internal reciprocal warps.", flush=True)
        installer = pack / "install_relicrest.py"
        cmd = [sys.executable, str(installer), str(repo)]
        if args.apply:
            cmd.append("--apply")
        subprocess.run(cmd, check=True)


if __name__ == "__main__":
    main()
