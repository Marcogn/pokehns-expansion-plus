# Heart and Soul Plus · FAQ

Questions players ask about **alpha Pokémon**, the **side quests**,
**catching and fighting on the map**, **riding Pokémon**, the **formulas**, the **item wheel**,
**dynamic weather** and the **battle options** of this fork. Every answer is
hidden: open only the ones you want spoiled.

Back to the [README](../../README.md) · [Options](OPTIONS.md) · [Changelog](../../CHANGELOG.md) · [All documents](../INDEX.md)

**Contents**

1. [Catching on the map](#catching-on-the-map)
2. [Alpha Pokémon](#alpha-pokémon)
3. [Side quests](#side-quests)
4. [Riding Pokémon](#riding-pokémon)
5. [Formulas](#formulas)
6. [Interface colors](#interface-colors)
7. [Item wheel](#item-wheel)
8. [Dynamic weather](#dynamic-weather)
9. [Battles](#battles)

A few words used below:

- **Day** is 6:00 to 19:00 on the game's clock, **night** 19:00 to 6:00.
- **Johto badges** are the eight of the first half; the Kanto ones come after
  the Johto Pokémon League.
- **OVERWORLD CATCH**, **ARCEUS FORMULAS**, **LEVEL SCALING** and **EASY
  CATCH** are options: see [Options](../../README.md#options).

---

## Catching on the map

<details><summary><b>How do I throw a Ball without starting a battle?</b></summary>

Face the wild Pokémon and press **R**: the Ball in your hand flies up to 5
tiles straight ahead and hits the first thing on that line. Trees, walls,
ledges and people stop it; your following Pokémon steps aside. If the
Pokémon stays in the Ball it is yours, no battle needed.

- **Hold L** to see the selected Ball at the bottom left, with how many you
  have; **L + Left/Right** picks another, if there are dots beside it.
- It works on land, from the shore onto the water and while surfing, also
  from the Mach and Acro Bikes.
- It needs **OVERWORLD CATCH** on (it is on in a new game).
- **L + R** starts the DexNav search for the species you registered (R alone
  still throws). With OVERWORLD CATCH off, R alone starts the search. With
  BUTTON MODE `L=A`, L is also an A press, so the shortcut does not exist: use
  the DexNav from the Start menu.
</details>

<details><summary><b>Is a Ball lost when the Pokémon breaks out or I miss?</b></summary>

No. A Ball leaves the bag **only when it catches**. A miss, or a Pokémon
that breaks out, gives the Ball back.
</details>

<details><summary><b>What happens when a throw fails?</b></summary>

The Pokémon notices you: from then on it behaves as its temperament says
(it may run off, come at you or start a battle by touching you). Pokémon
that just wander never notice you, so they keep the "unseen" bonus below
even after a miss.
</details>

<details><summary><b>Why should I sneak up on them?</b></summary>

A Pokémon that **has not noticed you** is **twice as easy** to catch, and the
**Quick Ball** works only on those (a Pokémon on the map has no "first
turn"). Two quests also count unseen catches and battles: *Throw Master* and
*Ninja School*.

How they notice you:

| You are… | They hear you from |
| --- | --- |
| running or cycling | 5 tiles, in every direction, through walls |
| walking | 2 tiles |
| creeping (hold **B** with `AUTORUN` on) | never |

They also **see** you, but only in a cone in front of them, and never
through trees, walls or people. In tall grass they see you only from the
tile right in front.
</details>

<details><summary><b>Do all Balls work on the map?</b></summary>

Yes, with their usual effects, counted on a Pokémon at **full HP and with no
status** (there is no battle to weaken it). The exceptions: the **Quick
Ball** works only on a Pokémon that has not noticed you, the **Timer Ball**
never gets its bonus (no turns pass), the **Dive Ball** gets its bonus on a
Pokémon on the water. The **Master Ball** and `EASY CATCH` always catch.
</details>

<details><summary><b>What does the Catching Charm do?</b></summary>

It makes **critical captures** ten times likelier: 1 throw in 10 instead
of 1 in 100. In a critical capture the Ball shakes once in the air and that
single shake decides the catch (four in a normal one), so it helps most with
the hard catches. The chance is the same for every Pokémon and Ball, in
battle and on the map. It is the final prize of *Throw Master* (Route 36).
</details>

<details><summary><b>Where can't I throw Balls on the map?</b></summary>

In the Safari Zone, during the Bug-Catching Contest and in the Battle
Frontier facilities (Pike, Pyramid, Trainer Hill). Roaming legendaries and
mass outbreak Pokémon always start a battle.
</details>

<details><summary><b>How do I send my Pokémon to fight on the map?</b></summary>

**Tap L** to switch from the Ball to the Pokémon that follows you (the ball at
the bottom left shows it), face a wild Pokémon up to 5 tiles away and press **R**. It
runs there, the two clash and it runs back, with no battle screen; you can
keep walking meanwhile. Tap **L** again to go back to the Balls.

- The one that fights is the one that **follows you**: the first in your party
  that can still battle. To send another, change the order of the party.
- One fight at a time: until it is back, **R** does nothing and the Start menu
  stays closed.
- If a **Trainer** spots you meanwhile, their battle starts at once and your
  Pokémon is back with you. If the two were already clashing, the result counts;
  if it was still running there, nothing happened.
- It needs **OVERWORLD CATCH** on and a Pokémon following you, so not while
  surfing, riding or on a bike. With BUTTON MODE `L=A` you cannot switch.
- Not where Balls cannot be thrown on the map (see above).
</details>

<details><summary><b>What do I win, and what do I risk?</b></summary>

| | Your Pokémon | The wild one |
| --- | --- | --- |
| **You win** | **a third** of the Exp. of a normal battle, and 0 to 25% of its maximum HP lost | gone |
| **You lose** | half of its maximum HP lost, no Exp. | stays there |

It **never faints** this way: 1 HP always stays, and with 1 HP it does not go.
Only the one that fought gets Exp., and no EVs. It can grow a level, but it
**does not evolve** on the spot (it will at the next level it gains in a real
battle, or with a Rare Candy) and learns no moves: if there is a new one the
note says so, and the Move Relearner teaches it. The level cap, the Exp.
multiplier and the Exp. boosts count as in battle.
</details>

<details><summary><b>Who wins a fight on the map?</b></summary>

Level and type decide, luck very little. Each one hits with the higher of
Attack and Sp. Atk; moves, Abilities and held items do not count, and a Pokémon
with two types counts as its **first type only**, both hitting and being hit.
The fight is always worked out from full HP, so a hurt Pokémon wins as often as
a healthy one; the HP it loses then come off what it has left.

The HP it loses depends on how close the fight was: none if it would have
ended with 75% of its HP or more, 5% from 50%, 10% from 25%, 25% below that.
The formula is the one Bulbapedia gives for the *Let's Go!* mode of Scarlet and
Violet.
</details>

<details><summary><b>Why does my Pokémon refuse to go?</b></summary>

A low sound means no. It does not fight **shiny** Pokémon, **alphas**, roaming
legendaries and mass outbreak Pokémon, so you cannot lose one by mistake. It
also stays if it has 1 HP, or if it cannot walk there: water or a ledge in
between. With a wall or a person in the way nothing happens at all.

The Pokémon of the story that stand on the map, like the red Gyarados,
are not a target either: speak to them.
</details>

<details><summary><b>What if another wild Pokémon touches us during the fight?</b></summary>

It becomes a real **double battle**: your first two Pokémon against the two
wild ones, with the HP lost so far. The fight on the map is called off, the
battle gives its own Exp. As in any battle against two, a Ball can be thrown
only when one is left.

It is a normal battle against the newcomer if you have only one Pokémon able
to battle, if the newcomer is a roaming or mass outbreak Pokémon, or if the two
were not clashing yet or had already finished.
</details>

<details><summary><b>How does it work in a Nuzlocke?</b></summary>

**Winning uses up the area's encounter**, as if you had met and defeated that
Pokémon in battle; a defeat does not. Pokémon the rules do not count (Species
Clause, One Type) do not use it up. The double battle uses it up however it
ends, if at least one of the two counts.
</details>

<details><summary><b>Why does a Pokémon walk away, come closer or chase me?</b></summary>

Each species family has a **temperament**: some wander, some watch you, some
come closer, chase you, run away or vanish. Shiny ones sparkle and never
vanish. Up to three Pokémon share the grass at a time, two on water, in caves
and indoors; with OVERWORLD CATCH off there are more of them, and they see
and hear you as in Heart & Soul.
</details>

<details><summary><b>Can I catch a Trainer's Pokémon?</b></summary>

Yes, with the **TcloneR** in your bag (a Key Item from the *TcloneR* quest):
a Ball thrown in a Trainer battle **always** catches, and you get a copy.
The Trainer does not count as beaten. Against two Trainers at once, the
one whose team you beat does count as beaten and pays you their prize; the
other, whose Pokémon you caught, does not. See [The TcloneR](#the-tcloner).
</details>

<details><summary><b>Where do I buy Balls, and how much?</b></summary>

Every Mart sells them cheaper than in Heart & Soul, and special Balls are
added to the usual stock as you earn badges:

| Ball | Price | From |
| --- | --- | --- |
| Poké Ball / Great Ball / Ultra Ball | 10 / 15 / 30 | as in Heart & Soul |
| Quick Ball | 50 | Azalea Town |
| Heal Ball | 50 | the start |
| Nest Ball, Repeat Ball | 100 | the start |
| Net, Dive, Dusk, Timer, Luxury Ball | 100 | one badge |
| Kurt's Love, Lure, Friend, Heavy, Moon, Fast, Level Ball | 500 | two badges (Kurt still makes them from Berries) |

Town stock is added to the usual badge-based list, never in place of it.
Other things sold: Ability Patch 100 and Ability Capsule 75 (Violet City),
the six vitamins 700, the EV-lowering Berries at Goldenrod Department Store
4F, Nature Mints 100 at the Goldenrod flower shop (from the third badge, with
the challenge menu's `MINTS` on), the **Shiny Genome** 30000 at the Viridian
City Mart, and **Bottle Caps** 20000 / **Gold Bottle Caps** 60000 from a
Hiker in Victory Road, near the way out to the Indigo Plateau.
</details>

<details><summary><b>Does a Nuzlocke run count a failed throw as the area's encounter?</b></summary>

No: only a successful catch marks the area.
</details>

---

## Alpha Pokémon

<details><summary><b>What is an alpha?</b></summary>

A wild Pokémon that is **half again as large** on the map, **10 levels
higher** than the others around it, and **always aggressive**: it comes
for you as soon as it notices you. In battle it starts like a totem, with
**Attack, Defense, Sp. Atk, Sp. Def and Speed raised by one stage**.

Caught, it **stays an alpha**:

- a red **α** by its picture in the summary, and in the corner of its
  picture in the PC;
- its **Hidden Ability**, if its species has one;
- **one extra move its species does not learn by level** (an Egg move, or a
  tutor move if it has none), in a free slot or in place of the fourth;
- it is drawn **bigger** when it follows you or when you surf on it.
</details>

<details><summary><b>How do I make an alpha appear?</b></summary>

With **OVERWORLD CATCH on** (it is on in a new game), about **1 wild Pokémon
in 20** that appears on the map becomes an alpha, if the place has alphas
(see the tables below). Rules:

- **one alpha at a time on land and one on water**, and **one of each per
  visit**: once one has appeared, leave the place and come back for another
  chance;
- the alpha's species is drawn from the place's list, not from the Pokémon
  that was about to appear, and only among those that live there **at that
  time of day**;
- it **never vanishes** while you stay on the map, and a DexNav search leaves
  it there;
- a **shiny alpha** is possible;
- never in the Safari Zone or the Bug-Catching Contest, never a roaming
  legendary, a mass outbreak Pokémon or Feebas.
</details>

<details><summary><b>Why can't I throw a Ball at an alpha?</b></summary>

An alpha can be caught only up to a level that grows with your badges.
Above it, in battle the Ball stays in the bag; on the map the Ball bounces
off, comes back to you and the alpha notices you. Run, and come back
stronger.

| Johto badges | Highest catchable level (LEVEL CAP off or NORMAL) | With LEVEL CAP HARD |
| --- | --- | --- |
| 0 | 11 | 8 |
| 1 | 16 | 15 |
| 2 | 21 | 20 |
| 3 | 25 | 23 |
| 4 | 39 | 37 |
| 5 | 44 | 41 |
| 6 | 46 | 45 |
| 7 | 57 | 54 |
| 8 | 68 | 66 |
| Johto Champion | every alpha | every alpha |

The rule: the level cap of your badges (the NORMAL table even with LEVEL CAP
off) plus 8 levels from the fourth badge, 12 from the seventh.
</details>

<details><summary><b>From how far does an alpha notice me?</b></summary>

It sees and hears you from **2 tiles** with 0-3 badges, **4** with 4-6 and
**7** with 7 or more (Kanto badges count too). Creeping with **B** keeps
you silent, but not invisible.
</details>

<details><summary><b>Is an alpha harder to catch?</b></summary>

With the classic formula, only because of its higher level. With
**ARCEUS FORMULAS** on, a Ball thrown on the map counts it as **4 ranks
higher**, as in Legends: Arceus: see
[Formulas](#formulas).
</details>

<details><summary><b>Which Pokémon can be an alpha, and where?</b></summary>

The tables list, for every place with wild Pokémon, the species that can come
out as an alpha **on land** and **on the water** (while surfing). *(day)* and
*(night)* mark a species that is an alpha there only at that time; without a
mark it can be one at any time. A dash means no alpha there.

\* *Alpha level*: the place's wild levels + 10, **before** the level
scaling. With LEVEL SCALING on, wild Pokémon follow your team and the alpha
is 10 levels above them.

<!-- ALPHA-TABLES:BEGIN (generated by tools/faq_alphas.py: do not edit by hand) -->

#### Johto routes

| Place | On land | On water (Surf) | Alpha level* |
| --- | --- | --- | --- |
| Route 29 | Pidgey (day), Rattata, Hoppip (day) | — | land 12-13 |
| Route 30 | Caterpie (day), Weedle (day), Spinarak (night) | Poliwhirl, Magikarp, Poliwag | land 13-14, water 25-34 |
| Route 31 | Pichu (day), Gastly (night), Ledyba (day) | Poliwhirl, Magikarp, Poliwag | land 14-15, water 25-34 |
| Route 32 | Ekans (day), Mareep, Gastly (night) | Tentacruel, Qwilfish, Quagsire | land 15-17, water 25-34 |
| Route 33 | Machop, Zubat (night) | — | land 18-19 |
| Route 34 | Drowzee (night), Abra, Jigglypuff | Tentacruel, Kingler, Corsola | land 20-24, water 25-34 |
| Route 35 | Yanma, Growlithe, Snubbull (day) | Golduck, Poliwhirl, Magikarp | land 24-28, water 25-34 |
| Route 36 | Growlithe (day), Houndour (night), Bellsprout (day) | — | land 14-16 |
| Route 37 | Vulpix, Stantler, Ledian (day) | — | land 25-29 |
| Route 38 | Miltank (day), Tauros (day), Meowth | — | land 29-31 |
| Route 39 | Ponyta (day), Magnemite, Meowth (night) | — | land 28-31 |
| Route 40 | — | Tentacruel, Kingler, Corsola | water 30-36 |
| Route 41 | — | Tentacruel, Mantine, Lanturn | water 30-36 |
| Route 42 | Arbok (day), Marill (night), Gligar | Seaking, Remoraid, Magikarp | land 30-32, water 30-39 |
| Route 43 | Skarmory, Girafarig, Flaaffy | Poliwag, Magikarp | land 31-34, water 20-34 |
| Route 44 | Lickitung, Tangela (day), Weepinbell | Poliwhirl, Magikarp, Poliwag | land 42-46, water 34-42 |
| Route 45 | Donphan, Ursaring, Skarmory | Dragonair, Magikarp, Dratini | land 41-47, water 15-34 |
| Route 46 | Phanpy (day), Spearow (day), Geodude | — | land 12-13 |
| Route 47 | Chansey, Farfetch'd, Miltank | Tentacruel, Lanturn, Staryu | land 43-50, water 20-35 |
| Route 48 | Tauros, Girafarig, Farfetch'd | — | land 32-36 |

#### Towns and cities

| Place | On land | On water (Surf) | Alpha level* |
| --- | --- | --- | --- |
| Blackthorn City | — | Poliwhirl, Magikarp, Poliwag | water 15-29 |
| Celadon City | — | Muk, Grimer | water 56-58 |
| Cerulean City | — | Seaking, Poliwhirl, Magikarp | water 51-57 |
| Cherrygrove City | — | Kingler, Corsola (day), Staryu (night) | water 25-34 |
| Cianwood City | — | Tentacruel, Kingler (night), Lanturn (day) | water 25-34 |
| Cinnabar Island | Magmar, Weezing, Torkoal | Tentacruel, Lanturn, Wailmer | land 50-60, water 53-58 |
| Ecruteak City | — | Poliwhirl, Magikarp, Poliwag | water 25-34 |
| Fuchsia City | — | Gyarados, Magikarp | water 51-58 |
| New Bark Town | — | Tentacruel, Lanturn, Shellder | water 35-39 |
| Olivine City | — | Kingler, Corsola (day), Staryu (night) | water 25-34 |
| Olivine City port | — | Tentacruel, Lanturn, Shellder | water 25-34 |
| Vermilion City | — | Tentacruel, Lanturn, Shellder | water 53-58 |
| Vermilion City port | — | Tentacruel, Lanturn, Shellder | water 53-58 |
| Violet City | — | Poliwhirl, Magikarp, Poliwag | water 25-34 |
| Viridian City | — | Poliwhirl, Magikarp, Poliwag | water 51-57 |

#### Caves, towers, forests and other places

| Place | On land | On water (Surf) | Alpha level* |
| --- | --- | --- | --- |
| Alola, open sea | — | Corsola, Mantyke, Luvdisc | water 53-55 |
| Burned Tower 1F | Slugma, Raticate, Koffing | — | land 23-25 |
| Burned Tower B1F | Magmar, Misdreavus | — | land 26-28 |
| Cerulean Cave 1F | Machamp, Electrode, Magneton | Gyarados, Golduck, Poliwhirl | land 56-71, water 60-68 |
| Cerulean Cave B1F | Crobat, Magnezone, Alakazam | Gyarados, Golduck, Poliwhirl | land 59-74, water 60-68 |
| Cerulean Cave B2F | Annihilape, Parasect | Gyarados, Slowbro, Slowking | land 62-77, water 50-77 |
| Cliff Edge Cave | Steelix, Kingler, Machoke | — | land 33-36 |
| Cliff Edge Gate | — | Quagsire | water 30-50 |
| Dark Cave, north side | Ursaring (day), Wobbuffet (night) | Seaking, Magikarp, Goldeen | land 40-45, water 15-29 |
| Dark Cave, south side | Teddiursa, Dunsparce, Larvitar | Seaking, Magikarp, Goldeen | land 12-14, water 15-29 |
| Diglett's Cave | Dugtrio | — | land 52-59 |
| Dragon's Den | — | Dragonite, Kingdra, Gyarados | water 20-29 |
| Ice Path 1F | Swinub (day), Delibird (night) | — | land 31-34 |
| Ice Path B1F | Jynx (day), Sneasel | — | land 42-44 |
| Ice Path B2F | Piloswine, Golbat | — | land 42-44 |
| Ice Path B3F | Weavile, Jynx | — | land 42-46 |
| Ice Path B4F | — | — | — |
| Ilex Forest | Oddish, Venonat (night), Paras | Golduck, Poliwhirl, Magikarp | land 18-23, water 20-29 |
| Lake of Rage | — | Gyarados, Magikarp | water 20-23 |
| Mt. Moon | Solrock (day), Lunatone (night), Clefairy | — | land 53-60 |
| Mt. Mortar 1F, north | Rhyhorn, Cubone | Seaking, Marill, Magikarp | land 30-32, water 25-34 |
| Mt. Mortar 1F, south | Machop (day), Geodude | Seaking, Marill, Magikarp | land 30-32, water 25-34 |
| Mt. Mortar 2F | Raticate, Machoke, Graveler | Seaking, Marill, Magikarp | land 38-42, water 30-39 |
| Mt. Mortar B1F | Golbat, Azumarill | Seaking, Marill, Magikarp | land 30-32, water 25-34 |
| Mt. Silver 1F Item Room | Magmortar, Electabuzz (day), Golduck (night) | — | land 25-76 |
| Mt. Silver 1F Moltres Room | Pupitar (day), Misdreavus (night) | Golduck, Seaking, Poliwhirl | land 45-78, water 45-49 |
| Mt. Silver 1F Waterfall Room | Golem, Mismagius (night) | Lapras, Golduck, Seaking | land 25-75, water 50-75 |
| Mt. Silver 2F | Quagsire, Electivire | Lapras, Golduck, Quagsire | land 45-75, water 50-75 |
| Mt. Silver 3F | Crobat, Tyranitar | — | land 45-75 |
| Mt. Silver, mountainside | Ursaring, Houndoom, Rapidash | — | land 71-79 |
| Mt. Silver, outside | Charizard (day), Blastoise (night), Venusaur | Poliwhirl, Magikarp, Poliwag | land 60-64, water 44-54 |
| Mt. Silver, snowy summit | Annihilape (night), Mamoswine, Weavile | — | land 71-79 |
| National Park | Scyther, Sunkern (day), Nidoran♂ (day) | — | land 20-27 |
| Rock Tunnel 1F | Kangaskhan (day), Marowak (day), Mawile | — | land 52-56 |
| Rock Tunnel B1F | Machoke (day), Sableye, Haunter (night) | — | land 52-55 |
| Rocket Hideout B1F | — | — | — |
| Ruins of Alph | Natu, Wooper (night) | Quagsire, Poliwhirl, Magikarp | land 14-16, water 25-34 |
| Ruins of Alph B1F | — | — | — |
| Seafoam Islands 1F | Dewgong, Snorunt, Piloswine | — | land 50-58 |
| Seafoam Islands B1F | Jynx, Spheal | — | land 50-58 |
| Slowpoke Well B1F | — | Slowbro, Seaking, Magikarp | water 20-34 |
| Slowpoke Well B2F | — | Slowbro, Seaking, Magikarp | water 25-34 |
| Sprout Tower 2F | — | — | — |
| Sprout Tower 3F | — | — | — |
| Tin Tower 3F | — | — | — |
| Tin Tower 4F | — | — | — |
| Tin Tower 5F | — | — | — |
| Tin Tower 6F | — | — | — |
| Tin Tower 7F | Ambipom, Furret | — | land 45-55 |
| Tin Tower 8F | Noctowl, Mismagius | — | land 45-55 |
| Tin Tower 9F | Fearow, Gengar | — | land 45-55 |
| Tohjo Falls Cavern | — | Seaking, Slowpoke, Magikarp | water 30-34 |
| Union Cave 1F | Onix, Cubone, Sandshrew | Magikarp, Wooper, Goldeen | land 18-19, water 25-34 |
| Union Cave B1F | Geodude, Marill | Seaking, Quagsire, Magikarp | land 18-19, water 25-34 |
| Union Cave B2F | Kangaskhan, Golbat, Quagsire | Lanturn, Tentacruel, Chinchou | land 30-35, water 25-34 |
| Victory Road 1F | Golem, Sandslash | — | land 52-55 |
| Victory Road B1F | Donphan, Rhydon | Tentacruel, Lanturn, Quagsire | land 52-55, water 40-50 |
| Victory Road B2F | Steelix, Rhyperior | — | land 52-55 |
| Viridian Forest | Butterfree, Beedrill, Pikachu | — | land 55-56 |
| Whirl Islands 1F | Krabby, Natu, Pidgeotto (day) | Mantine, Seadra, Staryu (day) | land 34-37, water 25-34 |
| Whirl Islands B1F | Corsola, Seel | Mantine, Seadra, Horsea | land 34-37, water 25-34 |
| Whirl Islands B1F, inner part | — | — | — |
| Whirl Islands B2F | Golduck, Skarmory | Tentacruel, Kingler, Seadra | land 36-39, water 25-34 |
| Whirl Islands B3F | Slowbro, Drowzee | Kingler, Seadra, Tentacruel | land 36-39, water 25-34 |
| Whirl Islands, descent | Tentacruel, Omanyte, Kabuto | Tentacruel, Kingler, Seadra | land 36-39, water 25-34 |

#### Kanto routes

| Place | On land | On water (Surf) | Alpha level* |
| --- | --- | --- | --- |
| Route 1 | Furret (day), Poochyena, Hoothoot (night) | Poliwhirl, Magikarp, Poliwag | land 52-58, water 51-57 |
| Route 2 | Zigzagoon, Butterfree (day), Ledian (day) | Poliwhirl, Magikarp, Poliwag | land 53-59, water 51-57 |
| Route 3 | Arbok (day), Clefairy (night), Wigglytuff | — | land 51-60 |
| Route 4 | Zangoose (day), Seviper (night), Clefairy (night) | Seaking, Magikarp, Goldeen | land 51-60, water 51-57 |
| Route 5 | Snubbull (day), Spinda, Jigglypuff | — | land 53-58 |
| Route 6 | Granbull (day), Plusle, Minun | Golduck, Poliwhirl, Magikarp | land 53-58, water 51-57 |
| Route 7 | Ralts, Murkrow (night), Jigglypuff | — | land 50-60 |
| Route 8 | Duskull (night), Haunter (night), Kadabra | — | land 50-60 |
| Route 9 | Venomoth (night), Fearow (day), Marowak (day) | Seaking, Magikarp, Goldeen | land 50-58, water 51-56 |
| Route 10 | Electabuzz, Voltorb, Electrike | Seaking, Magikarp, Goldeen | land 51-60, water 51-56 |
| Route 11 | Hypno (night), Slakoth, Raticate | — | land 54-59 |
| Route 12 | Quagsire (night), Chansey, Nidorina (day) | Tentacruel, Quagsire, Carvanha | land 55-59, water 57 |
| Route 13 | Chansey, Nidorino (day), Seedot | Tentacruel, Quagsire, Magikarp | land 55-59, water 57 |
| Route 14 | Blissey, Venomoth (night), Skiploom (day) | Tentacruel, Quagsire, Magikarp | land 51-60, water 57 |
| Route 15 | Venomoth (night), Volbeat (day), Illumise (night) | Tentacruel, Quagsire, Magikarp | land 55-59, water 57 |
| Route 16 | Muk, Murkrow (night), Grimer | — | land 50-58 |
| Route 17 | Muk, Gulpin, Houndour | — | land 52-59 |
| Route 18 | Noctowl (night), Doduo, Kecleon | — | land 50-58 |
| Route 19 | — | Tentacruel, Quagsire, Wingull | water 53-58 |
| Route 20 | — | Dewgong (day), Quagsire, Clamperl | water 53-58 |
| Route 21 | Mr. Mime (day) | Tentacruel, Quagsire, Corphish | land 51-60, water 53-58 |
| Route 22 | Ponyta (day), Doduo (day), Poliwag (night) | Poliwhirl, Magikarp, Poliwag | land 53-59, water 51-57 |
| Route 24 | Butterfree (day), Spoink (night), Sunkern (day) | Seaking, Poliwhirl, Magikarp | land 51-58, water 51-56 |
| Route 25 | Butterfree (day), Pidgeotto (day), Swablu | Seaking, Luvdisc, Poliwag | land 51-57, water 51-56 |
| Route 26 | Charmeleon, Ivysaur, Wartortle | Tentacruel, Magikarp, Tentacool | land 15-52, water 35-44 |
| Route 27 | Quilava, Bayleef, Croconaw | Tentacruel, Magikarp, Tentacool | land 15-52, water 25-34 |
| Route 28 | Rapidash (day), Dodrio (day), Tangela | Poliwhirl, Magikarp, Poliwag | land 49-53, water 44-54 |

#### Sinjoh

| Place | On land | On water (Surf) | Alpha level* |
| --- | --- | --- | --- |
| Route 49 | Sneasler, Wyrdeer, Hisuian Sneasel | Gyarados, Overqwil, Relicanth | land 55-80, water 55-70 |
| Route 50 | Hisuian Electrode, Kleavor | — | land 55-80 |
| New Sinjoh hot springs | Hisuian Arcanine, Ursaluna, Magmar | — | land 55-80 |
| Sinjoh Ruins | Wyrdeer, Hisuian Arcanine | — | land 55-80 |
| Sinjoh Ruins Regice Room | — | — | — |
| Sinjoh Ruins Regirock Room | — | — | — |
| Sinjoh Ruins Temple | Aerodactyl, Lileep, Anorith | — | land 15 |
| Snowswept Cavern | Sneasler, Meditite, Sableye | — | land 60-80 |

#### Alola islands

| Place | On land | On water (Surf) | Alpha level* |
| --- | --- | --- | --- |
| Akala Cave | Lunatone, Solrock | — | land 53-55 |
| Akala Forest | Beedrill, Butterfree, Heracross | — | land 53-55 |
| Akala Isle | Magmortar, Probopass | Gyarados, Lapras, Starmie | land 53-55, water 53-55 |
| Melemele Isle | Leafeon, Alolan Persian, Alolan Raticate | Starmie, Seadra, Corsola | land 53-55, water 53-55 |
| Poni Cave | Electabuzz, Mawile, Alolan Graveler | Golduck, Kingler, Barboach | land 53-55, water 53-55 |
| Poni Isle | Pinsir, Miltank, Tauros | Kingler, Crawdaunt, Pelipper | land 53-55, water 53-55 |
| Ula'ula Cave | Sneasel, Delibird, Loudred | — | land 53-55 |
| Ula'ula Cave, inner part | — | — | — |
| Ula'ula Isle | Pinsir, Scyther, Tangrowth | Cloyster, Octillery, Kingler | land 53-55, water 53-55 |

#### Legendary islands

| Place | On land | On water (Surf) | Alpha level* |
| --- | --- | --- | --- |
| Faraway Island | Mudkip, Torchic, Treecko | — | land 15 |

<!-- ALPHA-TABLES:END -->
</details>

<details><summary><b>Is there a reward for catching alphas?</b></summary>

Yes: the *Alpha Hunter* quest, see [Alpha Hunter](#alpha-hunter).
</details>

---

## Side quests

A red **!** over a character means a quest to take on; a **blue** one, a
prize waiting for you. Some stories open by themselves the first time you talk to
the right person, with no **!** to point at them. Open the **Quests** icon of the pause menu to see
where each quest stands, with a picture and the place to go next.

<details><summary><b>Where does each quest start?</b></summary>

The Quest Book tells you too, without the name of the quest: open a `??????` line and
its place is at the bottom. Johto's show once you are the **Champion**, Kanto's with all
**16 Badges**, the others after you beat **Red**. Some ask for something else first.

In the story order of the Quest Book.

| Quest | Who | Where | Available |
| --- | --- | --- | --- |
| [The Johto Pokédex](#the-johto-pokédex) | Prof. Elm | **New Bark Town**, Elm's lab | back from Mr. Pokémon, once the aide has given you the Poké Balls |
| [Catch'em all](#catchem-all) | Al, Elm's aide | **New Bark Town**, outdoors, west side toward Route 29 | as *The Johto Pokédex* |
| [The Strongest in Johto / in Kanto](#the-strongest-in-johto-and-in-kanto) | Cody (Johto), Cara (Kanto) | **Cherrygrove City**, north-east; **Vermilion City**, near the Mart | once you have the Pokégear |
| [Type Collector](#type-collector) | a new aide | **New Bark Town**, Elm's lab | once you have the Pokédex |
| [Alpha Hunter](#alpha-hunter) | a Camper | **Violet City**, south-west, by the road to Route 32 | from the start |
| [Shadow on the Tower](#shadow-on-the-tower-and-flickering-lights) | a Sage | **Sprout Tower**, ground floor | after Falkner, once the Elder has given you Flash |
| [Unown Report](#unown-report) | a scientist | **Ruins of Alph**, research center | after the Zephyr Badge |
| [The TcloneR](#the-tcloner) | a scientist, Elm's former assistant | **Azalea Town**, by the Slowpoke Well entrance | from the start |
| [The Famous Soup](#deliveries) | a Cook | **Azalea Town**, Pokémon Center | from the start |
| [Kurt's Balls](#kurts-balls) | Kurt | **Azalea Town**, Kurt's house | after the Slowpoke Well |
| [Forest Creatures](#side-stories) | Kurt | **Azalea Town**, Kurt's house | when you bring him the GS Ball |
| [Egg Survey](#egg-survey) | the Day Care couple's grandson | **Route 34**, inside the Day Care | from the start |
| [The Deadly Buzz](#the-deadly-buzz-and-the-raging-bull) | a Camper on the run | **National Park** | from the start |
| [A Shining Memory](#a-shining-memory-stubborn-magikarp-a-mighty-flash-contest-star) | a photographer | **National Park**, the square in the south | from the start |
| [Throw Master](#throw-master) | a Camper | **Route 36**, east end, next to Violet City | from the start |
| [The Raging Bull](#the-deadly-buzz-and-the-raging-bull) | a farmhand | **Route 39**, the barn | once the farm's sick Miltank is well and you beat Jasmine |
| [A Sea of Milk](#deliveries) | the owner | **Olivine City**, the Cafe | from the start |
| [A Mighty Flash](#a-shining-memory-stubborn-magikarp-a-mighty-flash-contest-star) | a Sailor | **Olivine City**, the Lighthouse, ground floor | once Amphy is well again |
| [The Delivery](#show-me-a-pokémon) | a little boy | **Mahogany Town**, a house | from the start |
| [Stubborn Magikarp](#a-shining-memory-stubborn-magikarp-a-mighty-flash-contest-star) | a Fisherman | **Lake of Rage**, on the southern shore | from the start |
| [From Zero to 68](#from-zero-to-68) | a veteran, with his Pidgeot | **Indigo Plateau**, Pokémon Center | when you get there |
| [Dojo Leaders](#dojo-leaders) | nobody: it opens by itself | the **Quest Book** | when the ship lands in Kanto |
| [Rocket Infiltrators](#rocket-infiltrators) | Looker | **Lavender Town** | after you become the Champion |
| [Flickering Lights](#shadow-on-the-tower-and-flickering-lights) | an engineer | **Power Plant**, near the entrance | once you are the Champion and the generator runs again |
| [A Real Clefairy](#show-me-a-pokémon) | the Clefairy fan | **Vermilion City**, Pokémon Fan Club | once he has given you the lost doll |
| [Original Copy](#show-me-a-pokémon) | the Copycat | **Saffron City**, her house | once she has her doll back |
| [Hyper Training](#hyper-training) | a black belt | **Saffron City**, outside the Fighting Dojo | in Kanto |
| [Bill's Grandpa](#side-stories) | Bill's grandpa | **Route 25**, Bill's house | in Kanto |
| [A Shadow in the Fog](#a-shadow-in-the-fog) | Bill's grandpa | **Route 25**, Bill's house | once he has seen his five Pokémon, and Misty and Suicune are done at the cape |
| [Alola Tour](#side-stories) | a captain | **Route 13**, by the sea | in Kanto, with or without the strange souvenir |
| [Baoba's Business](#side-stories) | Baoba, on the phone | **Fuchsia City** | when he calls you there |
| [Help Wanted](#help-wanted) | the nurse | **Fuchsia City**, Pokémon Center | in Kanto |
| [Ninja School](#ninja-school) | a student of Janine's | **Fuchsia City**, outside the Gym | after the Soul Badge (Janine) |
| [Safari Challenge](#safari-challenge) | a warden | **Fuchsia City**, Safari Zone entrance | after the Soul Badge (Janine) |
| [Living Fossils](#living-fossils) | a scientist | **Pewter City**, the Museum, ground floor | after the Boulder Badge (Brock) |
| [The Cat Burglars](#the-cat-burglars) | a robbed man | **Cerulean City**, his house | after the Cascade Badge (Misty), once the Machine Part is back and the Underground Path open |
| [Mourning Marowak](#mourning-marowak) | a boy | **Lavender Town**, Mr. Fuji's house | after four Kanto Badges, once the Machine Part is back |
| [Garbage Disposal](#garbage-disposal) | the old man by the pond | **Celadon City**, the lawn north of the pond (you need Surf) | after two Kanto Badges |
| [The Moon Dance](#deliveries) | Amy, a scientist | **Mt. Moon Square**, at the east end of the lawn, on the way to a hidden clearing | in Kanto, at night |
| [Friends in the Woods](#deliveries) | a Bug Catcher | **Route 2**, south gate of Viridian Forest | in Kanto |
| [A New Contestant](#show-me-a-pokémon) | a lady | **Viridian City**, the Contest lobby | in Kanto |
| [Contest Star](#a-shining-memory-stubborn-magikarp-a-mighty-flash-contest-star) | the judge | **Viridian City**, the Contest lobby | after *A New Contestant* (in a Nuzlocke, once you accept it) |
| [Hot Tracks](#hot-tracks) | a Trainer | **Cinnabar Island**, Pokémon Center | after five Kanto Badges |
| [Blue Tea](#blue-tea) | Daisy | **Pallet Town**, Blue's house | after six Kanto Badges |
| [Red's Path](#reds-path) | the guide of each Kanto Gym | at the entrance of each **Kanto Gym** (Blaine's is in the **Seafoam Islands**) | once that Gym's Leader is beaten |
| [Oak's Starters](#oaks-starters) | Prof. Oak | **Pallet Town**, Oak's lab | after 3 *Red's Path* challenges |
| [Eevee in the Sun](#eevee-in-the-sun) | the old lady managing the mansion | **Celadon City**, Celadon Mansion 1F | after the whole *Red's Path* |
| [Rebuilding Cinnabar](#deliveries) | Blaine | **Cinnabar Island** | after the 16th Badge (Blue) |
| [Lorelei's Watch](#the-old-elite-four) | a Fisherman | **Fuchsia City**, south, by the sea | after the 16th Badge (Blue) |
| [The Nameless Grave](#the-old-elite-four) | Prof. Oak | **Pallet Town**, Oak's lab | after the 16th Badge (Blue) |
| [The Hundredth Defeat](#the-old-elite-four) | the Dojo Master | **Saffron City**, Fighting Dojo | after the 16th Badge (Blue) |
| [The First Scale](#the-old-elite-four) | Clair | **Blackthorn City**, the Gym | after the 16th Badge (Blue) |
| [Sinjoh Tour](#side-stories) | Meara | **Mt. Silver**, the Pokémon Center | with or without the flute |
| [Legends & Mysteries](#legends--mysteries) | nobody: it opens by itself | the **Quest Book** | from the start |

One more character belongs to the quests without starting one: **Elm's
Aide** in the **Violet City Pokémon Center** gives you the **Candy Jar** (with
the Togepi Egg).
</details>

<details><summary><b>Do catches made before I meet the quest-giver count?</b></summary>

It depends on the quest:

- **They count**: *The Johto Pokédex*, *Type Collector*, *Unown Report*,
  *Legends & Mysteries* and *Catch'em all* (they read your Pokédex), *The Strongest in Johto / in Kanto* (every
  Trainer ever beaten), *Alpha Hunter* (every alpha ever caught).
- **They start from when you accept**: *Throw Master*, *Ninja School*,
  *Kurt's Balls*, *Egg Survey*, *Safari Challenge*.
</details>

<details><summary><b>My bag is full: is a prize lost?</b></summary>

No. A prize is marked as given only once it is in the bag: talk to the
character again after making room. Pokémon go to the PC when your team is
full.
</details>

<details><summary><b>What is "The Journey"?</b></summary>

The main quest: always open, first in the book, and nobody gives it to you.
It shows the **next step of the main story**, from Prof. Elm's lab to Red at
the summit of Mt. Silver: one step per event the story needs, with the place
to go and a picture. It saves nothing of its own: it reads how far the story
is, so it is right on a save made before this version too.

- **Free order**: where the game lets you choose (the Kanto Gyms, Chuck and
  the medicine for Ampharos), the book keeps showing the first one in its
  list that you have not done yet; the ones you do out of order are simply
  ticked off along the way.
- **In Kanto** the book sends you to the Power Plant before the Gyms: Misty
  is not at her Gym until the Machine Part is back, so it is part of the
  way to Red.
- The quest is **complete** once Red is beaten.

Its subquests are the **sixteen Gyms**, Johto then Kanto, ticked as you win
them.
</details>

<details><summary><b>Where are "Johto Badges" and "Kanto Badges"?</b></summary>

Gone: they had no prizes and listed the same Gyms that The Journey now has
as its subquests. On an old save only one thing is lost: if you had pinned
one of them as a favourite, the pin goes with it.
</details>

<details><summary><b>In what order are the quests listed?</b></summary>

**START** switches between two orders: **A-Z**, and the **story order**,
roughly the order in which you meet the quests. Favourites (**SELECT**) stay
on top in both.
</details>

### The TcloneR

<details><summary><b>How does the TcloneR quest work?</b></summary>

One of Prof. Elm's former assistants went over to Team Rocket and built a
device that clones a Trainer's Pokémon. You meet him six times along Team
Rocket's plot and learn why he did it:

1. **Azalea Town**, by the Slowpoke Well entrance;
2. **Mahogany Town**: inside the **Rocket Hideout B1F** while Team Rocket is
   there, then outside the souvenir shop;
3. **Goldenrod City**, by the Radio Tower, from the takeover on;
4. **Cerulean City**, by the Pokémon Center;
5. **Saffron City**, in the lobby of **Silph Co.**;
6. **Pallet Town**, in **Oak's lab**, where he stays for good.

From the second meeting on, he hands out every prize you have earned each time
you talk to him.

He gives you the **TcloneR** (Key Item) the first time you meet him. With it
in the bag a Ball **always** catches a Trainer's Pokémon. The Trainer does not
count as beaten (no badge, no story step), stops noticing you until you leave
the map, and has the full team back every battle.

- Each Trainer counts **once** towards the prizes; Gym Leaders, the Elite Four
  and the Champion can be cloned.
- Left out: Battle Frontier, link and partner battles, Mirror Mode and the
  battles that are part of a story scene (Silver, the Rocket admins, the
  hideout alarm grunts, the Kimono Girls, Red…).
</details>

<details><summary><b>TcloneR prizes</b></summary>

From the scientist, at every meeting after the first (and in Oak's lab once he settles there), every 10 Trainers cloned:

| Clones | Prize |
| --- | --- |
| 10 | 20 Quick Balls |
| 20 | 10 Nuggets |
| 30 | 20 Ultra Balls |
| 40 | 15 Max Repels |
| 50 | 10 Rare Candies |
| 60 | 10 Big Nuggets |
| 70 | shiny **Totodile**, Lv. 5 |
| 80 | shiny **Chikorita**, Lv. 5 |
| 90 | shiny **Cyndaquil**, Lv. 5 |
| 100 | shiny **Weezing**, shiny **Arbok** and shiny **Meowth**, Lv. 50 |

The six Pokémon go to the PC.
</details>

### Throw Master

<details><summary><b>What do I have to do for the Camper of Route 36?</b></summary>

Three tests of Ball throwing, in any order:

| Test | Goal | Prize |
| --- | --- | --- |
| Unseen | catch **10** Pokémon before they notice you | 10 Quick Balls |
| Long Shot | catch **5** Pokémon with a Ball thrown from **5 tiles** | 10 Ultra Balls |
| On the Water | catch **3** Pokémon that are **on the water** (from the shore or surfing) | 10 Dive Balls |
| all three | | the **Catching Charm** |

With OVERWORLD CATCH off only *Unseen* can move on: a catch on the first turn
of a battle with a Poké, Great or Ultra Ball counts as unseen.
</details>

### Alpha Hunter

<details><summary><b>What does the Camper in Violet City give for alphas?</b></summary>

Every alpha you catch counts, also the ones caught before meeting him:

| Alphas caught | Prize |
| --- | --- |
| 1 | 10 Ultra Balls |
| 5 | 1 Gold Bottle Cap |
| 10 | 2 Big Nuggets |
| 30 | 1 **Master Ball** |

With OVERWORLD CATCH off he tells you alphas do not show up.
</details>

### Egg Survey

<details><summary><b>What does the Day Care grandson want?</b></summary>

Eggs **hatched after you accept**, for Prof. Elm's research:

| Eggs hatched | Prize |
| --- | --- |
| 1 | 1 Bottle Cap |
| 3 | 1 Bottle Cap |
| 5 | 1 Bottle Cap |
| 7 | 1 Bottle Cap |
| 10 | the **Oval Charm** |

Tip: a Day-Care Egg is 4 times as likely to be shiny with one shiny parent,
8 times with two.
</details>

### The Strongest in Johto and in Kanto

<details><summary><b>How do the two Ace Trainer challenges work?</b></summary>

There are two challenges, each with its own Ace Trainer, Quest Book entry and
Pokégear number:

| | **The Strongest in Johto** | **The Strongest in Kanto** |
| --- | --- | --- |
| Ask | **Cody**, Cherrygrove City | **Cara**, Vermilion City (near the Mart) |
| Goal | every Trainer of **20 routes** of Johto | every Trainer of **18 routes** of Kanto |
| Every route | its held item | its held item |
| Bottle Caps | with every **5th** prize (4 in all) | with every **3rd** prize (6 in all) |
| All routes | a **shiny Larvitar** (Lv. 5) + 1 Gold Bottle Cap | a **shiny Dratini** (Lv. 5) + 1 Gold Bottle Cap |

All the prizes waiting are handed over together, in a single message; those that do
not fit in the Bag stay waiting. Each of them hands out and calls you about their own routes only. Most of the
held items are found nowhere else in the game. Every Trainer you ever beat
counts, also before accepting; a rematch does not add anything.
</details>

<details><summary><b>I had started the old single challenge: what now?</b></summary>

The prizes you collected stay collected. Cody's challenge is the one you had
accepted; talk to **Cara** to take on Kanto's. If you had already
collected prizes of Kanto routes, the Bottle Caps paid back then are not
recounted: you can end up to 3 short of the 10.
</details>

<details><summary><b>Prize of each route</b></summary>

| Route | Prize | Route | Prize |
| --- | --- | --- | --- |
| 26 | Terrain Extender | 1 | Covert Cloak |
| 27 | Punching Glove | 3 | Ability Shield |
| 30 | Muscle Band | 4 | Booster Energy |
| 31 | Wide Lens | 6 | Heavy-Duty Boots |
| 32 | Metronome | 8 | Rocky Helmet |
| 33 | Binding Band | 9 | Weakness Policy |
| 34 | Shed Shell | 10 | Leftovers |
| 35 | Power Herb | 11 | Life Orb |
| 36 | Flame Orb | 12 | Choice Specs |
| 37 | Toxic Orb | 13 | Choice Scarf |
| 38 | Air Balloon | 14 | Focus Sash |
| 39 | Red Card | 15 | Expert Belt |
| 40 | Eject Button | 17 | Light Clay |
| 41 | Eject Pack | 18 | Black Sludge |
| 42 | Safety Goggles | 19 | Assault Vest |
| 43 | Protective Pads | 20 | Eviolite |
| 44 | Utility Umbrella | 21 | Choice Band |
| 45 | Throat Spray | 25 | Loaded Dice |
| 46 | Blunder Policy | | |
| 47 | Room Service | | |

Johto's routes (Cody) on the left, Kanto's (Cara) on the right; routes without Trainers
are not in the list.
</details>

### The Johto Pokédex

<details><summary><b>What does Prof. Elm give for the Johto Pokédex?</b></summary>

Pokémon **caught** (not just seen) in the Johto Pokédex:

| Caught | Prize |
| --- | --- |
| 50 | 10 Ultra Balls |
| 100 | 1 Bottle Cap |
| 150 | 2 Exp. Candy XL |
| 200 | 2 Bottle Caps |
| 250 | 3 Rare Candies |
| 282, the whole Johto Pokédex | the **Shiny Charm** |
</details>

### Type Collector

<details><summary><b>What does the new aide in Elm's lab want?</b></summary>

Five species **caught** of each of the 18 types. A dual-type Pokémon counts
for both its types.

| Goal | Prize |
| --- | --- |
| each type with 5 species | 1 Bottle Cap (18 in all) |
| all 18 types | 4 **Gold Bottle Caps** |
</details>

### Catch'em all

<details><summary><b>What does Al want, and what does he give?</b></summary>

Catch **every wild Pokémon** of an area, in the grass and on the water (what
the DexNav lists for it, at any time of day; fishing, Rock Smash and hidden
encounters do not count), in any order. An area is a route, a city with
Pokémon on the water, a Safari Zone or a whole cave, tower or forest with all
its floors. Al calls you when a catch finishes one.

There are two censuses, each with its own entry in the Quest Book:

- **Catch'em all in Johto!** (48 areas): from the start, as *The Johto Pokédex*.
  It includes Routes 26 and 27, Tohjo Falls, Victory Road and the Rocket
  Hideout.
- **Catch'em all in Kanto!** (39 areas): talk to Al again **after you become the
  Champion**. It includes Route 28 and Mt. Silver.

| For each area finished | Prize |
| --- | --- |
| any area | 1 Exp. Candy (XS to XL, the later the area the bigger) + 1 Bottle Cap |
| every 6th prize collected in that census | + 1 Gold Bottle Cap |
| all of Johto | the **third starter** left in Elm's lab (Lv. 5) + 1 Gold Bottle Cap |
| all of Kanto | a **partner Pikachu** (Lv. 5, all IVs 31, does not evolve) + 1 Gold Bottle Cap |

Al hands over everything that is waiting at once, and tells each item one time with
how many you got. The prizes of the areas that do not fit in the Bag stay waiting.

The Quest Book lists the areas and ticks the ones you have completed.
</details>

<details><summary><b>I had already finished the census of the 18 routes: what now?</b></summary>

The prizes you collected stay collected. The areas added since pay their own
prizes, but the final prize (the starter) is not given a second time. If you
had collected all 18 route prizes without receiving the starter, it now comes
after all 48 areas.
</details>

### Unown Report

<details><summary><b>What does the Ruins of Alph scientist give for Unown?</b></summary>

Different Unown forms caught (all 28, ! and ? included):

| Forms | Prize |
| --- | --- |
| 7 | 1 Bottle Cap |
| 14 | 1 Bottle Cap |
| 21 | 1 Bottle Cap |
| 28 | 1 Gold Bottle Cap + a **Choice Scarf** |
</details>

### Kurt's Balls

<details><summary><b>What does Kurt want?</b></summary>

One Pokémon caught with **each of his seven Balls** (Love, Lure, Friend,
Heavy, Moon, Fast, Level), after you accept. Every new Ball earns a prize,
whichever Ball it is:

| Balls done | Prize |
| --- | --- |
| 1 | 1 Bottle Cap |
| 2 | 5 Quick Balls |
| 3 | 1 Bottle Cap |
| 4 | 1 Bottle Cap |
| 5 | 5 Premier Balls |
| 6 | 1 Bottle Cap |
| 7 | 5 **Dream Balls** |
</details>

### Red's Path

<details><summary><b>How does Red's Path work?</b></summary>

Once you beat a Kanto Gym, its guide at the entrance offers a VR replay of
Red's journey: you play as **Red**, with **his team of that time**, against
the Leader as Red met them, in Red's order (Brock first, Giovanni last). No
running, no Exp., no evolutions, no money, nothing to lose: a loss just
lets you try again.

| Challenge | Where | Prize (Lv. 70, the Leader as Original Trainer) |
| --- | --- | --- |
| Brock | Pewter City Gym | Onix |
| Misty | Cerulean City Gym | Starmie |
| Lt. Surge | Vermilion City Gym | Raichu |
| Erika | Celadon City Gym | Vileplume |
| Koga | Fuchsia City Gym | Weezing |
| Sabrina | Saffron City Gym | Alakazam |
| Blaine | Seafoam Islands Gym | Arcanine |
| Giovanni | Viridian City Gym | Rhydon |

Winning challenges also opens *Oak's Starters* (3, 5 and 7 wins) and, with
all eight, *Eevee in the Sun*.
</details>

### Oak's Starters

<details><summary><b>What does Prof. Oak give?</b></summary>

Talk to him in his lab after winning *Red's Path* challenges: he tells you
what became of the starters Red left with him.

| Red's Path challenges won | Pokémon |
| --- | --- |
| 3 | Bulbasaur, Lv. 5 |
| 5 | Squirtle, Lv. 10 |
| 7 | Charmander, Lv. 5 |

All three have **OAK** as their Original Trainer.
</details>

### Eevee in the Sun

<details><summary><b>What does the old lady of the Celadon Mansion want?</b></summary>

After the whole *Red's Path*, she asks to see an **Umbreon** (a Pokémon of
your team). Show her one and she gives you her **last Eevee**, Lv. 5, with
you as Original Trainer and its friendship already high.
</details>

### Dojo Leaders

<details><summary><b>Where do I fight the Gym Leaders again?</b></summary>

At the **Fighting Dojo in Saffron City**, but each Leader has to be invited
first: after your voyage to Kanto they are out and about, and the quest book has a
hint for one at a time, in the order of the Badges. You can find the others before their
turn, too. Talk to them and they move to the Dojo, where you can
battle them as often as you like for **10 Battle Points** each time.

The Leaders of Johto can be found as soon as you land; those of Kanto after you
beat their Gym (Blaine after Blue's). The quest counts the Leaders **invited**, not
those beaten there, and has no prize of its own. On an old save the ones already
at the Dojo are ticked.
</details>

### Legends & Mysteries

<details><summary><b>Which legendary Pokémon can I catch, and where?</b></summary>

The quest book has a line for each of the **29**. The name is `??????` until you
**catch** that Pokémon. The place shows before, region by region, and it is the place
alone: how to get there, or what makes the Pokémon appear, is for you to find out.
The quest has no prize.

| Where the Pokémon is | The place shows |
| --- | --- |
| Johto (Embedded Tower included) | once you are the **Champion** |
| Kanto (Mt. Silver included) | with all **16 Badges** |
| Sinjoh Ruins, Alola, the event islands, Southern Island | after you beat **Red** |

| Pokémon | Where |
| --- | --- |
| Articuno, Groudon | Seafoam Islands |
| Zapdos | Route 10 |
| Moltres | Mt. Silver |
| Mewtwo | Cerulean Cave |
| Mew | Faraway Island |
| Raikou, Entei | roaming Johto |
| Suicune | Route 25 |
| Lugia | Whirl Islands |
| Ho-Oh | Tin Tower |
| Celebi | Ilex Forest |
| Latias, Latios | the one you name to Steven in Vermilion City (red is Latias, blue Latios) roams Kanto, the other is on Southern Island |
| Kyogre | Route 19 |
| Rayquaza | Embedded Tower |
| Jirachi | Mt. Moon |
| Deoxys | Birth Island |
| Regirock, Regice, Registeel, Regieleki, Regidrago, Regigigas, Arceus | Sinjoh Ruins |
| Tapu Koko, Tapu Lele, Tapu Bulu, Tapu Fini | Melemele, Akala, Ula'ula and Poni Isle |

A line is ticked when the species is **caught in the Pokédex**, however you got it.
</details>

<details><summary><b>The list gives no place even though I beat Red. Why?</b></summary>

The randomizer is on for fixed encounters: what waits in each place is drawn at every
battle, so the book cannot tell. Only Raikou, Entei, the roaming Latias or Latios and
Arceus, which are never randomized, keep their place.
</details>

### Side stories

<details><summary><b>Which stories open just by talking to somebody?</b></summary>

Five stories of Heart & Soul now have their page in the quest book. There is nothing to
accept: the first talk opens them. The prizes are the ones the stories always had. A save
already in the middle of one finds it at the right step.

| Quest | What it follows | It ends when |
| --- | --- | --- |
| Forest Creatures | the GS Ball, Celebi in Ilex Forest, then the Spiky-eared Pichu in Viridian Forest | you **catch** the Pichu |
| Sinjoh Tour | Meara, the Kimono Girls' sisters, Steven's dig, the Plates and Arceus | Steven greets you after Arceus |
| Alola Tour | the captain, Samson Oak's research on each isle, the Totems, the four guardians | you get the Egg on Ula'ula Isle |
| Baoba's Business | one exotic Pokémon from each area of the Fuchsia Safari Zone | he has seen all four |
| Bill's Grandpa | the five Pokémon he describes | he has seen all five |
</details>

<details><summary><b>I threw or sold the GS Ball in an older version. What now?</b></summary>

Win at the League again: another one appears in the underground of the Ruins of Alph,
where the first was. The Quest Book says so on the page of *Forest Creatures*. Since
2.0.6.PLUS.21 it is a Key Item: it cannot be thrown, sold or tossed any more.
</details>

<details><summary><b>How do I make the Spiky-eared Pichu appear?</b></summary>

Walk into Viridian Forest with **Celebi first in the party, following you, at full
HP**. The Pichu runs away twice or more before it is cornered. If you knock it out, it
comes back when you win at the League again.
</details>

<details><summary><b>Where are the flute and the strange souvenir?</b></summary>

The Azure Flute is on the second floor of Mt. Silver's cave. The strange souvenir is on
sale at the shop of Mt. Moon.
</details>

<details><summary><b>Where are the Plates I am missing?</b></summary>

Press **A** on **Sinjoh Tour**: it lists the sixteen Plates to win. Once Steven has asked
for your help at the Sinjoh Ruins, each missing one shows its place. A Plate counts from
the moment you win it, even if you sell it. Steven himself brings the last one, the
Stone Plate, so it is not on the list.
</details>

### The old Elite Four

<details><summary><b>Where do I find Lorelei, Agatha, Bruno and Lance?</b></summary>

After the 16th Badge, in any order. Each battle can be tried again if you lose.

| Quest | The keepsake | The battle | The Egg |
| --- | --- | --- | --- |
| Lorelei's Watch | **Blaine** has the Unmelting Ice: Cinnabar Island, or the Fighting Dojo if you invited him | **Seafoam Islands**, lower floor | shiny **Lapras** |
| The Nameless Grave | ask **Mr. Fuji** in the Soul House, then the **old man** outdoors in Lavender Town for the Grave Tag | **Soul House**, only in the **evening or at night** | shiny **Gastly** |
| The Hundredth Defeat | **Chuck** has the Worn Belt: Cianwood Gym, or the Fighting Dojo if you invited him | **Fighting Dojo** | shiny **Machop** |
| The First Scale | the **elder** in the Dragon's Den shrine has it | **Dragon's Den**, by the lake near the entrance | shiny **Dratini** |

They use the Pokémon they had in Red and Blue, Lv. 70-76, with modern moves and
held items. The TcloneR does not work on them. Bruno and Lance go back to the
League afterwards; their battles there do not change.
</details>

<details><summary><b>Can I miss an Egg? Does the randomizer change it?</b></summary>

No to both. With a full party the Egg goes to the PC; if the PC is full as well, it
is kept for you: make room and talk to them again. It is always shiny and always that
species. It counts for the *Egg Survey*.
</details>

### Deliveries

<details><summary><b>What do they ask for, and what do they give?</b></summary>

| Quest | Bring | Where to find it | Prize |
| --- | --- | --- | --- |
| The Famous Soup | 5 Tiny Mushrooms | wild **Paras** often hold one (Ilex Forest); the **Mahogany Town** shop sells them once Team Rocket is gone | Leaf Stone |
| A Sea of Milk | 6 Moomoo Milk | the farm on **Route 39**, once Miltank is well | 3 Exp. Candies M |
| Friends in the Woods | 3 Repels | the shop at **Mt. Moon**, or Goldenrod's Department Store | 5 Net Balls |
| The Moon Dance | 1 Poké Doll and 3 Lemonades | the shop on the same square | a **Cleffa**, Lv. 20 |
| Rebuilding Cinnabar | 7 Fresh Waters, then 6 Max Potions, then 5 Escape Ropes | shops and vending machines | a **shiny Slugma** Egg |

Cleffa is always a Cleffa and the Egg always a Slugma, even with the randomizer.

If the Bag (or the party and the PC) has no room for the prize, make some and talk
to them again.
</details>

<details><summary><b>Where did Blaine go?</b></summary>

He is back on Cinnabar Island once you have beaten Blue. If *Lorelei's Watch* is
open he talks about that first: talk to him again for the materials.

If you tell him no he leaves for the Fighting Dojo in Saffron City, but he is back on
the island the next time you get there. At the Dojo he asks you as well: say no to
go straight to the rematch.
</details>

### Show me a Pokémon

<details><summary><b>Which Pokémon do they want, and what do they give?</b></summary>

The Pokémon has to be in your party, and it stays yours. An Egg does not count.

| Quest | Show | Where to find it | Prize |
| --- | --- | --- | --- |
| The Delivery | Delibird | **Ice Path**, at night | an Egg of **Smoochum** |
| A New Contestant | Snubbull | Routes 34-35 and 5-8 | Pink Scarf |
| A Real Clefairy | Clefairy | Mt. Moon; Routes 3-4 at night | Moon Stone |
| Original Copy | Ditto | Routes 34-35 | Quick Powder |

With **random wild Pokémon**, any Pokémon of the same type is accepted: Ice for
Delibird, Fairy for Snubbull and Clefairy, Normal for Ditto. With the **One Type**
challenge a Pokémon of another type goes to the PC, so you may not be able to show the
right one: those quests stay open.
</details>

### Help Wanted

<details><summary><b>Why does the Fuchsia Pokémon Center not heal my Pokémon?</b></summary>

The nurse's Chansey is hurt. Bring her another one and the Center opens again, for
good. Chansey lives on **Routes 12-15**, and by day on **Route 47** in Johto.

- You **give it away**: it does not come back. Take back the item it holds first.
  If you have more than one with you, you choose which.
- She does not take the last Pokémon you have able to battle.
- The prize is a **Lucky Egg**.
- Until then, if you lose you wake up where you last used a Pokémon Center. A save
  whose last one was Fuchsia goes to Celadon City, or to Vermilion City if you have
  never been to Celadon. You can still Fly to Fuchsia.
- With **random wild Pokémon** any Normal-type will do, and you always pick which one.
- With the **One Type** challenge, if your type rules Chansey out the Center works as
  usual and there is no quest. The same with a **party limit of 1**.
</details>

### Shadow on the Tower and Flickering Lights

<details><summary><b>What do I have to do?</b></summary>

**Shadow on the Tower**: climb to the top of Sprout Tower **at night** and walk up to
the wall at the back. A **Gengar**, Lv. 25, attacks you. By day nothing happens.

**Flickering Lights**: in the Power Plant, walk to the southern end of the generator
room, east of the entrance. A **Manectric**, Lv. 55, runs at you: every stat of its
is one stage up and Electric Terrain lasts for the whole battle. Then go back to the
engineer.

You can catch both, and that is the prize. If you beat one instead, the quest is
done and it is gone. If you run or lose, it waits for you: go back.
</details>

### The Deadly Buzz and The Raging Bull

<details><summary><b>What do I have to do?</b></summary>

**The Deadly Buzz**: the boy in the National Park never stops running: stand in his way
and talk to him. Three **Beedrill** attack one after the other, Lv. 16, 17 and 19, and
you cannot heal between one battle and the next. The first two cannot be caught; the
third is an **alpha**, and it can. The prize is a **Poison Barb**. If you run or lose,
he goes back to running, and the next time you start again from the first.

**The Raging Bull**: say yes to the farmhand in the barn, then walk into the pasture.
An alpha **Tauros**, Lv. 30, charges as soon as you are close. Catch it or beat it,
then go back to the barn: the prize is **3 Moomoo Milk**. If you run or lose, it is back
the next time you come to Route 39.

- You can catch both alphas **with any number of Badges**, unlike those you meet around.
- The farm sells **Moomoo Milk** once its sick Miltank is well. After you beat **Jasmine** it
  has none, and the Miltank are in the barn, until you send the Tauros away: get your
  bottles for *A Sea of Milk* before that, or solve this one first.
- In a **Nuzlocke**, the first two Beedrill do not use up the National Park's encounter.
</details>

### Garbage Disposal

<details><summary><b>How does the night by the pond work?</b></summary>

- Say yes to the old man and it is night, whatever the time. A Team Rocket grunt comes
  along the road south of the pond and throws a sack into it every few seconds.
- Cross the pond with **Surf** and talk to him: he battles you with a Weezing, a Golbat
  (Lv. 56) and a Muk (Lv. 57). He is not one of the fifteen of *Rocket Infiltrators*.
- If you lose, or leave the city, the real time is back: ask the old man to wait again.
- The prize is a **Black Sludge**. The Grimer and the Muk stay in the pond.
</details>

### The Cat Burglars

<details><summary><b>Who was robbed, and where are the thieves?</b></summary>

1. Talk to the **woman** in the same house, to the **old lady** with the Kangaskhan and to
   the **Hiker** who asks about Kanto's Badges, in any order. The quest book keeps what they said.
2. The thieves ran south. On **Route 5**, by the entrance of the Underground Path, a Meowth
   with something shiny in its mouth sees you and runs in.
3. Halfway through the **Underground Path** there are two battles in a row, Lv. 57-58 and
   Lv. 58-60. If you lose the second one, the first thief does not battle you again.
4. **Pick up the loot**: it stays there until you do. Then take it back to the man.

The prize is a **Big Nugget**. Visit the house again later.
</details>

### Mourning Marowak

<details><summary><b>Why is the Marowak silent, and what do I choose?</b></summary>

1. It keeps looking toward the **Radio Tower**: talk to the director, on the ground floor. If
   he still owes you the radio upgrade, he gives you that first. You get the **Green Box**.
2. Take it to **Mr. Fuji**, in the Soul House, and listen to his story.
3. Go back to the house and talk to the **Marowak**.
4. The bone can stay with the Marowak or go back to the Soul House. The scene that follows
   changes, the prize does not: a **Thick Club**.
</details>

### Hot Tracks

<details><summary><b>Where are the Fire-type Pokémon going?</b></summary>

1. From the Pokémon Center take the stairs up the volcano: a Slugma goes by. Follow it
   through the grass on the east side, up to the edge of the crater. There is only one path.
2. A **Magmar** (Lv. 52) guards what they have gathered around. Beat it: no Ball
   works on it. If you run away or lose, go back up: it is still there. In a **Nuzlocke** it
   does not use up the encounter of the island.
3. Tell the Trainer at the Pokémon Center.

The prize is a **Heat Rock**.
</details>

### Blue Tea

<details><summary><b>Where is Blue, and what does Daisy give me?</b></summary>

1. Daisy gives you the **Tea**. Until you have talked to Blue with fifteen Badges he is on
   **Cinnabar Island**, in front of the volcano; from then on, in the **Viridian City Gym**.
2. Give him the tea: there is no battle, and when you can challenge him does not change.
3. Take his message back to Daisy.

From then on Daisy **grooms a Pokémon whenever you like**, not once a day: it makes them
more friendly.
</details>

### Living Fossils

<details><summary><b>Where are the five fossils?</b></summary>

| Pokémon | Fossil | Where |
| --- | --- | --- |
| Omanyte | Helix Fossil | **Ruins of Alph**, a puzzle |
| Kabuto | Dome Fossil | **Ruins of Alph**, a puzzle |
| Aerodactyl | Old Amber | **Ruins of Alph**, a puzzle |
| Lileep | Root Fossil | **Pewter City Museum**, on the counter |
| Anorith | Claw Fossil | **Pewter City Museum**, on the counter |

The Museum revives them. Bring them in your party, all together or a few at a time:
the quest book keeps the list of those he has seen. **Evolved ones count**, and you keep
them all. The prize is an **Ability Patch**.

If fossils revive as **random Pokémon**, one that is Water, Water, Flying, Grass or Bug
type is needed for each of the five, in that order. With the **One Type** challenge you
may not be able to finish it.
</details>

### From Zero to 68

<details><summary><b>Which Pokémon will do?</b></summary>

One you **met at Lv. 10 or lower** (see its summary) that is now at **Lv. 68 or higher**.
Those hatched from an Egg count, and so does your starter. You keep it. The prize is a
**Gold Bottle Cap**.
</details>

### A Shadow in the Fog

<details><summary><b>What happens on the cape?</b></summary>

It is always night there, whatever the time, and you do not move until the battle: an
**alpha Dragonite at Lv. 65** (more with level scaling), which can be caught with any number of
Badges. Only **catching it** ends the quest. If you beat it, run or lose, talk to Bill's grandpa
again: he takes you back as many times as you like, without telling the whole story.

With **random fixed Pokémon**, the one you fight is another species.
</details>

### A Shining Memory, Stubborn Magikarp, A Mighty Flash, Contest Star

<details><summary><b>Which Pokémon will do, and what do they give?</b></summary>

The Pokémon has to be in your party, and it stays yours. An Egg does not count.

| Quest | Show | Prize |
| --- | --- | --- |
| A Shining Memory | any **shiny you caught**, but no Gyarados | Bottle Cap |
| Stubborn Magikarp | a **Magikarp at Lv. 50** or higher | Leftovers |
| A Mighty Flash | an **Ampharos you raised**: hatched, met below Lv. 30, or caught as a Mareep or a Flaaffy on Routes 31, 32 and 43 at any level | Magnet |
| Contest Star | a Pokémon with a **ribbon won in a Contest**, any category and rank | the scarf of the category where it went furthest: Red (Cool), Blue (Beauty), Pink (Cute), Green (Smart), Yellow (Tough) |

For *A Shining Memory*, shinies from an Egg, a trade or one of the gifts that are always
shiny (your starter, the prizes of Cody, Cara and the TcloneR's scientists) are refused.
A Pokémon you caught and then made shiny with a Shiny Genome is fine. Mareep live on Routes 31 and 32.

With **random wild Pokémon**, any Water type will do for Magikarp and any Electric type
for Ampharos, with the same levels. With the **One Type** challenge you may not be able to
have the right one in the party: those two quests stay open.
</details>

### Rocket Infiltrators

<details><summary><b>What is Looker's mission?</b></summary>

After you become the Champion, Looker finds you in **Lavender Town**: a report
speaks of about fifty Team Rocket agents slipped into Kanto, dressed as
ordinary people. Looker hunts most of them himself; fifteen are yours, and the
last of the fifty is the fifteenth you beat. After each one he tells you how
many are left, and the quest book keeps the count. The
quest book shows the town or route of each one as a clue, before you unmask
it. Talk to a grunt: still in disguise, it says something about the place that
is not quite right, then it unmasks and challenges you. After you win, Looker
appears next to you, takes the grunt away with his Abra's Teleport, and that
grunt does not come back. Their Pokémon cannot be caught with the TcloneR.

Looker pays a prize after the 5th, 10th and 15th grunt: 2 Nuggets, 3 Nuggets
and 2 Big Nuggets. If your Bag is full, he keeps it: the next grunt, or
Looker in Lavender Town, gives it to you.
</details>

### Ninja School

<details><summary><b>What does Janine's student want?</b></summary>

Start **5 battles** by walking into a wild Pokémon that **has not noticed
you** (creep with **B**). A Pokémon that runs into you does not count. Prize: a **Focus Sash**.
</details>

### Safari Challenge

<details><summary><b>What does the Safari Zone warden want?</b></summary>

One Pokémon from each of four areas of the Safari Zone, caught in that
area: **Beldum** (beach), **Castform** (brush), **Bagon** (cave), **Absol**
(mountain). An Absol from the brush does not count. Prize: a **Gold Bottle
Cap**.
</details>

### Hyper Training

<details><summary><b>How do I get Hyper Training?</b></summary>

Show a **Lv. 100** Pokémon to the black belt outside the Saffron Fighting
Dojo: he gives you a **Gold Bottle Cap**, then does Hyper Training (the IV
becomes 31):

- **free the first time** on every stat;
- then a **Bottle Cap** for one stat, a **Gold Bottle Cap** for all of them.

He works only with the challenge menu's `PLAYER IVs` on normal.
</details>

<details><summary><b>What is the IV and EV editor?</b></summary>

After the Gold Bottle Cap the quest stays open: pay the black belt
**100,000 once** and he edits the **IVs and EVs** of any Pokémon of yours,
free, for good (EV caps 252 per stat and 510 in total, IV 31). Paying **ends
the Hyper Training** (the editor does more), and the Bottle Caps become
sellable junk (10,000 each, 30,000 for the Gold ones).

With `PLAYER IVs` on (not normal) he skips the Lv. 100 step, asks for the
100,000 at once and edits **EVs only**. Put the option back to normal after
paying and show him a **Lv. 100** Pokémon once to unlock the IVs too.
With `PLAYER EVs` on NO the EVs stay locked in the editor too, until you beat
Red.
</details>

---

## Riding Pokémon

<details><summary><b>How do I ride a Pokémon, and which one do I get?</b></summary>

Use the **RIDE CAPSULE** from the Key Items pocket of the Bag (or register it
to **SELECT**, which holds up to four items, so it can share the button with the Bike:
hold SELECT, choose with the D-pad and let go). There is no menu: you get on the **first Pokémon of your party
that can be ridden**, in party order. Within the same play session the Capsule
remembers your last mount and tries it first; after loading a save it starts
again from the top of the party. So the simplest way to choose is to put your
favourite mount first.

While riding, **L** and **R** switch to the previous or next rideable Pokémon
of the party (so on the map they do not throw Balls or open the Ball panel).
Use the Capsule again to get off.

Not every Pokémon can carry you: only species big enough (Arcanine, Rapidash,
Onix, Lapras, Pidgeot… but not Pidgey or Pikachu). Eggs and fainted Pokémon
are skipped. If your mount faints in a battle, back on the map you are moved
to the next Pokémon that can carry you (on water, once you reach land). A
faster Pokémon (higher base Speed) moves faster.

A big Pokémon can hide you: when it faces you (Steelix, Snorlax, Charizard,
Pidgeot…), your rider is drawn behind it. That is intended.

</details>

<details><summary><b>Where do I get the RIDE CAPSULE? (spoiler)</b></summary>

In **Viridian City**, once you reach Kanto. Samson Oak and his aide are
passing through on their way back to Alola: walk into town from Route 1, 2 or
22 and they come to meet you (not if you fly in or leave a building: walk out
of town and back). If your Key Items pocket is full they move on, and you meet
them again the next time you walk into town.

</details>

<details><summary><b>What do Kanto badges unlock?</b></summary>

Counted badges, in any order, for the Pokémon that can do it:

| Kanto badges | Your mount can |
| --- | --- |
| 2 | jump up ledges, not only down |
| 4 | swim: enter and leave water like with Surf, and climb waterfalls (not Dive). The Pokémon walking behind you must know Waterfall, and you need the eighth badge as on foot. Whirlpools do not work from the saddle |
| 8 | fly over the map you are on: **B** to take off and to land |

Flying passes over ledges, water and the wild Pokémon you see on the map
(no battle), and trainers do not spot you. People, Snorlax, boulders and
trees still block you. It is not the move Fly: you stay on the same map.

</details>

<details><summary><b>Why did I get off?</b></summary>

You go back on foot when you go through a door or any other warp, when you
stop on ice, and when you use a field move with its pose (Strength's push is
fine, Cut on grass makes you get off; on water or in the air a field move
leaves you on your mount), and when your mount faints and no other Pokémon in
the party can carry you. The Capsule works only where a Bike would, and not
on the Cycling Road or on rails. On land you can switch straight from the
saddle to the Bike and back; on water or in the air the Bike cannot be used.

</details>

---

## Formulas

<details><summary><b>How are catch odds worked out normally?</b></summary>

With **ARCEUS FORMULAS off**, a Ball thrown on the map uses the same formula
as a Ball thrown in battle (the one of the modern games), on a Pokémon at
full HP and with no status, and **doubled** if the Pokémon has not noticed
you. In battle, nothing changes from Heart & Soul.
</details>

<details><summary><b>How does a Ball thrown on the map work with ARCEUS FORMULAS?</b></summary>

As in Legends: Arceus. **Only for Balls thrown on the map**: in battle the
usual formula stays.

```
a = 0.75 × rate  +  30 × rank  +  bonus           (a is at most 255)
chance of catching ≈ a / 255                      (0 or less: impossible)

rate  = 135 for every species, its own catch rate for legendaries and mythicals
rank  = your rank − the Pokémon's rank + 1, between −5 and 0
        your rank      = Johto badges, + 1 as Johto Champion
        Pokémon's rank = (level − 1) / 10 + 1, + 4 for an alpha, at most 10
bonus = 10 × Ball × 2 if it has not noticed you × 1.75 if hit from behind
Ball  = Poké 0.75, Great 1.5, Ultra 2.25; the other Balls their usual
        bonus × 0.75
```

On the map the Pokémon is at full HP: that is where the 10 comes from (in
Arceus it grows as the HP drop, up to 30). Examples, Poké Ball, unseen:

| Pokémon | Your badges | a | Chance |
| --- | --- | --- | --- |
| Lv. 5, from the front | 0 | 101 + 0 + 15 = 116 | ~45% |
| Lv. 5, from behind | 0 | 101 + 0 + 26 = 127 | ~50% |
| Lv. 35, from the front | 2 | 101 − 30 + 15 = 86 | ~34% |
| Lv. 20 alpha, from the front | 2 | 101 − 90 + 15 = 26 | ~10% |

So keep your badges in step with the Pokémon you hunt, and aim at their back.
</details>

<details><summary><b>How are stats worked out with ARCEUS FORMULAS?</b></summary>

As in Legends: Arceus, computed as the game does (the same results as
PKHeX):

```
HP    = (level / 100 + 1) × base + level        + effort bonus
other = (level / 50 + 1) × base / 1.5 × nature  + effort bonus
effort bonus = round((√base × M + level) / 2.5)
```

| Effort level | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| M | 0 | 2 | 3 | 4 | 7 | 8 | 9 | 14 | 15 | 16 | 25 |

There are no effort levels in the save: they come from the **IVs** (20 or
more: 1, 26 or more: 2, 31: 3) **plus the EVs** (EV × 7 / 252), up to 10. The
top level needs both a 31 IV and 252 EVs. Hyper Training counts as IV 31.

Switching the option recalculates your team at once (a hurt Pokémon stays
hurt in proportion); Pokémon in the PC and the Day Care follow when they
come out.
</details>

<details><summary><b>How is damage worked out with ARCEUS FORMULAS?</b></summary>

```
damage = ((100 + Attack + 15 × level) × Power / (Defense + 50)) / 5
```

then the usual modifiers (spread moves, weather, critical hits ×2, random
roll), with these changes:

- **same-type bonus ×1.25** (Adaptability ×1.5);
- **double weakness ×2.5**, **double resistance ×0.4** (×4 and ×0.25
  before), only in the damage: the "super effective" messages do not change;
- stat stages, abilities and items still **multiply** the damage as in the
  classic games (+2 Attack = twice the damage).

Fights end faster than with the classic formula: an even-level STAB move of
80 Power takes 2-3 hits when neutral, 1-2 when super effective.
</details>

<details><summary><b>What else changes with ARCEUS FORMULAS?</b></summary>

- **Potions** heal as in Arceus: Potion 60, Super Potion 100, Hyper Potion
  150 HP (Max Potion still heals fully; drinks and Berries do not change).
- **Wild Pokémon hit softer early on**: ×0.6 of the damage with no Johto
  badge, ×0.75 with one, ×0.9 with two, full from the third. Trainers never.
</details>

<details><summary><b>How does LEVEL SCALING work?</b></summary>

It follows your team's **average level**, leaving out Pokémon 7 or more
levels below your strongest.

- **Trainers**: their ace one level above that average, never below the
  level Heart & Soul gives them, with plain level evolutions applied. Prize
  money on the real level, plus 1% for every 5 levels of the level cap.
- **Wild Pokémon**: 2-4 levels below the average, never below the area's own
  level, never more than 15 above it and never above the level cap. Alphas
  are 10 levels above that.
- **Scripted battles** (the red Gyarados, Snorlax…) at the level cap;
  legendaries keep their level.
</details>

<details><summary><b>Where are the level caps?</b></summary>

The caps of Heart & Soul's challenge menu, by Johto badges:

| Johto badges | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| NORMAL | 11 | 16 | 21 | 25 | 31 | 36 | 38 | 45 | 56 |
| HARD | 8 | 15 | 20 | 23 | 29 | 33 | 37 | 42 | 54 |

70 after the Johto Pokémon League, no cap after Kanto's. The level scaling
and the alphas use the NORMAL row even when LEVEL CAP is off.
</details>

<details><summary><b>What does frostbite do?</b></summary>

It replaces freezing, as in Legends: Arceus: no more turns lost, but the
Pokémon deals **half damage with special moves** and loses **1/8 of its
HP** every turn.
</details>

---

## Interface colors

<details><summary><b>How do I get the Gold, Silver or Crystal look?</b></summary>

In the options, general tab, **COLOR** (right after DARK UI): DEFAULT, GOLD,
SILVER or CRYSTAL. DARK UI picks the light or the dark version of each,
DEFAULT included. It colors the dialogs, menus, battle boxes, bag, shop, party,
summary, move relearner, IV/EV editor, Pokédex, DexNav, quest book, options,
main menu, name keyboard, PC boxes, Pokégear, maps, Trainer Card, Voltorb Flip, wall
clock and the sign with the name of a place.
</details>

<details><summary><b>Why do some colors never change?</b></summary>

The ones that carry information stay: HP and EXP bars, types, gender, icons,
sprites, the box wallpapers, the maps themselves, and the ring around your picture
on the Trainer Card, which is the card's rank. The bag, the shop and the battle
have the slanted look with any FRAME.
</details>

<details><summary><b>Why does my FRAME look the same with a theme?</b></summary>

Only FRAME TYPE 1, TYPE 21 (a double-line nod to Game Boy Color Gold and
Silver) and TYPE 22 (the slanted look of the START menu) take the theme; the
last two also change the dialog box. TYPE 2-20 keep their colors; only their
inside follows the theme. New games start with TYPE 22; an older save keeps the
frame it had.
</details>

---

## Item wheel

<details><summary><b>How do I put items on SELECT and use them?</b></summary>

SELECT holds up to **four items**, one per direction. In the Bag choose
**REGISTER** on an item and press the direction you want; what was there is
replaced. **DESELECT** takes an item off. The **SEL** badge next to an item shows
its direction.

- **Hold SELECT**: the wheel opens around you. Choose with the D-pad and **let
  go** to use the item; **B** closes the wheel. Letting go before choosing uses
  nothing, so you can open it just to look.
- **Tap SELECT**: the last item used, the one with the red badge.
</details>

<details><summary><b>I had two items on SELECT. Where are they?</b></summary>

Both are on the wheel: the one you used with a tap is **up**, the one you used
by holding SELECT is **right**. A tap still uses the first.
</details>

<details><summary><b>Why does the wheel not open, or show an empty ball?</b></summary>

An **empty ball** is a direction with nothing on it, or with an item you no
longer have in the Bag. The wheel does **not open** during a DexNav search,
while your Pokémon is fighting on the map, or where registered items cannot be
used. It does open on the Bike, on a mount and while surfing.
</details>

---

## Dynamic weather

<details><summary><b>What does DYNAMIC WEATHER do?</b></summary>

It is in the options, overworld tab, and starts **OFF**: every place then has
the weather Heart & Soul gave it. **ON**, the towns and routes of Johto and Kanto
get a climate, and the sky changes with the place and the hour: clear, drifting
cloud shadows, overcast, fog, rain, thunderstorm, harsh sun (rare, only from
10:00 to 18:00) and snow (only in the mountains). Never sandstorms or ash.
Neighbouring places share the same sky: if one is stormy, the next is likely wet too.
</details>

<details><summary><b>When does the weather change?</b></summary>

The day has six parts, starting at **6:00, 10:00, 14:00, 18:00, 22:00 and 2:00**.
Each new part may or may not bring a change: the same weather usually lasts from
4 to 16 hours. You see the new one when you **move to another map**, never while
you stand still. Saving and loading, or going out and in again
in the same part of the day, does not change it. If you turn the option off, the sky clears at once.
</details>

<details><summary><b>Where does it rain, and where does it snow?</b></summary>

Roughly how often you find each weather over a year (harsh sun, always under 3%, is
left out):

| Places | Clear or cloudy | Fog | Rain or storm | Snow |
| --- | --- | --- | --- | --- |
| Pallet, Viridian, Saffron, Celadon | 81% | 2% | 14% | |
| Violet, Goldenrod, National Park, Pewter, Cerulean | 73% | 4% | 23% | |
| New Bark, Cherrygrove, Olivine, Cianwood, Vermilion, Fuchsia, Cinnabar | 73% | 5% | 21% | |
| Sea routes (19-21, 41) | 69% | 4% | 26% | |
| Route 25 | 77% | never | 21% | |
| Ecruteak, Routes 2 and 36-38 | 65% | 8% | 26% | |
| Azalea, Route 33 | 61% | 8% | 31% | |
| Lavender, Ruins of Alph | 63% | 20% | 16% | |
| Mahogany, Lake of Rage, Mt. Moon, Indigo Plateau | 74% | 7% | 17% | |
| Blackthorn, Routes 28 and 44 | 68% | 8% | 12% | 11% |
| The foot of Mt. Silver | 54% | 9% | 4% | 33% |

The other routes are like the towns around them.
</details>

<details><summary><b>What does it change in battle?</b></summary>

Battles on the map's grass or water, and with Trainers outdoors, start with the
weather you see:

- **rain** and **thunderstorm**: rain;
- **harsh sun**: harsh sunlight;
- **snow**: snow (Defense up for Ice types, no damage), not hail;
- **clear, clouds, overcast, fog**: nothing.

It lasts the whole battle unless a move or an Ability replaces it. This is how
Heart & Soul already treats places with their own weather; the option only makes
it happen in more of them. `FAST WEATHER` skips the message every turn.
</details>

<details><summary><b>Does it matter outside battle?</b></summary>

A **Castform** that follows you takes the form of the weather. **Evolutions**: the
only one that looks at the weather is Sliggoo's (rain or fog), and you will not
find it in the wild here.
</details>

<details><summary><b>Why does some place always have the same weather?</b></summary>

Because its weather belongs to the place or to the story, and the option leaves
those alone:

- **Route 17** always rains; **Ilex Forest** and **Viridian Forest** are always in the
  shade; it always snows on the **snowfield and the summit of Mt. Silver**.
- **Olivine City, Route 40, Route 41 and Cianwood City** stay in the rain until
  you have brought the medicine to Ampharos at the Lighthouse. After that they
  follow the option.
- **Lake of Rage** is stormy at **high tide** and follows the option at low tide.
- **Route 41** is stormy again at one point of Lugia's story.
- During *A Shadow in the Fog* the fog on **Route 25** is part of the quest.
- Event islands, Alola, Sinjoh, houses and caves have no climate.
</details>

---

## Battles

<details><summary><b>What does FAST INTRO skip?</b></summary>

Only the **slide at the start of the battle**, the part after the screen has
already turned into the battle:

- **OFF**: the scenery slides in, the wild Pokémon (darkened) or the opposing
  trainer comes in from the left and you from the right, about **2 seconds**
  (2 pixels a frame across the whole screen); the "You encountered a wild..."
  or "You are challenged by..." text waits for it.
- **ON**: everyone is already in place and the battle scene opens from a line
  in the middle of the screen, about **0.7 seconds**; the text starts at once.

It does **not** skip the **transition from the map** (the Poké Ball, the
stripes or the other wipes that cover the screen before the battle): that is
**FAST TRANSITION**, below. Nor the battle texts: FAST BATTLES and BATTLE SPEED
are the options for those. Link battles always slide.
</details>

<details><summary><b>What does FAST TRANSITION change?</b></summary>

With it **ON** the grey flashes and the wipe from the map to the battle become a
short fade to black, for wild Pokémon and ordinary Trainers. Gym Leaders, the
Elite Four, the Champion, your rival and the Battle Frontier keep their own
transition. With FAST INTRO on too, a battle starts as fast as it can.
</details>
