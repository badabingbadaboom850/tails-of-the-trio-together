#!/usr/bin/env python3
"""Run the shipped Lua client inside two real mGBA scripting engines."""
import asyncio
import json
import sys
from pathlib import Path
from emulator import Emulator, fresh_new_bark, symbols
from relay import Relay


async def run(rom, elf, shim, package, output):
    syms = symbols(elf)
    output = Path(output)
    output.mkdir(parents=True, exist_ok=True)
    bridge = syms["gTrioCoopBridge"]
    template = (Path(package) / "trio-coop.lua").read_text()
    relay = Relay(max_rate=10000)
    server = await asyncio.start_server(relay.tcp, "127.0.0.1", 0, limit=256)
    port = server.sockets[0].getsockname()[1]
    a, b = Emulator(rom, shim), Emulator(rom, shim)
    checks = []
    async def frames(count=1, keys_b=0):
        for _ in range(count):
            a.frame(); b.frame(keys_b)
            await asyncio.sleep(0.001)
    def check(condition, name):
        assert condition, name
        checks.append(name)
        print("PASS", name, flush=True)
    try:
        fresh_new_bark(a, syms, 0, 18, 12)
        fresh_new_bark(b, syms, 1, 20, 12)
        host = output / "host.lua"
        host.write_text(template.replace('4096, "-"', f'{port}, "-"'))
        a.script(host)
        await frames(20)
        check(len(relay.rooms) == 1, "Real mGBA Lua client creates an invite room")
        room = next(iter(relay.rooms))
        guest = output / "guest.lua"
        guest.write_text(template.replace('4096, "-"', f'{port}, "{room}"'))
        b.script(guest)
        await frames(40)
        if not (a.uint(bridge + 74, 1) == 1 and b.uint(bridge + 74, 1) == 1):
            print("DIAGNOSTIC", a.read(bridge + 12, 68).hex(), b.read(bridge + 12, 68).hex(),
                  [(p.sequence, p.count) for r in relay.rooms.values() for p in r.peers], flush=True)
        check(a.uint(bridge + 74, 1) == 1 and b.uint(bridge + 74, 1) == 1, "Shipped Lua clients render both players through actual sockets")
        a.screenshot(output / "lua-player-one.png")
        b.screenshot(output / "lua-player-two.png")
        start = b.read(bridge + 22, 4)
        await frames(32, keys_b=16)
        check(start != b.read(bridge + 22, 4), "Real Lua transport follows partner movement")
        await frames(10)
        check(a.uint(bridge + 68) > 0, "Real Lua inbox commits are consumed by game code")
        # Wrong-build script must make absolutely no memory writes.
        wrong = output / "wrong-build.lua"
        profile = json.loads((Path(package) / "profile.json").read_text())
        wrong.write_text(template.replace(profile["crc32"], "00000000"))
        # Stop old client intentionally, then snapshot its bridge before mismatch.
        stop = output / "stop.lua"
        stop.write_text("TrioCoopClient.stop()\n")
        b.script(stop)
        await frames(2)
        before = b.read(bridge + 12, 4) + b.read(bridge + 40, 24)
        b.script(wrong)
        after = b.read(bridge + 12, 4) + b.read(bridge + 40, 24)
        check(before == after, "Wrong-ROM Lua client makes no transport memory writes")
        await frames(8)
        check(a.uint(bridge + 74, 1) == 0, "Actual socket disconnect removes partner promptly")
        (output / "lua-results.json").write_text(json.dumps({"checks": checks, "count": len(checks)}, indent=2) + "\n")
    finally:
        a.close(); b.close()
        server.close(); await server.wait_closed()


if __name__ == "__main__":
    asyncio.run(run(*sys.argv[1:]))
