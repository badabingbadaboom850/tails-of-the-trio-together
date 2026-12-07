#!/usr/bin/env python3
"""Two-player position relay. TCP for mGBA; WebSocket for a future web client.

No game files or saves are uploaded. Rooms are short-lived secret invite codes.
The protocol is deliberately incapable of writing party, quest or inventory data.
"""
import argparse
import asyncio
import contextlib
import re
import secrets
import struct
from dataclasses import dataclass, field

STATE = struct.Struct("<IHhhbbHBBBBBBHH")
ROOM_RE = re.compile(r"[A-Za-z0-9_-]{12,64}\Z")
HASH_RE = re.compile(r"[0-9a-f]{64}\Z")


def validate_state(text):
    if not re.fullmatch(r"S [0-9a-f]{48}", text):
        raise ValueError("bad-state")
    raw = bytes.fromhex(text[2:])
    seq, layout, x, y, ox, oy, gfx, group, num, direction, elevation, gender, flags, species, reserved = STATE.unpack(raw)
    if not (seq and 0 <= x < 1024 and 0 <= y < 1024 and -16 <= ox <= 16
            and -16 <= oy <= 16 and 1 <= direction <= 4 and elevation <= 15
            and gender <= 1 and flags & ~7 == 0 and reserved == 0):
        raise ValueError("bad-state")
    return seq


@dataclass(eq=False)
class Peer:
    send: object
    sequence: int = 0
    count: int = 0
    window: float = 0


@dataclass
class Room:
    rom: str
    peers: list = field(default_factory=list)


class Relay:
    def __init__(self, max_rate=120):
        self.rooms = {}
        self.lock = asyncio.Lock()
        self.max_rate = max_rate

    async def session(self, receive, send):
        peer = Peer(send)
        code = None
        room = None
        try:
            hello = await asyncio.wait_for(receive(), 10)
            parts = hello.split(" ")
            if len(parts) != 3 or parts[0] != "TCOP1" or not HASH_RE.fullmatch(parts[1]):
                raise ValueError("bad-hello")
            async with self.lock:
                code = parts[2]
                if code == "-":
                    if len(self.rooms) >= 128:
                        raise ValueError("server-full")
                    code = secrets.token_urlsafe(12)
                    self.rooms[code] = Room(parts[1])
                elif not ROOM_RE.fullmatch(code) or code not in self.rooms:
                    raise ValueError("room-not-found")
                candidate = self.rooms[code]
                if candidate.rom != parts[1]:
                    raise ValueError("different-game-build")
                if len(candidate.peers) >= 2:
                    raise ValueError("room-full")
                room = candidate
                room.peers.append(peer)
                others = [p for p in room.peers if p is not peer]
            await send(f"WELCOME {code} {len(room.peers)}")
            for other in others:
                await other.send("PEER joined")
            if others:
                await send("PEER joined")
            while True:
                line = await asyncio.wait_for(receive(), 30)
                if not line:
                    break
                now = asyncio.get_running_loop().time()
                if now - peer.window >= 1:
                    peer.count, peer.window = 0, now
                peer.count += 1
                if peer.count > self.max_rate:
                    raise ValueError("rate-limit")
                seq = validate_state(line)
                if peer.sequence and not 0 < ((seq - peer.sequence) & 0xFFFFFFFF) < 0x80000000:
                    continue
                peer.sequence = seq
                for other in tuple(room.peers):
                    if other is not peer:
                        await other.send(line)
        except (ValueError, asyncio.TimeoutError) as exc:
            with contextlib.suppress(Exception):
                await send("ERROR " + (str(exc) or "timeout"))
        except (ConnectionError, EOFError):
            pass
        finally:
            if room is not None:
                async with self.lock:
                    if peer in room.peers:
                        room.peers.remove(peer)
                    remaining = tuple(room.peers)
                    if not remaining:
                        self.rooms.pop(code, None)
                for other in remaining:
                    with contextlib.suppress(Exception):
                        await other.send("PEER left")

    async def tcp(self, reader, writer):
        async def receive():
            raw = await reader.readline()
            if not raw:
                raise EOFError
            try:
                return raw.decode("ascii").rstrip("\r\n")
            except UnicodeDecodeError:
                raise ValueError("bad-ascii") from None

        async def send(line):
            writer.write((line + "\n").encode("ascii"))
            await asyncio.wait_for(writer.drain(), 2)

        try:
            await self.session(receive, send)
        except (ValueError, ConnectionError):
            pass
        finally:
            writer.close()
            with contextlib.suppress(ConnectionError):
                await writer.wait_closed()

    async def websocket(self, ws):
        from websockets.exceptions import ConnectionClosed

        async def receive():
            try:
                message = await ws.recv()
            except ConnectionClosed:
                raise EOFError from None
            if not isinstance(message, str) or len(message) > 256:
                raise ValueError("bad-message")
            return message

        async def send(line):
            try:
                await asyncio.wait_for(ws.send(line), 2)
            except ConnectionClosed:
                raise EOFError from None

        await self.session(receive, send)


async def serve(host="127.0.0.1", tcp_port=4096, ws_port=4097):
    from websockets.asyncio.server import serve as ws_serve
    relay = Relay()
    tcp = await asyncio.start_server(relay.tcp, host, tcp_port, limit=256)
    async with tcp, ws_serve(relay.websocket, host, ws_port, max_size=256, max_queue=4, compression=None):
        print(f"Co-op position relay: TCP {host}:{tcp_port}, WebSocket {host}:{ws_port}", flush=True)
        await asyncio.Future()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--tcp-port", type=int, default=4096)
    parser.add_argument("--ws-port", type=int, default=4097)
    args = parser.parse_args()
    try:
        asyncio.run(serve(args.host, args.tcp_port, args.ws_port))
    except KeyboardInterrupt:
        pass
