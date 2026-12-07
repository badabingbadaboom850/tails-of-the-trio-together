#!/usr/bin/env python3
"""Generate a client bound to one exact compiled ROM, without guessing addresses."""
import argparse
import hashlib
import json
import zlib
from pathlib import Path
from emulator import symbols

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("rom", type=Path)
parser.add_argument("elf", type=Path)
parser.add_argument("output", type=Path)
args = parser.parse_args()
syms = symbols(args.elf)
rom = args.rom.read_bytes()
address = syms["gTrioCoopBridge"]
if not 0x02000000 <= address <= 0x02040000 - 80:
    raise SystemExit("Bridge is outside GBA EWRAM")
profile = {"bridge": address, "sha256": hashlib.sha256(rom).hexdigest(),
           "crc32": f"{zlib.crc32(rom):08x}", "protocol": 1,
           "source_base": "8007203b24ffa73a1ba85c0c51a86e9ac1009d86",
           "features": ["shared-world"], "cooperative_battles": False}
args.output.mkdir(parents=True, exist_ok=True)
(args.output / "profile.json").write_text(json.dumps(profile, indent=2) + "\n")
literal = '{ bridge = %d, sha256 = "%s", crc32 = "%s" }' % (address, profile["sha256"], profile["crc32"])
template = Path(__file__).with_name("client.lua.in").read_text()
(args.output / "trio-coop.lua").write_text(template.replace("__PROFILE__", literal))
print(f"Client generated for {profile['sha256']}; bridge {address:#010x}")
