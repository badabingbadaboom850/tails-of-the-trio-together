#!/usr/bin/env python3
"""Exercise two actual GBA instances through TCP and WebSocket transports.

Usage: python tools/coop/test_emulators.py ROM ELF emulator_shim.so OUTPUT_DIR
Only disposable fresh games are used. No real save is loaded.
"""
import asyncio
import hashlib
import json
import sys
from pathlib import Path
from emulator import Emulator, fresh_new_bark, symbols
from relay import Relay, STATE
from websockets.asyncio.server import serve
from websockets.asyncio.client import connect


async def run(rom, elf, shim, output):
    output = Path(output)
    output.mkdir(parents=True, exist_ok=True)
    syms = symbols(elf)
    bridge = syms["gTrioCoopBridge"]
    a, b = Emulator(rom, shim), Emulator(rom, shim)
    checks = []
    def check(condition, name):
        assert condition, name
        checks.append(name)
        print("PASS", name, flush=True)

    def state(emu):
        return STATE.unpack(emu.read(bridge + 16, 24))

    def inbox(emu, raw):
        emu.write(bridge + 44, raw[4:])
        emu.write(bridge + 40, raw[:4])

    relay = Relay(max_rate=10000)  # scripted emulation intentionally runs faster than real time
    tcp = await asyncio.start_server(relay.tcp, "127.0.0.1", 0, limit=256)
    ws_server = await serve(relay.websocket, "127.0.0.1", 0, max_size=256)
    writer = None
    try:
        fresh_new_bark(a, syms, gender=0, x=18, y=12)
        fresh_new_bark(b, syms, gender=1, x=20, y=12)
        check(a.uint(bridge) == 0x504F4354 and b.uint(bridge) == 0x504F4354, "Both ROMs boot and publish versioned bridge")
        check(state(a)[7:9] == (0, 0) and state(b)[7:9] == (0, 0), "Both players reach New Bark Town")
        check(state(a)[12] == 1 and state(b)[12] == 1, "Both players are free to move outside cutscenes")
        # Snapshot actual persistent arrays, using compiler-verified ABI offsets.
        def persistent(emu):
            save = emu.uint(syms["gSaveBlock1Ptr"])
            return emu.read(save + 6296, 682 + 768 * 2), emu.read(save + 1152, 200 + 2500)
        before_a, before_b = persistent(a), persistent(b)
        port = tcp.sockets[0].getsockname()[1]
        ws_port = ws_server.sockets[0].getsockname()[1]
        reader, writer = await asyncio.open_connection("127.0.0.1", port)
        digest = hashlib.sha256(Path(rom).read_bytes()).hexdigest()
        writer.write(f"TCOP1 {digest} -\n".encode()); await writer.drain()
        room = (await reader.readline()).decode().split()[1]
        async with connect(f"ws://127.0.0.1:{ws_port}") as websocket:
            await websocket.send(f"TCOP1 {digest} {room}")
            await websocket.recv(); await websocket.recv(); await reader.readline()
            a.put(bridge + 12, 1); b.put(bridge + 12, 1)
            last_a, last_b = 0, 0
            async def exchange(keys_a=0, keys_b=0, frames=1):
                nonlocal last_a, last_b
                for _ in range(frames):
                    a.frame(keys_a); b.frame(keys_b)
                    seq_a, seq_b = a.uint(bridge + 16), b.uint(bridge + 16)
                    sent_a, sent_b = seq_a != last_a, seq_b != last_b
                    if sent_a:
                        writer.write(("S " + a.read(bridge + 16, 24).hex() + "\n").encode())
                        await writer.drain()
                    if sent_b:
                        await websocket.send("S " + b.read(bridge + 16, 24).hex())
                    if sent_a:
                        from_a = await asyncio.wait_for(websocket.recv(), 2)
                        assert from_a.startswith("S "), from_a
                        inbox(b, bytes.fromhex(from_a[2:]))
                    if sent_b:
                        from_b = (await asyncio.wait_for(reader.readline(), 2)).decode().strip()
                        assert from_b.startswith("S "), from_b
                        inbox(a, bytes.fromhex(from_b[2:]))
                    last_a, last_b = seq_a, seq_b
            await exchange(frames=5)
            check(a.uint(bridge + 74, 1) == 1 and b.uint(bridge + 74, 1) == 1, "Two actual emulators render each other via TCP/WebSocket relay")
            a.screenshot(output / "player-one.png")
            b.screenshot(output / "player-two.png")
            check(persistent(a) == before_a and persistent(b) == before_b, "Connecting and rendering preserve quest arrays and inventory")
            start = state(b)[2:4]
            await exchange(keys_b=16, frames=32)
            check(state(b)[2:4] != start, "Partner moves using native directional input")
            check(a.uint(bridge + 68) != 0, "Partner movement updates rendered sequence")
            await exchange(frames=20)
            # An old snapshot must not keep the visual alive indefinitely.
            a.frame(count=182)
            check(a.uint(bridge + 74, 1) == 0, "Missing heartbeat removes partner after timeout")
            await exchange(frames=4)
            check(a.uint(bridge + 74, 1) == 1, "Fresh heartbeat restores partner after timeout")
            # Exact invalid payload injection bypasses relay to test native guard.
            bad = bytearray(b.read(bridge + 16, 24))
            bad[18] = 9  # gender is an enum, never a graphics pointer
            seq = a.uint(bridge + 64) + 100
            bad[:4] = seq.to_bytes(4, "little")
            rejected = a.uint(bridge + 76)
            inbox(a, bad); a.frame()
            check(a.uint(bridge + 76) == rejected + 1 and a.uint(bridge + 74, 1) == 0, "Native ROM rejects malformed peer state without touching saves")
            await exchange(frames=4)
            check(a.uint(bridge + 74, 1) == 1, "Valid snapshots recover after malformed input")
            # Opening the real Start menu exercises native callback/task changes.
            await exchange(keys_b=8, frames=1)
            await exchange(frames=35)
            await exchange(keys_b=2, frames=2)
            await exchange(frames=35)
            check(b.uint(syms["gMain"] + 4) == (syms["CB2_Overworld"] | 1), "Partner returns from native Start menu")
            # Different map ID is hidden, then returns without allocating NPCs.
            other_map = bytearray(b.read(bridge + 16, 24)); other_map[15] ^= 1
            other_map[:4] = (a.uint(bridge + 64) + 100).to_bytes(4, "little")
            inbox(a, other_map); a.frame()
            check(a.uint(bridge + 74, 1) == 0, "Partner on a different map is hidden")
            await exchange(frames=4)
            check(a.uint(bridge + 74, 1) == 1, "Partner reappears on matching map")
            b.put(bridge + 12, 0); b.frame()
            check(b.uint(bridge + 74, 1) == 0, "Disconnect releases partner sprite")
        writer.close(); await writer.wait_closed()
        a.put(bridge + 12, 0); a.frame()
        check(a.uint(bridge + 74, 1) == 0, "Solo play remains available after disconnect")
        (output / "results.json").write_text(json.dumps({"rom_sha256": digest, "checks": checks, "count": len(checks), "battle_coop": False, "iphone_tested": False}, indent=2) + "\n")
    finally:
        a.close(); b.close()
        if writer:
            writer.close(); await writer.wait_closed()
        tcp.close(); await tcp.wait_closed()
        ws_server.close(); await ws_server.wait_closed()
    return checks


if __name__ == "__main__":
    asyncio.run(run(*sys.argv[1:]))
