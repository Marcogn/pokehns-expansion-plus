<p align="center"><img src="HnS_Plus_Logo.png" alt="Heart and Soul Plus" width="640"></p>

<p align="center">
  <b>Johto and Kanto on the GBA, with wild Pokémon you can see and catch on the map, a quest book, a darker or golden interface and a lot of small comforts.</b><br>
  <a href="https://github.com/Marcogn/pokehns-expansion-plus/releases/latest"><b>Download the latest patch</b></a> ·
  <a href="docs/plus/AT_A_GLANCE.md"><b>At a glance</b></a> ·
  <a href="CHANGELOG.md">What changed</a> ·
  <a href="docs/plus/FAQ.md"><b>FAQ</b></a> ·
  <a href="#options">Options</a> ·
  <a href="#credits">Credits</a>
</p>

<p align="center">
  <img src="docs/screenshots/title.png" width="260" alt="Title screen with the PLUS pill and the version">
  <img src="docs/screenshots/overworld.png" width="260" alt="Wild Pokémon in the grass of Route 30, with a following Typhlosion">
  <img src="docs/screenshots/catch.png" width="260" alt="A Weedle caught with a Ball thrown on the map">
  <br>
  <img src="docs/screenshots/strip_menu.png" width="260" alt="The pause menu strip">
  <img src="docs/screenshots/quest_book.png" width="260" alt="The quest book, on the Gyms of The Journey">
  <img src="docs/screenshots/battle_dark.png" width="260" alt="A wild battle with the dark UI">
  <br>
  <img src="docs/screenshots/party_swsh.png" width="260" alt="The Sword/Shield-style party menu, dark">
  <img src="docs/screenshots/bag.png" width="260" alt="The bag, dark">
  <img src="docs/screenshots/options.png" width="260" alt="The OVERWORLD tab of the options, on DYNAMIC WEATHER">
  <br>
  <img src="docs/screenshots/color_gold_dark.png" width="260" alt="A battle with COLOR on GOLD and the dark UI">
  <img src="docs/screenshots/color_silver_light.png" width="260" alt="The Black and White style summary with COLOR on SILVER, light">
  <img src="docs/screenshots/color_crystal_dark.png" width="260" alt="The party menu with COLOR on CRYSTAL and the dark UI">
  <br>
  <img src="docs/screenshots/item_wheel.png" width="260" alt="The item wheel, open around the player">
  <img src="docs/screenshots/weather_rain.png" width="260" alt="Rain in Azalea Town with DYNAMIC WEATHER">
  <img src="docs/screenshots/weather_snow.png" width="260" alt="Snow in Blackthorn City with DYNAMIC WEATHER">
  <br>
  <img src="docs/screenshots/map_battle.png" width="260" alt="Typhlosion fighting a wild Caterpie on the map of Route 30">
  <img src="docs/screenshots/shop.png" width="260" alt="The shop with the special Balls, dark">
  <img src="docs/screenshots/stat_editor.png" width="260" alt="The IV and EV editor in four color themes">
  <br>
  <img src="docs/screenshots/dexnav.png" width="260" alt="The DexNav on Route 32 with COLOR on GOLD, light">
  <img src="docs/screenshots/pokedex.png" width="260" alt="Typhlosion's Pokédex entry, dark">
  <img src="docs/screenshots/dialogue.png" width="260" alt="The save window with FRAME TYPE 22 and the choices as strips">
  <br>
  <img src="docs/screenshots/place_sign.png" width="260" alt="The sign with the name of a place, on Violet City">
  <img src="docs/screenshots/pc_box.png" width="260" alt="A PC box with Dragonite chosen, dark">
  <img src="docs/screenshots/map_crystal.png" width="260" alt="The Pokégear map with COLOR on CRYSTAL and the dark UI">
</p>

**Heart and Soul Plus** is an unofficial fan game built on
[**Pokémon Heart & Soul 2.0.6**](https://github.com/PokemonHnS-Development/pokehns-expansion),
the GBA remake of Gold, Silver and Crystal and demake of HeartGold and
SoulSilver. The whole of Heart & Soul is still there: Johto, Kanto, Gen 1-3
Pokémon with their later evolutions, following Pokémon, day and night, HGSS
music, the challenge modes. On top of it, the **+** makes the game easier to live in (speed-ups, fast HMs,
sorting and searching the PC, a pause menu with shortcuts, name plates), better
to look at (new battle backgrounds, a dark theme, Gold, Silver and Crystal
colors), kinder on the hard parts (level scaling, easy catching, a Candy Jar)
and bigger: wild Pokémon you can see and catch on the map, alphas, a quest book
and fifty-six side quests. It draws on the work of many projects, among them
[**Soulgold**](https://eemeliri.github.io/soulgold/), credited
[below](#credits). The one-page tour is [At a glance](docs/plus/AT_A_GLANCE.md).

Nothing of Heart & Soul was removed, and **a save from Heart & Soul 2.0.6
keeps working**: new data is only ever added at the end of the save.

---

## How to play

1. Get a clean **Pokémon Emerald (USA)** ROM. Its SHA-1 must be
   `f3ae088181bf583e55daf962a92bb46f4f1d07b7`: the patch works on that exact
   file only.
2. Download the `.bps` patch from the
   [latest release](https://github.com/Marcogn/pokehns-expansion-plus/releases/latest).
3. Apply it with a BPS patcher such as
   [Rom Patcher JS](https://www.marcrobledo.com/RomPatcher.js/) (in the
   browser) or [Flips](https://github.com/Alcaro/Flips). You get a 32 MB ROM.

**Coming from Heart & Soul?** Rename your save to match the new ROM (for
example `pokehns_plus.sav` next to `pokehns_plus.gba`). The title screen reads
**HEART & SOUL** with a gold **PLUS** under it and the version under PRESS START, and the save window
shows it too: quote it when you report a bug.

---

## What's new

### Exploring

- **Wild Pokémon on the map.** Up to three roam the grass, two on water, in
  caves and indoors, and they stop random battles there. Each species family
  has a temperament: some wander, some watch you, some come closer, chase you,
  run away or vanish. They hear you run or cycle from 5 tiles and walk from 2,
  and see you only in front of them, never through trees or walls. Shiny ones
  sparkle. Fishing, Rock Smash, Headbutt, Sweet Scent and the DexNav work as
  before.
- **Throw Balls from the map.** **R** throws the selected Ball at the wild
  Pokémon in front of you, with a real throw: if it holds, the Pokémon is yours
  without a battle. **L + Left/Right** picks the Ball. Catch it before it notices you and the odds
  double: with `AUTORUN` on, hold **B** to creep.
- **Your Pokémon fights on the map.** Tap **L**, then **R**: the Pokémon that
  follows you runs at the wild one, fights it with no battle screen and comes back
  with a third of the usual Exp., or with half of its HP gone. If another wild
  Pokémon joins in, it becomes a double battle. Rules and risks:
  [FAQ](docs/plus/FAQ.md#catching-on-the-map).
- **Alpha Pokémon** (with OVERWORLD CATCH on): now and then a wild Pokémon
  comes out half again as large, 10 levels higher and always aggressive. It
  starts battles with its stats raised, like a totem, and can only be caught
  up to a level that grows with your badges, so early on running is wise.
  Caught, it stays an alpha: Hidden Ability, a move its species does not
  learn by level, a red α in the summary and in the PC, and a bigger follower. Which Pokémon can be
  an alpha on each route: [FAQ](docs/plus/FAQ.md#alpha-pokémon).
- **DexNav**, from the pause menu: in its Enhanced mode the search always finds
  a spot and the Pokémon stays put, and the list shows every species in the
  area, seen or not.
- **Overworld speed-up** up to 4x (cutscenes stay at normal speed) and
  **Fast HMs**: no prompt, no message, no pose.
- **Riding Pokémon**: with the RIDE CAPSULE you mount a Pokémon of your party
  and go faster, the faster the higher its base Speed; **L**/**R** switch
  mount, and Kanto badges unlock ledges, water and flight. Details:
  [FAQ](docs/plus/FAQ.md#riding-pokémon).
- **Dynamic weather** (optional): each town and route of Johto and Kanto has its
  climate, and the sky changes with the hour: clouds, fog, rain, storms, a rare
  harsh sun, snow in the mountains. It counts in battle too. Where and when:
  [FAQ](docs/plus/FAQ.md#dynamic-weather).
- **Item descriptions**: every item you find or receive shows its icon and
  what it does at the top of the screen.
- **Pokémon Centers at night** play the Diamond and Pearl night theme.

### Battling

- **Battle speed-up** up to 3x, animations kept intact.
- **New battle backgrounds**: painted scenes for grass, beach, sea, lake,
  mountain, path, snow, underwater and every kind of cave, with their own night
  (and, on beach and path, sunset) versions, platforms that match the ground,
  and a real gym for Gym Leaders, the Elite Four, the Champion and the Battle
  Tower. `BATTLE TERRAIN` brings the old ones back.
- **One message for several stats**: "Gyarados's ATTACK and SPEED rose!"
  instead of one line per stat, alphas and totems included.
- **Fast weather** (optional): no weather message every turn while it lasts.
- **Fast transition** (optional): a short fade instead of the wipes from the map
  to the battle.
- **Types shown in battle**, with Soulgold's icons.
- **Shiny healthbox**: a shiny Pokémon's box is gold, bronze under the dark
  theme, and ruby with COLOR on Gold.
- **Frostbite replaces freezing**, as in Legends: Arceus: no more turns lost
  to a freeze, but half damage on special moves and 1/8 HP lost every turn.
- **Legends: Arceus formulas** (optional): stats, damage and the odds of a
  Ball thrown on the map as in Arceus.
- **Level scaling** (optional): Trainers and wild Pokémon follow your team's
  level, never below what Heart & Soul gives them.
- **Battle music theme**: Johto, Kanto, FRLG, RSE, DPPt or random for wild,
  Trainer, Gym Leader and Elite Four battles.

### Menus

- **Pause menu strip**: Start opens a band of icons over the map (Pokédex,
  DexNav, Party, Bag, Quests, Options) with the day and time; **Start**
  saves, **L** opens the Trainer Card, **R** the Pokégear, **Select** moves
  an icon.
- **Item wheel**: up to four items on SELECT. Hold it, choose with the D-pad and
  let go; a tap uses the last one again.
- **Quest book**: what to do next and where, for the main story (*The
  Journey*, with the sixteen Gyms) and the side quests below, with a picture
  for each; START sorts it A-Z or in story order. A banner tells you when a quest is added to it.
- **One look for the menus**: options, quest book, DexNav, bag, shop, party,
  Pokédex, main menu and name keyboard share the slanted bands of the pause menu,
  light or dark. The summary and the move relearner are in the style of **Black
  and White**.
- **Dark UI**: a dark theme for battle, the bag, the summary, the party
  screen, and every message and menu outside battle.
- **Interface colors**: COLOR gives the whole interface the colors of Gold,
  Silver or Crystal, light or dark as DARK UI says (DEFAULT is grey and red
  in the menus and keeps Heart & Soul's colors elsewhere); with Gold a shiny's health box is ruby. **FRAME TYPE 21** is a
  double line in the style of the Game Boy Color games; **TYPE 22**, the default of
  a new game, has the slanted look of the START menu, with choices as strips on the map.
- **Name plates**: the name of whoever speaks above the message box, for
  passers-by (by role), named characters and Trainers, with a color per
  Trainer class.
- **Sword/Shield-style party menu**, or the classic one.
- **PC boxes**: sort a box or all of them by Pokédex number or name, and
  search for a species across every box.
- **Move relearner from the summary** (Start on the moves page), with every
  category (level up, TM, paid egg and tutor moves) one left/right away,
  type and contest icons and the contest data on SELECT, and the
  **Pokédex from the party menu**.

### Side quests

Fifty-one side quests written for this fork, and five stories of Heart & Soul that
now have their page in the book. A red **!** bubble over a
character means a quest to take on; a blue one, a prize waiting for you. The
quest book keeps track of where each one stands. What follows says what kind
of quest each is, not who gives it, where or what it pays.

- **The TcloneR**: an original story, told in six meetings along Team
  Rocket's plot, about a device that clones a Trainer's Pokémon in battle.
- **Red's Path**: once a Kanto Gym is beaten, replay that battle as Red did,
  with his team of the time.
- **Throw Master** and **Ninja School**: tests of catching and battling wild
  Pokémon before they notice you.
- **Eevee in the Sun**, **Oak's Starters**: two small stories that follow
  Red's Path.
- **Hyper Training**: for a Pokémon that reached Lv. 100; then, for 100,000,
  the black belt's **IV and EV editor**.
- **The Johto Pokédex**, **Type Collector**, **Kurt's Balls**, **Unown
  Report**, **Egg Survey**, **Safari Challenge**, **Catch'em all**
  (Johto, then Kanto): collections, each with prizes along the way.
- **The Strongest in Johto** and **in Kanto**: every Trainer of every route,
  a challenge per region.
- **Alpha Hunter**: catch alpha Pokémon, with prizes at 1, 5, 10 and 30.
- **Legends & Mysteries**: every legendary and mythical Pokémon to catch; the
  Champion learns where they are.
- **Forest Creatures**, **Sinjoh Tour**, **Alola Tour**, **Baoba's Business**, **Bill's
  Grandpa**: Heart & Soul's own stories, followed step by step. They open at the first talk.
- **Dojo Leaders**: find the sixteen Gym Leaders and invite them for a rematch.
- **Lorelei's Watch**, **The Nameless Grave**, **The Hundredth Defeat**, **The
  First Scale**: what became of the first Elite Four, told by those who knew them.
- **The Famous Soup**, **A Sea of Milk**, **Friends in the Woods**: somebody needs
  something, and you can bring it. **Rebuilding Cinnabar** takes three rounds.
- **The Moon Dance**: help Amy, and watch the Clefairy dance at Mt. Moon.
- **A New Contestant**, **A Real Clefairy**, **Original Copy**, **The Delivery**:
  somebody dreams of seeing a Pokémon. Show them one.
- **Help Wanted**: the Fuchsia City Pokémon Center is closed, and only you can
  help it open again.
- **Shadow on the Tower**, **Flickering Lights**: something laughs at the top of
  Sprout Tower at night, and something too fast to see runs in the Power Plant.
- **The Deadly Buzz**, **The Raging Bull**: a boy who never stops running in the
  National Park, and a Tauros that charges at everything on Route 39.
- **Living Fossils**, **From Zero to 68**: a scientist who wants to see every
  fossil alive, and a veteran who respects only those who raise their own.
- **A Shining Memory**, **Stubborn Magikarp**, **A Mighty Flash**, **Contest Star**: a
  photographer, a fisherman, a sailor and a judge, each looking for one special Pokémon.
- **A Shadow in the Fog**: Bill's grandpa, a song from the sea and a night on the cape.
- **Garbage Disposal**, **The Cat Burglars**, **Mourning Marowak**: a night by the pond of
  Celadon City, three robbed houses in Cerulean City, and a silent Marowak in Lavender Town.
- **Hot Tracks**, **Blue Tea**: follow a Slugma up the volcano of Cinnabar Island, and take
  Daisy's tea to her brother Blue.
- **Rocket Infiltrators**: fifteen Team Rocket grunts hidden in Kanto, unmasked one by one.

Where each quest starts, what it asks and **every prize, in tables**: see the
[FAQ](docs/plus/FAQ.md#side-quests) (answers hidden, open only what you want
spoiled). The Candy Jar, the Shiny Genome and the Bottle Caps are there too.

### Items and shops

- **Candy Jar**: a Key Item that turns 90% of the Exp. from every battle into
  Exp. Candies. You get it early in Johto.
- **Shiny Genome**: makes a Pokémon shiny. Sold in a Kanto Mart.
- **Bottle Caps** and **Gold Bottle Caps** for Hyper Training, on sale late
  in the game.
- **Shiny parents**: a Day-Care Egg is 4x as likely to be shiny with one shiny
  parent, 8x with two.
- **Cheaper Balls and special Balls in every Mart**: prices in the
  [FAQ](docs/plus/FAQ.md#catching-on-the-map).
- **New shop screen**, in the look of the bag, with COLOR and DARK UI.

---

## Options

Everything new can be switched off. These are the fork's own rows; the rest of
the Options and Challenges menus is Heart & Soul's. The value in **bold** is
what a new game starts with. Every row of both menus, Heart & Soul's included,
with what each choice does: [OPTIONS](docs/plus/OPTIONS.md).

| Option | Where | Values |
| --- | --- | --- |
| `DARK UI` | Options · GENERAL | **LIGHT** / DARK |
| `COLOR` | Options · GENERAL | **DEFAULT** / GOLD / SILVER / CRYSTAL |
| `PARTY MENU` | Options · GENERAL | CLASSIC / **SWSH** |
| `NICKNAMES` | Options · GENERAL | **ON** / OFF |
| `ALPHA SIZE` | Options · OVERWORLD | **BIG** / NORMAL: how big your own alphas are drawn |
| `OW SPEED` | Options · OVERWORLD | **1x** / 2x / 3x / 4x |
| `FAST HMS` | Options · OVERWORLD | **OFF** / ON |
| `ENHANCED DEXNAV` | Options · OVERWORLD | **ON** / OFF |
| `OVERWORLD CATCH` | Options · OVERWORLD | **ON** / OFF: off brings back R for the DexNav, the classic sight and hearing and more Pokémon on the map |
| `WILD BATTLES` | Options · OVERWORLD | **ON** / OFF: off means no wild Pokémon at all |
| `DYNAMIC WEATHER` | Options · OVERWORLD | **OFF** / ON |
| `BATTLE TERRAIN` | Options · BATTLE | OLD / **MODERN**: MODERN has the new backgrounds |
| `BATTLE SPEED` | Options · BATTLE | 1x / **2x** / 3x |
| `ARCEUS FORMULAS` | Options · BATTLE | **OFF** / ON |
| `FAST WEATHER` | Options · BATTLE | **OFF** / ON |
| `FAST TRANSITION` | Options · BATTLE | **OFF** / ON |
| `BATTLE MUSIC` | Options · SOUND | **DEFAULT** / HG JOHTO / HG KANTO / FRLG / RSE / DPPT / RANDOM |
| `NIGHT CENTER` | Options · SOUND | **ON** / OFF |
| `EASY CATCH` | Challenges · DIFFICULTY | **OFF** / ON: every Ball catches |
| `LEVEL SCALING` | Challenges · DIFFICULTY | **OFF** / ON |

How the level scaling, the Legends: Arceus formulas, the catch odds on the map
and the alphas work, with the numbers: [FAQ](docs/plus/FAQ.md).

---

## Bugs and feedback

Open an [issue](https://github.com/Marcogn/pokehns-expansion-plus/issues/new/choose)
with the bug report form: the version shown on the title screen, what you did
and what you expected. A
save file helps a lot. Bugs that are also in Heart & Soul 2.0.6 are worth
reporting here too: this fork fixes them where it can.

---

## For developers

```sh
make hns -j$(nproc)          # builds pokehns.gba
tools/make_patch.sh          # the BPS patch against clean Emerald
```

Setting up the toolchain: [`INSTALL.md`](INSTALL.md) (inherited from
upstream: the target of this fork is `make hns`, not `make modern`).

| Document | What it is |
| --- | --- |
| [`docs/INDEX.md`](docs/INDEX.md) | which document is for whom: Plus, Heart & Soul, pokeemerald-expansion |
| [`docs/plus/FAQ.md`](docs/plus/FAQ.md) | players' questions on alphas, quests, catching and formulas, with spoilers hidden |
| [`docs/plus/OPTIONS.md`](docs/plus/OPTIONS.md) | every option and challenge, with what each choice does and the new-game value (generated from the code) |
| [`CHANGELOG.md`](CHANGELOG.md) | every release of the fork, with the details of each feature |
| [`docs/plus/SOULGOLD_PORT_REPORT.md`](docs/plus/SOULGOLD_PORT_REPORT.md) | what came over from Soulgold, where it lives, what did not and why (Italian) |
| [`docs/plans/`](docs/plans/README.md) | the plan of each feature, with the decisions and how each phase was verified; the index says which are still open (Italian) |
| [`CLAUDE.md`](CLAUDE.md), [`.claude/rules/`](.claude/rules/) | working notes for the AI that writes the code: traps and facts by area (Italian) |
| [`FEATURES.md`](FEATURES.md), [`AVAILABLE_FEATURES.md`](AVAILABLE_FEATURES.md) | the features of Heart & Soul and of pokeemerald-expansion, from upstream: where they disagree with this README, this README is right |
| [`docs/hns/README.md`](docs/hns/README.md) | the original README of Heart & Soul |

---

## AI disclosure

This fork is written by an AI, **Claude Code** (Anthropic), **working under my
direction**. I want that stated plainly rather than buried.

- **I decide.** Which features exist, which Soulgold ones are worth bringing
  over, how each one should behave and look, what is kept off by default, what
  is left out. I read the results, play the builds, report what is wrong, and
  say what to change.
- **Claude does the work.** It reads the codebases, writes the C, scripts and
  build tooling, ports code from Soulgold, builds the ROM, and checks the
  result in an emulator. When I steer it away from a first guess, it is
  usually because something it believed turned out to be wrong, and the
  history of this repo has plenty of those corrections.
- **Neither of us is the source of the game.** The game, its art, its music
  and most of its code come from the projects credited below. The music and
  the in-game art are not generated; the PLUS pill on the title screen is drawn
  by script. **One exception: the logo at the top of this page** was generated
  with ChatGPT (OpenAI) from a description of the title screen, then cut out
  and corrected here (transparent background, the PLUS centred in its pill).

The AI disclosure of Heart & Soul, which covers *their* code and not this
fork's, is in their [original README](docs/hns/README.md).

---

## Credits

**This fork** is directed by [**Marcogn**](https://github.com/Marcogn) and
written by **Claude Code** (Anthropic), as described in the
[AI disclosure](#ai-disclosure). The **TcloneR** side quest is Marcogn's own:
the idea, the story, the scientist and his dialogue.

**Soulgold.** The overworld and battle speed-ups, the bag screen, the dark UI
for battle and the bag, the shiny healthbox, the Candy Jar, the Shiny Genome,
the Fast HMs, the battle-music theme and the Pokémon Center night music, the
level-scaling engine, the item description box, the art of the in-battle type
icons, the four Diamond/Pearl tracks and the search half of the Enhanced
DexNav are the work of the [Soulgold](https://eemeliri.github.io/soulgold/)
project and its author [**Eemeliri**](https://github.com/eemeliri), and of
the people Soulgold credits in turn. The bug fixes listed in the changelog as
coming from Soulgold are theirs too. The full Soulgold credits are worth
reading on their own: see the
[Soulgold repository](https://github.com/eemeliri/soulgold) and its site.

- [**Mont**](https://github.com/montmoguri/pokeemerald-expansion/) - the SwSh
  party menu, which reached this fork by way of Soulgold.

- **missiri** - the Gen 8 type icons, from
  [Team Aqua's Asset Repo](https://github.com/Pawkkie/Team-Aquas-Asset-Repo)
  (free to use and modify with credit).
- **Mudskip** - the shop menu screen, whose MONEY and BP labels are still here, from
  [Team Aqua's Asset Repo](https://github.com/Pawkkie/Team-Aquas-Asset-Repo)
  (free to use with credit).

- **Team Aqua's Hideout** - the IV / EV stat editor screen, from their
  *EV / IV Stat Editor UI* (`sandbox` branch of `TeamAquasHideout/pokeemerald`),
  with the ±10 step from the **Pokémon Emerald Legacy Enhanced** version.

- **CDRX73** - the outdoor and cave battle backgrounds, shared free to use as
  "Usable Battle background" on r/PokemonROMhacks.
- **PurrfectDoodle (Eva)** - the battle platforms, from her backgrounds in
  [Team Aqua's Asset Repo](https://github.com/TeamAquasHideout/Team-Aquas-Asset-Repo),
  commissioned and opened to everyone by **Zatsu** and **Guille**, and based
  on the Vanilla+ backgrounds of **RavePossum** and **Ruki**.
- **The Complete-Fire-Red-Upgrade team** ([Skeli789](https://github.com/Skeli789/Complete-Fire-Red-Upgrade)
  and the [CFRU-expansion](https://github.com/Shiny-Miner/CFRU-expansion/tree/Experiments)
  contributors) - the gym battle background, also retinted for the Elite Four,
  the Champion and the Battle Tower (CFRU folder of Team Aqua's Asset Repo).

- **RavePossum** - the Black/White style summary screen, whose layout and tiles
  come from the `bw_summary_screen_expansion` branch of
  [`ravepossum/pokeemerald-expansion`](https://github.com/ravepossum/pokeemerald-expansion).
  RavePossum credits **Againsts** (tiles), **Sphericalice**, **Vexx**,
  **Buffelsaft**, **DizzyEgg**, **Zeturic**, **Greenphx9**, **Skeli**, **Zatsu**
  and **Lhea**.

**Heart & Soul and pokeemerald-expansion.** The DexNav, the HGSS Pokédex, the
in-battle type icon code, the move relearner and the wild Pokémon on the map
(by **Bivurnum** and **HashtagMarky**, who credit Pokabbie's *Emerald Rogue*)
came with **`pokemonHnS-expansion`**, **`pokeemerald-expansion`** or both, and
are the work of their authors: this fork switched them on and finished them.
The temperament weights are modelled on
[*Wilds of Kanto*](https://github.com/YoDrehDenSwagAuf/overworld-spawn-mod)
(MIT). The game itself, Johto, the story, the art and the music are the work
of the **Pokémon Heart & Soul** team and its contributors, listed in
[`CREDITS.md`](CREDITS.md), which is inherited unchanged from upstream.

**Other projects.** The quest book screen is PokemonSanFran's
[*Unbound Quest Menu*](https://github.com/PokemonSanFran/pokeemerald/wiki/Unbound-Quest-Menu),
itself built on the Unbound quest menu, and the work of the people its
documentation credits. The pause menu strip, its band and its Pokédex,
Party, Bag and Options icons are
[**pollythadon**](https://github.com/pollythadon/pokeemerald-expansion)'s
Unbound-style start menu. Both were ported by hand and rewritten where this
fork needed it (save data, state sources, one page, Flash, dark theme).

The Riding Pokémon system (the RIDE CAPSULE) is a port of
[**EE-Ride-System**](https://github.com/silversisama/EE-Ride-System), the work
of **Pokabbie** (from *Emerald Rogue*), adapted by **Aio Silver** and
**Lucky Capybara**. The riding sprites of Gold and Kris are derived from this
fork's own walking sprites.

The item wheel on SELECT and `DYNAMIC WEATHER` are written for this fork, on
other people's ideas:

- **The item wheel**: [**aarant**](https://github.com/aarant/pokeemerald/tree/key-item-wheel)
  (Ariel A), whose key item wheel is the first we know of, with fixes by
  **GruntLucas**, **Pokabbie** and **Jaizu**. Holding SELECT, choosing with the
  D-pad and letting go to use the item comes from **je19921**'s
  [*HnS Legends Redux*](https://github.com/je19921/HnS-Legends-Redux).
- **Dynamic weather**: **jtebbe**, for a weather that maps leave to the game
  ([`pokeemerald-expansion` #9877](https://github.com/rh-hideout/pokeemerald-expansion/pull/9877));
  **Kurrokin**, for the climates and the weather that lasts
  ([*Perfect Emerald*](https://github.com/Kurrokin/Perfect-Emerald)); and
  **je19921**, who brought it to Johto and Kanto in *HnS Legends Redux*.

**The chain below** applies to this fork unchanged: **`pokemonHnS-expansion`**,
RHH's **`pokeemerald-expansion`**, resetes12's **`Modern Emerald`** and pret's
**`pokeemerald`** decompilation. If you use this fork, credit **Pokémon Heart &
Soul** and keep that chain, as the [original README](docs/hns/README.md) asks.

*Pokémon is a trademark of Nintendo, Game Freak and Creatures Inc. This is an
unofficial fan project and is not affiliated with or endorsed by them. It
distributes only a patch: you need your own clean Pokémon Emerald ROM.*
