# Heart and Soul Plus · at a glance

**Heart and Soul Plus** is an unofficial fan fork of
[Pokémon Heart & Soul 2.0.6](https://github.com/PokemonHnS-Development/pokehns-expansion)
(the GBA remake of Gold, Silver and Crystal and demake of HeartGold and
SoulSilver: Johto, Kanto, Gen 1-3 Pokémon with later evolutions, following
Pokémon, day and night, HGSS music). All of it is still there, and a Heart &
Soul 2.0.6 save keeps working.

The Plus is about **playing it more comfortably, seeing it better, getting help
with the hard parts, and having more to do**. About fifty changes, grouped here
by what they do for you. Almost everything has an option to turn it off.

Written against **2.0.6.PLUS.20**. Numbers, prize tables and spoilers:
[FAQ](FAQ.md). Every setting: [OPTIONS](OPTIONS.md). Every release:
[CHANGELOG](../../CHANGELOG.md).

**The last column** says where each thing comes from, for the people who want
to know: **NEW** (written for this fork), **PORT** (adapted from another
project, credited in §7), **ON** (already in the code of Heart & Soul or
pokeemerald-expansion but off or unfinished), **CHANGED** (a Heart & Soul
behavior that is different now).

---

## 1. A different way to explore and catch

| What | How it plays | Option | |
| --- | --- | --- | --- |
| **Wild Pokémon on the map** | Up to 3 walk the grass, 2 on water and in caves, and they stop random battles there. Each species family has a temperament: wanders, watches, approaches, chases, flees, vanishes. They hear you run from 5 tiles and walk from 2, and see only in front of them, never through walls or trees | `OVERWORLD CATCH`, `WILD BATTLES` | ON + NEW |
| **Throw Balls from the map** | **R** throws the selected Ball at the Pokémon in front of you; **L + ←/→** picks the Ball. A real throw, no battle. Creep up with **B** for double odds | `OVERWORLD CATCH` | NEW |
| **Your Pokémon fights on the map** | Tap **L**, then **R**: the Pokémon that follows you runs at the wild one and they fight with no battle screen, for a third of the Exp. If another wild one joins in, it is a double battle | `OVERWORLD CATCH` | NEW |
| **Alpha Pokémon** | 1 in 20 is bigger, 10 levels higher and aggressive, with raised stats at the start of the battle. Caught, it keeps a Hidden Ability, an exclusive move and a red α | `OVERWORLD CATCH`, `ALPHA SIZE` | NEW |
| **Critical captures for everyone** | 1 throw in 100 (1 in 10 with the Catching Charm), in battle and on the map: one shake instead of four | | CHANGED |
| **Shiny stars** | A shiny on the map sparkles, then a small star rises over it until you meet it | | NEW |
| **DexNav that always works** | The search always finds a spot and the Pokémon stays put; the list shows every species of the area, seen or not | `ENHANCED DEXNAV` | ON + PORT |
| **Dynamic weather** | 73 towns and routes of Johto and Kanto have a climate: clouds, fog, rain, storms, rare harsh sun by day, snow in the mountains. It changes with the hour and counts in battle ([where](FAQ.md#dynamic-weather)) | `DYNAMIC WEATHER` | NEW |
| **Riding Pokémon** | The RIDE CAPSULE lets you mount a party Pokémon: faster the higher its Speed; Kanto badges unlock ledges, water and flight | | PORT |

## 2. Quality of life

**Speed**

| What | Option | |
| --- | --- | --- |
| Overworld up to **4×** (cutscenes stay normal) | `OW SPEED` | PORT |
| Battles up to **3×**, hold L for normal | `BATTLE SPEED` | PORT |
| **Fast HMs**: no question, message or pose | `FAST HMS` | PORT |
| **AUTORUN on** from the start; holding B is the slow walk | `AUTORUN` | CHANGED |
| Fast weather: no weather message every turn | `FAST WEATHER` | PORT |
| A short fade instead of the wipes from the map to the battle; Gym Leaders and the rival keep theirs | `FAST TRANSITION` | NEW |
| One message for several stats: "ATTACK and SPEED rose!" | | PORT |

**Menus**

| What | |
| --- | --- |
| **Pause menu strip**: a band of icons (Pokédex, DexNav, Party, Bag, Quests, Options) with day and time; L Trainer Card, R Pokégear, Select moves an icon, Start saves | PORT |
| **Item wheel**: four items on SELECT; hold it, choose with the D-pad, let go. A tap uses the last one | NEW |
| **PC boxes**: sort a box or all by number or name, search a species across every box | NEW |
| **Move relearner from the summary**: level-up, TM, egg and tutor moves one left/right away, with type icons and contest data | ON + PORT |
| **Pokédex from the party menu** | NEW |
| **Item description** with icon when you find or receive an item | PORT |
| **Name plates**: the speaker's name above the message box (about 46 roles for passers-by, the names of the characters and Trainers), a color per Trainer class | NEW |
| **Options reorganized** in four tabs, no more full pages; ON is always the left choice; the nickname question can be switched off (`NICKNAMES`) | CHANGED + NEW |
| The **version** shows on the title screen and in the save window: quote it in a bug report | NEW |

**Helping you find your way**

| What | |
| --- | --- |
| **Quest Book**, with **The Journey**: the next step of the main story, from Elm's lab to Red, with the place and a picture. It reads the game's state, so it is right on an old save too | PORT + NEW |
| A red **!** over a character who offers a quest, a blue one over a prize waiting | NEW |
| An "added to the Quest Book" banner | NEW |

## 3. Looks

| What | Option | |
| --- | --- | --- |
| **New battle backgrounds**: painted scenes for grass, beach, sea, lake, mountain, path, snow, underwater and every cave type, with night and sunset versions, platforms that match the ground, a real gym for Gym Leaders, Elite Four, Champion and Battle Tower | `BATTLE TERRAIN` | PORT + NEW |
| **One look for the menus**, slanted like the START menu: options, challenges, quest book, DexNav, bag, shop, SWSH party, IV/EV editor, Pokédex, main menu and name keyboard, light or dark and in every color | | NEW |
| **Black and White style summary**, with IVs, EVs, the relearner and the alpha mark; the move relearner matches it | | PORT + NEW |
| **Dark UI** for battle, bag, summary, party screen, and every message and menu outside battle | `DARK UI` | PORT + NEW |
| **Interface colors**: Gold, Silver or Crystal, light or dark, on the whole interface; **FRAME TYPE 21**, a Game Boy Color double line, and **TYPE 22**, slanted like the START menu | `COLOR` | NEW |
| **Sword/Shield party menu** (or the classic one) and a redesigned **bag screen** | `PARTY MENU` | PORT |
| **Gen 8 type icons** in the summary, Pokédex, DexNav and relearner; type labels in battle | | PORT |
| **New shop screen**, in the look of the bag | | PORT + NEW |
| **Shiny health box**: gold, or dark with a gold border in the dark theme | | PORT + NEW |
| Pokémon Centers play the **Diamond/Pearl night theme** at night | `NIGHT CENTER` | PORT |
| **Battle music theme**: Johto, Kanto, FRLG, RSE, DPPt or random | `BATTLE MUSIC` | PORT |
| Title screen with a gold **PLUS** pill; end credits with Plus pages | | NEW |
| HGSS Pokédex on, following the dark theme | | ON |

## 4. Help with the hard parts

Heart & Soul can be a hard game. These are aids and dials, all optional.

| What | Option | |
| --- | --- | --- |
| **Level scaling**: Trainers and wild Pokémon follow your team's level, never below what the game gives them | `LEVEL SCALING` | PORT + NEW |
| **Easy Catch**: every Ball catches | `EASY CATCH` | NEW |
| **Candy Jar**: turns 90% of the Exp. of every battle into Exp. Candies, so leveling is not a grind | | PORT |
| **IV and EV editor** from the black belt in Saffron, after the Hyper Training quest | | PORT |
| **Bottle Caps** and **Gold Bottle Caps** for Hyper Training; **Shiny Genome** to make a Pokémon shiny | | NEW / PORT |
| **Cheaper Balls and special Balls in every Mart**, added badge by badge ([prices](FAQ.md#catching-on-the-map)) | | CHANGED |
| **Shiny parents**: a Day-Care Egg is 4× as likely to be shiny with one shiny parent, 8× with two | | PORT |
| **TcloneR**: a Ball thrown in a Trainer battle always holds, and you get a copy of the Pokémon | | NEW |
| Blackthorn's Move Tutor no longer takes Heart Scales for level-up moves | | CHANGED |
| **Frostbite replaces freezing**: no more turns lost, half damage on special moves and 1/8 HP per turn | | ON + PORT |
| **Arceus formulas**: stats, damage and catch odds as in Legends: Arceus (hits land harder on both sides) | `ARCEUS FORMULAS` | NEW |
| Red's Path Gym Leaders fight with the Smart Trainer AI | | NEW |

## 5. More to do: 51 side quests

46 written for this fork and 5 stories of Heart & Soul, in the Quest Book, none required. A quest says where it
starts and what it asks; prizes are in the [FAQ](FAQ.md#side-quests).

| Kind | Quests |
| --- | --- |
| A story | **The TcloneR** (six meetings, along Team Rocket's plot), **Rocket Infiltrators** (15 grunts hidden in Kanto), **Garbage Disposal** (Celadon City, a night by the pond), **The Cat Burglars** (Cerulean City, three robbed houses), **Mourning Marowak** (Lavender Town, an old bone), **Hot Tracks** (Cinnabar Island, up the volcano), **Blue Tea** (Pallet Town, a flask for Blue), **Lorelei's Watch**, **The Nameless Grave**, **The Hundredth Defeat**, **The First Scale** (the first Elite Four, with their Red and Blue teams) |
| A new fight | **The Deadly Buzz** (National Park, three Beedrill in a row), **The Raging Bull** (Route 39, an alpha Tauros), **Shadow on the Tower** (Sprout Tower, at night), **Flickering Lights** (Power Plant, as Champion), **A Shadow in the Fog** (Route 25, a night on the cape), **Dojo Leaders** (find the 16 Gym Leaders, then rematches), **Red's Path** (replay each Kanto Gym as Red, with his team of the time), **The Strongest in Johto** and **in Kanto** (every Trainer of the region) |
| Stealth and skill | **Throw Master**, **Ninja School** (catch or battle before they notice you) |
| Collections | **The Johto Pokédex**, **Type Collector**, **Kurt's Balls**, **Unown Report**, **Egg Survey**, **Safari Challenge**, **Catch'em all**, **Alpha Hunter**, **Legends & Mysteries** |
| Small stories | **Eevee in the Sun**, **Oak's Starters**, **The Moon Dance**, **Rebuilding Cinnabar**, **Help Wanted** (the Fuchsia Pokémon Center is closed until you find a Chansey) |
| Heart & Soul's own stories, now in the book | **Forest Creatures**, **Sinjoh Tour**, **Alola Tour**, **Baoba's Business**, **Bill's Grandpa** |
| Favors | Bring something: **The Famous Soup**, **A Sea of Milk**, **Friends in the Woods**. Show a Pokémon: **The Delivery**, **A New Contestant**, **A Real Clefairy**, **Original Copy**, **Living Fossils** (all five), **From Zero to 68** (one you raised yourself), **A Shining Memory** (a shiny you caught), **Stubborn Magikarp**, **A Mighty Flash**, **Contest Star** |
| Training | **Hyper Training**, then the **IV and EV editor** |

## 6. The Plus options at a glance

The value in **bold** is what a new game starts with.

| Option | Where | Values |
| --- | --- | --- |
| `PARTY MENU` | Options · GENERAL | CLASSIC / **SWSH** |
| `NICKNAMES` | Options · GENERAL | **ON** / OFF |
| `DARK UI` | Options · GENERAL | **LIGHT** / DARK |
| `COLOR` | Options · GENERAL | **DEFAULT** / GOLD / SILVER / CRYSTAL |
| `ALPHA SIZE` | Options · OVERWORLD | **BIG** / NORMAL |
| `OW SPEED` | Options · OVERWORLD | **1x** / 2x / 3x / 4x |
| `FAST HMS` | Options · OVERWORLD | ON / **OFF** |
| `WILD BATTLES` | Options · OVERWORLD | **ON** / OFF |
| `ENHANCED DEXNAV` | Options · OVERWORLD | **ON** / OFF |
| `OVERWORLD CATCH` | Options · OVERWORLD | **ON** / OFF |
| `DYNAMIC WEATHER` | Options · OVERWORLD | ON / **OFF** |
| `BATTLE SPEED` | Options · BATTLE | 1x / **2x** / 3x |
| `ARCEUS FORMULAS` | Options · BATTLE | ON / **OFF** |
| `FAST WEATHER` | Options · BATTLE | ON / **OFF** |
| `FAST TRANSITION` | Options · BATTLE | ON / **OFF** |
| `BATTLE MUSIC` | Options · SOUND | **DEFAULT** / HG JOHTO / HG KANTO / FRLG / RSE / DPPT / RANDOM |
| `NIGHT CENTER` | Options · SOUND | **ON** / OFF |
| `EASY CATCH` | Challenges · DIFFICULTY | ON / **OFF** |
| `LEVEL SCALING` | Challenges · DIFFICULTY | ON / **OFF** |

`OVERWORLD CATCH` OFF gives back the game as it was: classic sight and
hearing, more Pokémon on the map, no throwing, R searches with the DexNav.

## 7. Where things come from

Plus stands on a lot of other people's work. The credits per feature are in the
[README](../../README.md#credits) and in the game's end credits.

| Project or author | What came from them |
| --- | --- |
| **Heart & Soul** team, pokeemerald-expansion | The game; the code of the DexNav, type icons, relearner, HGSS Pokédex and wild Pokémon on the map, which Plus switched on and finished |
| **Soulgold** (Eemeliri) | Speed-ups, bag screen, dark UI for battle and bag, Candy Jar, Shiny Genome, Fast HMs, battle music theme and night Center music, level scaling engine, item description box, one message for several stats, Fast weather, shiny Eggs, DexNav search, SwSh party menu (via Mont) and several bug fixes |
| **CDRX73**, **PurrfectDoodle**, the **CFRU** team | New battle backgrounds, platforms and gym |
| **missiri**, **Mudskip** (Team Aqua's Asset Repo) | Gen 8 type icons; shop screen |
| **PokemonSanFran** | Quest Book screen |
| **pollythadon** | Pause menu strip |
| **Pokabbie**, **Aio Silver**, **Lucky Capybara** | Riding system |
| **aarant**, with GruntLucas, Pokabbie and Jaizu; **je19921** (*HnS Legends Redux*) | The idea of the item wheel, and of hold, choose, let go |
| **jtebbe**, **Kurrokin** (*Perfect Emerald*), **je19921** | The idea of dynamic weather, of its climates, and of having it in Johto and Kanto |
| **Team Aqua's Hideout**, Pokémon Emerald Legacy Enhanced | IV and EV editor |
| **Marcogn** | Direction of the fork, the TcloneR story and dialogue |
| **Claude Code** (Anthropic) | The code of the new parts, under Marcogn's direction ([AI disclosure](../../README.md#ai-disclosure)) |

Everything else in this page is written for this fork.

**Not in Plus**: Mega Evolution (on a separate branch; with it the ROM would
fill 99.46% of its 32 MB) and Soulgold's own content (its Pokémon sets,
minigames, bosses and achievements). Details for developers:
[Soulgold port report](SOULGOLD_PORT_REPORT.md) (Italian).

## 8. Saves and patching

- A Heart & Soul **2.0.6 save loads** in Plus; new data is only added at the
  end of the save. Plus saves are not meant to be loaded back in plain Heart & Soul.
- The release is a **BPS patch** for a clean Pokémon Emerald (USA) ROM, SHA-1
  `f3ae088181bf583e55daf962a92bb46f4f1d07b7`, giving a 32 MB ROM:
  [how to apply it](../../README.md#how-to-play).
