#!/usr/bin/env python3
"""Plays the ROM for a minute with no window and fails if something breaks.

    python3 tools/smoke/smoke.py [--maps] [--shots DIR] [pokehns.gba]

A new game through the real intro, the menus, a wild battle won, a catch, a
Trainer battle, a save from the menu, the reset button, Continue: every step
has to end on the screen it should end on, and the save has to hold what the
player had. --maps also enters every HnS map that has a warp.

It says that the game stands up, not that a feature is right. Needs
arm-none-eabi-nm/gcc, gcc and libmgba-dev, and the .elf next to the ROM.
"""
import argparse
import json
import os
import sys
import time
from concurrent.futures import ThreadPoolExecutor

from rom import Rom, build_driver, constants

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
C = constants("SPECIES_TYPHLOSION", "SPECIES_RATTATA", "SPECIES_PIDGEY", "ITEM_MASTER_BALL", "ITEM_POTION",
              "FLAG_SYS_POKEMON_GET", "FLAG_SYS_POKEDEX_GET", "FLAG_SYS_B_DASH", "FLAG_BADGE01_GET",
              "B_OUTCOME_WON", "B_OUTCOME_CAUGHT")
MON_SIZE = 100


class Failure(Exception):
    pass


class Smoke(Rom):
    shots = None
    count = 0

    def picture(self, name):
        if self.shots:
            self.count += 1
            self.shot(os.path.join(self.shots, f"{self.count:02d}_{name}.ppm"))

    def wait_for(self, screen, frames, key=None):
        """Runs until gMain.callback2 is the screen, pressing a key if given."""
        for _ in range(frames // 20):
            if self.callback() == screen:
                return
            self.check_crash()
            if key:
                # A mashed in a battle also says yes to "switch Pokémon?".
                self.press("B" if self.callback() == "CB2_UpdatePartyMenu" else key, 4, 16)
            else:
                self.run(20)
        self.picture("stuck")
        raise Failure(f"expected {screen}, still on {self.callback()} after {frames} frames")

    def check_crash(self):
        """A failed assertf keeps gMain.callback2 and loops with the interrupts
        off (src/assertf.c): what tells is that the v-blank counter stands still."""
        counter = self.symbols["gMain"] + 0x24  # vblankCounter2
        before = self.u32(counter)
        for frames in (2, 30):
            self.run(frames)
            if self.u32(counter) != before:
                return
        self.picture("crash")
        raise Failure("the game stopped: crash screen or freeze")

    def wait_field(self, frames=1200, key=None):
        """Until the player can walk: overworld, fade over, controls free."""
        self.wait_for("CB2_Overworld", frames, key)
        for _ in range(frames // 20):
            if not self.call("ArePlayerFieldControlsLocked") and self.callback() == "CB2_Overworld":
                return
            self.check_crash()
            if key:
                self.press(key, 4, 16)
            else:
                self.run(20)
        self.picture("locked")
        raise Failure("the player never got the controls back")

    def warp(self, group, number, warp=0):
        self.call("SetWarpDestinationToMapWarp", group, number, warp)
        self.call("DoWarp")
        # The old map stays in CB2_Overworld until its music has faded out.
        for _ in range(300):
            if self.callback() != "CB2_Overworld":
                break
            self.run(4)
        else:
            raise Failure("the warp never left the old map")
        self.wait_for("CB2_Overworld", 1200)
        # SaveBlock1.location: HnS puts saveVersion before the position.
        location = self.read(self.u32("gSaveBlock1Ptr") + 8, 2)
        if tuple(location) != (group, number):
            raise Failure(f"arrived in map {tuple(location)}, expected {(group, number)}")
        self.run(60)


def new_game(rom):
    rom.run(300)
    for _ in range(300):
        if rom.callback() == "CB2_SettingsScreen":  # the challenges
            break
        rom.press("A", 4, 26)
    else:
        raise Failure(f"the intro never reached the options, still on {rom.callback()}")
    rom.run(60)
    rom.picture("options")
    for _ in range(8):  # one press per page, the last asks for a confirmation
        rom.press("R", 4, 30)
    rom.wait_for("CB2_Overworld", 8000, "A")
    rom.run(200)
    rom.picture("bedroom")


def map_ids():
    with open(os.path.join(ROOT, "data/maps/map_groups.json"), encoding="utf-8") as f:
        groups = json.load(f)
    ids = {}
    for g, group in enumerate(groups["group_order"]):
        for n, name in enumerate(groups[group]):
            ids[name] = (g, n)
    return ids


def prepare(rom):
    """A party, Balls and the flags of a player who is past the lab."""
    for flag in ("FLAG_SYS_POKEMON_GET", "FLAG_SYS_POKEDEX_GET", "FLAG_SYS_B_DASH", "FLAG_BADGE01_GET"):
        rom.call("FlagSet", C[flag])
    rom.call("ScriptGiveMon", C["SPECIES_TYPHLOSION"], 60, 0)
    rom.call("AddBagItem", C["ITEM_MASTER_BALL"], 5)
    rom.call("AddBagItem", C["ITEM_POTION"], 5)
    if rom.u8("gPlayerPartyCount") != 1:
        raise Failure("the gift Pokémon is not in the party")
    rom.warp(*map_ids()["VioletCity_hns"])
    rom.call("UnlockPlayerFieldControls")
    rom.wait_field()
    rom.picture("violet")


def menus(rom):
    for name, opener in (("party", "CB2_PartyMenuFromStartMenu"), ("bag", "CB2_BagMenuFromStartMenu"),
                         ("pokedex", "CB2_OpenPokedexPlusHGSS"), ("options", "CB2_InitOptionMenu")):
        rom.write(rom.symbols["gMain"] + 8, (rom.symbols["CB2_ReturnToField"] | 1).to_bytes(4, "little"))
        rom.call("CleanupOverworldWindowsAndTilemaps")
        rom.call("SetMainCallback2", rom.symbols[opener] | 1)
        rom.run(120)
        rom.check_crash()
        if rom.callback() == "CB2_Overworld":
            raise Failure(f"{name} did not open")
        rom.picture(name)
        rom.wait_for("CB2_Overworld", 1200, "B")
        rom.run(60)
        rom.wait_field(key="B")  # the start menu is open again: B closes it
    rom.call("QuestBook_OpenFromScript")
    rom.wait_for("CB2_QuestBook", 600)
    rom.run(60)
    rom.picture("quests")
    rom.wait_for("CB2_Overworld", 1200, "B")
    rom.wait_field()
    rom.write(0x0600E800, b"\x01\x02" * 0x400)  # any map with roofs, on BG 1
    rom.call("ShowPlayerTrainerCard", rom.symbols["CB2_ReturnToField"] | 1)
    rom.wait_for("CB2_TrainerCard", 600)
    rom.run(120)
    rom.picture("trainer_card")
    if any(rom.read(0x0600E800, 0x800)):
        raise Failure("the Trainer Card shows the field's BG 1 over itself")
    rom.wait_for("CB2_Overworld", 1200, "B")
    rom.wait_field()


def battle(rom, start, outcome, name, key="A"):
    start()
    rom.wait_for("BattleMainCB2", 2400, key)  # a Trainer speaks first
    rom.run(500)
    rom.picture(name)
    rom.wait_for("CB2_Overworld", 20000, key)
    if rom.u8("gBattleOutcome") != C[outcome]:
        raise Failure(f"{name}: outcome {rom.u8('gBattleOutcome')}, expected {outcome}")
    rom.wait_field(4000, "B")
    rom.picture(name + "_after")


def wild(rom, species):
    def start():
        rom.call("CreateScriptedWildMon", C[species], 3, 0)
        rom.call("BattleSetup_StartScriptedWildBattle")
    return start


def catch(rom):
    rom.call("CreateScriptedWildMon", C["SPECIES_PIDGEY"], 3, 0)
    rom.call("BattleSetup_StartScriptedWildBattle")
    rom.wait_for("BattleMainCB2", 1200)
    rom.run(500)
    for _ in range(6):
        rom.press("B", 4, 60)
    rom.picture("catch")
    # R throws the Ball shown in the corner. B then turns down the nickname.
    rom.press("R", 6, 60)
    rom.wait_for("CB2_Overworld", 12000, "B")
    if rom.u8("gBattleOutcome") != C["B_OUTCOME_CAUGHT"]:
        raise Failure(f"catch: outcome {rom.u8('gBattleOutcome')}")
    rom.wait_field(4000, "B")
    if rom.u8("gPlayerPartyCount") != 2:
        raise Failure("the caught Pokémon is not in the party")


def trainer(rom):
    # The script of the first Trainer on Route 31, as if the player had spoken.
    rom.call("ScriptContext_SetupScript", rom.symbols["Route31_EventScript_Bugcatcher_Wade"])


def save_and_continue(rom):
    party = rom.read("gPlayerParty", 2 * MON_SIZE)
    rom.press("START", 6, 60)
    rom.press("START", 6, 60)  # START inside the menu saves
    rom.picture("save")
    for _ in range(8):
        rom.press("A", 4, 60)
    rom.wait_field(2000, "B")
    rom.command("reset")
    rom.run(300)
    rom.wait_for("CB2_MainMenu", 2000, "START")
    rom.run(120)
    rom.picture("continue")
    rom.press("A", 4, 60)
    rom.wait_field(4000, "A")
    rom.run(60)
    rom.picture("continued")
    if rom.read("gPlayerParty", 2 * MON_SIZE) != party:
        raise Failure("the party after Continue is not the one saved")


def every_map(rom, more):
    """Enters every HnS map with a warp, shared out between some emulators."""
    names = []
    ids = map_ids()
    state = f"{rom.folder}/field.ss"
    rom.command(f"save {state}")
    for name in ids:
        with open(os.path.join(ROOT, "data/maps", name, "map.json"), encoding="utf-8") as f:
            if name.endswith("_hns") and json.load(f).get("warp_events"):
                names.append(name)

    def enter(worker, share):
        failed = []
        for name in share:
            worker.command(f"load {state}")
            try:
                worker.warp(*ids[name])
                worker.check_crash()
            except (Failure, RuntimeError) as error:
                failed.append(f"{name}: {error}")
        worker.close()
        return failed

    workers = [more() for _ in range(os.cpu_count() or 1)]
    with ThreadPoolExecutor(len(workers)) as pool:
        shares = [names[i::len(workers)] for i in range(len(workers))]
        failed = sum(pool.map(enter, workers, shares), [])
    if failed:
        raise Failure(f"{len(failed)} of {len(names)} maps:\n    " + "\n    ".join(failed))
    return f"{len(names)} maps"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("rom", nargs="?", default=os.path.join(ROOT, "pokehns.gba"))
    parser.add_argument("--maps", action="store_true", help="also enter every map")
    parser.add_argument("--shots", help="folder for a picture of every step")
    args = parser.parse_args()

    driver = os.path.join(ROOT, "build", "smoke-driver")
    os.makedirs(os.path.dirname(driver), exist_ok=True)
    build_driver(driver)
    elf = os.path.splitext(args.rom)[0] + ".elf"
    rom = Smoke(args.rom, elf, driver)
    if args.shots:
        os.makedirs(args.shots, exist_ok=True)
        rom.shots = os.path.abspath(args.shots)

    steps = [
        ("new game", lambda: new_game(rom)),
        ("party and first warp", lambda: prepare(rom)),
        ("menus", lambda: menus(rom)),
        ("wild battle", lambda: battle(rom, wild(rom, "SPECIES_RATTATA"), "B_OUTCOME_WON", "wild")),
        ("catch", lambda: catch(rom)),
        ("Trainer battle", lambda: battle(rom, lambda: trainer(rom), "B_OUTCOME_WON", "trainer")),
        ("save, reset, Continue", lambda: save_and_continue(rom)),
    ]
    if args.maps:
        steps.append(("every map", lambda: every_map(rom, lambda: Smoke(args.rom, elf, driver))))
    for name, step in steps:
        start = time.time()
        try:
            note = step()
        except (Failure, RuntimeError) as error:
            print(f"FAIL  {name}: {error}")
            return 1
        print(f"ok    {name}{f' ({note})' if note else ''}  {time.time() - start:.1f} s", flush=True)
    rom.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
