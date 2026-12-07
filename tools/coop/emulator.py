"""Small Python binding for the integration-test-only mGBA shim."""
import ctypes
import os
import subprocess
from pathlib import Path


def symbols(elf):
    output = subprocess.check_output([os.getenv("ARM_NM", "arm-none-eabi-nm"), "-n", str(elf)], text=True)
    result = {}
    for line in output.splitlines():
        fields = line.split()
        if len(fields) == 3:
            result[fields[2]] = int(fields[0], 16)
    return result


class Emulator:
    def __init__(self, rom, shim):
        self.lib = ctypes.CDLL(str(Path(shim).resolve()))
        self.lib.tc_open.argtypes = [ctypes.c_char_p]
        self.lib.tc_open.restype = ctypes.c_void_p
        for name, args, ret in [
            ("tc_close", [ctypes.c_void_p], None),
            ("tc_frame", [ctypes.c_void_p, ctypes.c_uint], None),
            ("tc_read", [ctypes.c_void_p, ctypes.c_uint], ctypes.c_uint),
            ("tc_write", [ctypes.c_void_p, ctypes.c_uint, ctypes.c_uint], None),
            ("tc_pixels", [ctypes.c_void_p], ctypes.c_void_p),
            ("tc_script", [ctypes.c_void_p, ctypes.c_char_p], ctypes.c_uint),
        ]:
            fn = getattr(self.lib, name)
            fn.argtypes, fn.restype = args, ret
        self.handle = self.lib.tc_open(str(Path(rom).resolve()).encode())
        if not self.handle:
            raise RuntimeError("mGBA could not load ROM")

    def close(self):
        if self.handle:
            self.lib.tc_close(self.handle)
            self.handle = None

    def frame(self, keys=0, count=1):
        for _ in range(count):
            self.lib.tc_frame(self.handle, keys)

    def read(self, address, size):
        return bytes(self.lib.tc_read(self.handle, address + i) for i in range(size))

    def write(self, address, data):
        for i, value in enumerate(data):
            self.lib.tc_write(self.handle, address + i, value)

    def uint(self, address, size=4):
        return int.from_bytes(self.read(address, size), "little")

    def put(self, address, value, size=4):
        self.write(address, value.to_bytes(size, "little"))

    def screenshot(self, path):
        from PIL import Image
        pixels = ctypes.string_at(self.lib.tc_pixels(self.handle), 240 * 160 * 4)
        Image.frombytes("RGBA", (240, 160), pixels).convert("RGB").save(path)

    def script(self, path):
        if not self.lib.tc_script(self.handle, str(Path(path).resolve()).encode()):
            raise RuntimeError("mGBA rejected Lua script")


def fresh_new_bark(emu, syms, gender=0, x=18, y=12):
    """Test fixture only: a fresh game, then native map load at New Bark.

    Direct writes here are test setup, never performed by the network client.
    No real user save is loaded or modified.
    """
    emu.frame(count=420)
    main = syms["gMain"]
    save2 = emu.uint(syms["gSaveBlock2Ptr"])
    assert emu.uint(syms["gSaveBlock1Ptr"]) >= 0x02000000, "Save pointers not initialized"
    emu.put(save2 + 8, gender, 1)
    emu.put(main, 0)
    emu.put(main + 0x438, 0, 1)
    emu.put(main + 4, syms["CB2_NewGame"] | 1)
    emu.frame(count=180)
    save1 = emu.uint(syms["gSaveBlock1Ptr"])
    # Compiler-verified vars offset for this source revision. Skip the forced
    # rival introduction in this disposable fixture, not in the playable ROM.
    emu.put(save1 + 6978 + 2 * (0x40DE - 0x4000), 3, 2)
    # Exact existing SaveBlock1 ABI: pos at 0, location at 4.
    emu.write(save1, x.to_bytes(2, "little") + y.to_bytes(2, "little"))
    emu.write(save1 + 4, bytes([0, 0, 255, 0]) + x.to_bytes(2, "little") + y.to_bytes(2, "little"))
    emu.put(main, 0)
    emu.put(main + 0x438, 0, 1)
    emu.put(main + 4, syms["CB2_LoadMap"] | 1)
    emu.frame(count=180)


if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser()
    parser.add_argument("rom")
    parser.add_argument("elf")
    parser.add_argument("shim")
    parser.add_argument("--image", default="new-bark.png")
    args = parser.parse_args()
    syms = symbols(args.elf)
    emu = Emulator(args.rom, args.shim)
    try:
        fresh_new_bark(emu, syms)
        print("Bridge:", emu.read(syms["gTrioCoopBridge"], 80).hex())
        print("Callback:", hex(emu.uint(syms["gMain"] + 4)), "expected", hex(syms["CB2_Overworld"] | 1))
        emu.screenshot(args.image)
    finally:
        emu.close()
