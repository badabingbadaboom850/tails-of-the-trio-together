# Tails of the Trio: co-op exploration prototype

This is a source-based experiment built on seasonal release commit
`8007203b24ffa73a1ba85c0c51a86e9ac1009d86`. The original gameplay branch is not
changed. It is **not yet a complete co-op campaign or an iPhone browser release**.

## What works in this prototype

- Two independently running GBA games can display each other in the same map.
- Each player retains their own party, inventory, quests and save.
- An 80-byte RAM-only interface exports movement; a bounded inbox accepts one
  partner's visual state. No save layout, species, map or quest IDs are changed.
- Partner sprites use registered rival art and consume no map object slots.
- Menus, cutscenes, map mismatches, disconnects and stale connections hide the
  partner. Normal solo play continues.
- The relay supports desktop mGBA over TCP and the same protocol over WebSocket.
  WebSocket support is a transport foundation, not an implemented web emulator.

## What does not work yet

- Fighting story trainers together, exchanging Pokémon or sharing quest rewards.
- Showing the partner's follower, hats, bicycle or surf animation. The first
  prototype uses a walking trainer marker with the correct gender.
- iPhone/ManicEmu/Delta or browser play: those frontends do not automatically run
  the desktop mGBA Lua client. A browser emulator adapter and hosted relay remain.
- Automatic installation in LinkCable's existing SoulGold room. LinkCable is a
  separate hosted service, not this repository's backend.

The approach follows the emulator-side networking idea used by
[GBA-PK Multiplayer](https://github.com/TheHunterManX/GBA-PK-multiplayer), but this
prototype does **not** copy its vanilla-game memory patches. Having our source
lets us expose an exact, versioned bridge instead. The transport here is new
code and does not claim wire compatibility with GBA-PK or LinkCable.

## Try it on two desktop mGBA instances

1. Build the ROM using the repository's existing build instructions: `make -j2`.
2. Generate the matching client:
   `python3 tools/coop/package.py Soulgold.gba Soulgold.elf coop-package`.
3. Install relay dependencies: `python3 -m pip install -r tools/coop/requirements.txt`.
4. Start the local relay: `python3 tools/coop/relay.py`.
5. Open the built ROM in desktop mGBA with a **separate copy** of a save or a new
   game. Let it finish booting. In Tools > Scripting, load
   `coop-package/trio-coop.lua`. The scripting log prints a secret invite code.
6. For the second player, copy that script and change the final `"-"` in the
   `local HOST, PORT, ROOM = "127.0.0.1", 4096, "-"` line to the invite code.
   Load their copy in their mGBA instance.
7. Meet on the same map. Each person saves their own game normally.

For two computers on a home network, start the relay with `--host 0.0.0.0`, set
both Lua clients' HOST to that computer's LAN address, and allow TCP port 4096
through the host firewall. The relay needs a computer running while you play.
The default bind is localhost. Public internet use needs hosting and encrypted
transport; this prototype is intended for localhost/LAN testing.

The generated client checks the ROM checksum and bridge version before writing.
Both players must use the exact same ROM build. Use normal speed while testing;
fast-forward may exceed the relay's 120-message-per-second limit. To disconnect,
run `TrioCoopClient.stop()` in mGBA's scripting console or close the emulator.
After reset or connection failure, reload the script to reconnect.

## Validation

`python3 -m unittest discover -s tools/coop -p test_relay.py -v` exercises TCP to
WebSocket forwarding, mismatched ROMs, room capacity, malformed state, duplicate
frames, disconnection and room cleanup.

For actual emulator integration, install mGBA development headers and compile.
The supplied test shim targets mGBA 0.10.x's C/scripting API (tested on 0.10.5).
The desktop Lua client is independent of this test shim.

```sh
cc -shared -fPIC -O2 tools/coop/emulator_shim.c -o emulator_shim.so -lmgba
python3 tools/coop/package.py Soulgold.gba Soulgold.elf coop-package
python3 tools/coop/test_emulators.py Soulgold.gba Soulgold.elf ./emulator_shim.so coop-evidence
python3 tools/coop/test_lua_emulators.py Soulgold.gba Soulgold.elf ./emulator_shim.so coop-package coop-evidence
```

These tests create disposable fresh games, skip the forced rival intro in their
test fixtures, and enter New Bark through the game's native map loader. These
fixture writes are not in the client and do not alter playable story scripts.
The test fixture's save offsets are compiler-verified for the stated source
revision; recheck them when updating the game base. Results and emulator
screenshots are produced in `coop-evidence`. No personal save is loaded.

Run native ABI/validation tests with `make -j2 check TESTS="Trio co-op"`.

## Next development milestone

Prove one explicitly opt-in cooperative trainer battle in an isolated arena.
That requires exchanging party data, two-player move selection, deterministic
battle execution, EXP/outcome reconciliation and disconnect recovery. The
current position protocol deliberately cannot write party or battle memory.
Custom story events should stay personal until their reward semantics are
designed; copying all quest flags would skip scenes and gifts for one player.
