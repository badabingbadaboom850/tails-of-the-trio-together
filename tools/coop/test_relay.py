import asyncio
import unittest
from relay import Relay, STATE
from websockets.asyncio.server import serve
from websockets.asyncio.client import connect

ROM = "a" * 64


def state(sequence=1, **changes):
    fields = dict(sequence=sequence, layout=462, x=18, y=12, ox=0, oy=0,
                  gfx=0, group=0, num=0, direction=1, elevation=3,
                  gender=0, flags=1, species=1578, reserved=0)
    fields.update(changes)
    return "S " + STATE.pack(*fields.values()).hex()


class RelayTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.relay = Relay()
        self.tcp = await asyncio.start_server(self.relay.tcp, "127.0.0.1", 0, limit=256)
        self.ws = await serve(self.relay.websocket, "127.0.0.1", 0, max_size=256)
        self.port = self.tcp.sockets[0].getsockname()[1]
        self.ws_port = self.ws.sockets[0].getsockname()[1]
        self.connections = []

    async def asyncTearDown(self):
        for writer in self.connections:
            writer.close()
            await writer.wait_closed()
        self.tcp.close()
        await self.tcp.wait_closed()
        self.ws.close()
        await self.ws.wait_closed()

    async def tcp_peer(self, room="-", rom=ROM):
        reader, writer = await asyncio.open_connection("127.0.0.1", self.port)
        self.connections.append(writer)
        writer.write(f"TCOP1 {rom} {room}\n".encode())
        await writer.drain()
        reply = (await reader.readline()).decode().strip()
        return reader, writer, reply

    async def test_tcp_websocket_roundtrip_and_disconnect(self):
        r, w, welcome = await self.tcp_peer()
        room = welcome.split()[1]
        async with connect(f"ws://127.0.0.1:{self.ws_port}") as ws:
            await ws.send(f"TCOP1 {ROM} {room}")
            self.assertTrue((await ws.recv()).startswith("WELCOME "))
            self.assertEqual(await ws.recv(), "PEER joined")
            self.assertEqual(await r.readline(), b"PEER joined\n")
            w.write((state() + "\n").encode()); await w.drain()
            self.assertEqual(await ws.recv(), state())
            await ws.send(state(2, gender=1))
            self.assertEqual((await r.readline()).decode().strip(), state(2, gender=1))
        self.assertEqual(await r.readline(), b"PEER left\n")

    async def test_mismatch_and_third_player_rejected_without_harming_host(self):
        r1, w1, welcome = await self.tcp_peer()
        room = welcome.split()[1]
        _, _, error = await self.tcp_peer(room, "b" * 64)
        self.assertEqual(error, "ERROR different-game-build")
        r2, w2, welcome2 = await self.tcp_peer(room)
        self.assertTrue(welcome2.startswith("WELCOME "))
        await r1.readline(); await r2.readline()
        _, _, full = await self.tcp_peer(room)
        self.assertEqual(full, "ERROR room-full")
        self.assertEqual(len(self.relay.rooms[room].peers), 2)

    async def test_malformed_state_removed_and_room_can_be_rejoined(self):
        r1, w1, welcome = await self.tcp_peer()
        room = welcome.split()[1]
        r2, w2, _ = await self.tcp_peer(room)
        await r1.readline(); await r2.readline()
        w2.write((state(gender=2) + "\n").encode()); await w2.drain()
        self.assertEqual(await r2.readline(), b"ERROR bad-state\n")
        self.assertEqual(await r1.readline(), b"PEER left\n")
        _, _, welcome3 = await self.tcp_peer(room)
        self.assertTrue(welcome3.startswith("WELCOME "))

    async def test_duplicate_and_out_of_order_frames_are_not_forwarded(self):
        r1, w1, welcome = await self.tcp_peer()
        room = welcome.split()[1]
        r2, w2, _ = await self.tcp_peer(room)
        await r1.readline(); await r2.readline()
        for seq in [10, 10, 9, 11]:
            w1.write((state(seq) + "\n").encode())
        await w1.drain()
        self.assertEqual((await r2.readline()).decode().strip(), state(10))
        self.assertEqual((await r2.readline()).decode().strip(), state(11))
        with self.assertRaises(asyncio.TimeoutError):
            await asyncio.wait_for(r2.readline(), 0.05)

    async def test_secret_rooms_removed_when_empty(self):
        _, w, welcome = await self.tcp_peer()
        room = welcome.split()[1]
        self.assertGreaterEqual(len(room), 16)
        w.close(); await w.wait_closed()
        for _ in range(20):
            if room not in self.relay.rooms:
                break
            await asyncio.sleep(0.001)
        self.assertNotIn(room, self.relay.rooms)


if __name__ == "__main__":
    unittest.main()
