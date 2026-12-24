"""A ROM running in libmgba (driver.c), with the symbols of its .elf.

Used by smoke.py; also handy by hand to prepare a state and photograph it.
"""
import os
import re
import struct
import subprocess
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
KEYS = {k: 1 << i for i, k in enumerate(
    ["A", "B", "SELECT", "START", "RIGHT", "LEFT", "UP", "DOWN", "R", "L"])}


def build_driver(out):
    """Compile driver.c. The defines have to match the ones libmgba was built with."""
    subprocess.run(["gcc", "-O2", "-DENABLE_VFS", "-DENABLE_DIRECTORIES", "-DM_CORE_GBA",
                    os.path.join(HERE, "driver.c"), "-o", out, "-lmgba"], check=True)


def constants(*names):
    """The values of some of the game's constants (#define or enum), from the compiler."""
    root = os.path.join(HERE, "..", "..")
    headers = ["constants/" + h for h in ("battle.h", "flags.h", "items.h", "opponents.h", "quests.h", "species.h", "vars.h")]
    source = '#include "global.h"\n' + "".join(f'#include "{h}"\n' for h in headers + ["save.h"])
    source += "".join(f"const int smoke_{n} = {n};\n" for n in names)
    result = subprocess.run(["arm-none-eabi-gcc", "-S", "-x", "c", "-", "-o", "-", "-mthumb", "-mcpu=arm7tdmi", "-mabi=apcs-gnu",
                             "-std=gnu17", "-DMODERN=1", "-DPOKEMON_HNS", "-iquote", "include", "-w"],
                            cwd=root, input=source, capture_output=True, text=True)
    if result.returncode:
        raise RuntimeError(result.stderr)
    values = {n: 0 for n in names}
    for name, value in re.findall(r"^smoke_(\w+):\n\s+\.word\s+(-?\d+)", result.stdout, re.M):
        values[name] = int(value)
    return values


class Rom:
    def __init__(self, gba, elf, driver, save=None):
        self.symbols = {}
        nm = subprocess.run(["arm-none-eabi-nm", elf], capture_output=True, text=True, check=True).stdout
        for line in nm.splitlines():
            fields = line.split()
            if len(fields) == 3:
                self.symbols[fields[2]] = int(fields[0], 16)
        self.folder = tempfile.mkdtemp(prefix="smoke-")
        self.save_file = save or os.path.join(self.folder, "smoke.sav")
        self.process = subprocess.Popen([driver, os.path.abspath(gba), self.save_file],
                                        stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)

    def command(self, text):
        self.process.stdin.write(text + "\n")
        self.process.stdin.flush()
        line = self.process.stdout.readline()
        if not line:
            raise RuntimeError(f"the emulator died on: {text}")
        return line.strip()

    def address(self, name):
        return name if isinstance(name, int) else self.symbols[name]

    def run(self, frames):
        self.command(f"run {frames}")

    def press(self, keys, hold=6, wait=14):
        self.command(f"key {sum(KEYS[k] for k in keys.split('+'))} {hold}")
        self.run(wait)

    def read(self, where, length):
        return bytes.fromhex(self.command(f"r {self.address(where):x} {length}"))

    def u8(self, where):
        return self.read(where, 1)[0]

    def u16(self, where):
        return struct.unpack("<H", self.read(where, 2))[0]

    def u32(self, where):
        return struct.unpack("<I", self.read(where, 4))[0]

    def write(self, where, data):
        self.command(f"w {self.address(where):x} {data.hex()}")

    def call(self, function, *args):
        result = self.command("call " + " ".join(f"{self.address(a) & 0xFFFFFFFF:x}" for a in (function,) + args))
        if result == "stuck":
            raise RuntimeError(f"{function} never came back")
        return int(result, 16)

    def callback(self):
        """Name of the screen that is running (gMain.callback2)."""
        address = self.u32(self.symbols["gMain"] + 4) & ~1
        if not hasattr(self, "_by_address"):
            self._by_address = {}
            for name, value in self.symbols.items():
                if 0x08000000 <= value < 0x0A000000 and (value not in self._by_address or name.startswith("CB2_")):
                    self._by_address[value] = name
        return self._by_address.get(address, hex(address))

    def clock(self, days, hours, minutes=0):
        """The cartridge clock, counted from the morning the driver starts on
        (2026-06-15). The game's own time is this minus localTimeOffset."""
        self.command(f"clock {1781481600 + ((days * 24 + hours) * 60 + minutes) * 60}")

    def shot(self, path):
        self.command(f"shot {path}")

    def close(self):
        self.process.stdin.close()
        self.process.wait()
