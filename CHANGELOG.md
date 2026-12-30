# Changelog of `pokehns-expansion-plus`

One section per release, newest first. The release workflow publishes the
section whose heading is the version being released (`## 2.0.6.PLUS.3` for
tag `v2.0.6.PLUS.3`) as the release notes, and refuses to run without one:
add the section before releasing. This file has the full detail of every
feature; [`README.md`](README.md) is the short tour for players.

## 2.0.6.PLUS.23

### Added
- **Five new side quests in Kanto.** *Garbage Disposal*: from your second Kanto Badge, the old
  man by the pond of Celadon City asks you to wait for the night with him and stop whoever
  dumps garbage in it. *The Cat Burglars*: after Misty, once the Underground Path is open
  again, three houses of Cerulean City have been robbed; ask around, and follow the trail. *Mourning Marowak*: from your fourth Kanto Badge,
  the Marowak of Mr. Fuji's house in Lavender Town has stopped eating. Find out why, and choose
  where an old bone belongs. *Hot Tracks*: from your fifth Kanto Badge, a Trainer in the Pokémon
  Center of Cinnabar Island wants to know why every Fire-type Pokémon climbs the volcano.
  *Blue Tea*: from your sixth, Daisy, in Pallet Town, has something for her brother Blue, and
  afterwards grooms your Pokémon as often as you like.
- **The TcloneR has a sixth meeting**: between Cerulean City and Prof. Oak's lab the
  scientist tries for a job in the lobby of Silph Co., in Saffron City. He pays the prizes
  you have earned, then moves on to Pallet Town. If you had already met him at Oak's lab,
  nothing changes.

### Changed
- **Three quests of Kanto open later**, so that fewer start all at once when you land:
  *Living Fossils* after Brock, *Ninja School* after Janine, *Contest Star* once you have
  completed *A New Contestant* (at once, if your One Type challenge rules out the
  Pokémon that one asks for; in a Nuzlocke, once you have accepted it). If you had already accepted them, nothing changes.

## 2.0.6.PLUS.22

### Added
- **More of the game in the companion app** (the Hasep build of PokeDaisy, from its next version): the
  Pokémon met at night while it is night, USE / GIVE / TAKE from the bag, the move you are
  learning, QUICK HATCH, your PC boxes, the evolutions by trade, and the Quest Book. The app shows no
  more of a quest than the book does, and items your challenges forbid stay forbidden.

### Changed
- **Every place in Kanto has its own picture on its sign**: a piece of the place itself with
  a Pokémon on it, instead of the same few for all (25 places shared one). Routes 26 to 28
  and Victory Road have theirs too. Johto and the other regions are as they were.
- **The HP bars are shorter**, about as long as they were before the new look: the boxes
  of single battles and of the Safari Zone lose 13 or 14 pixels, those of double
  battles 3 or 6. Names, levels and the experience bar still fit.
- **The mark of a species you already caught is a round Ball again**, halfway between the
  colored band and the HP bar.
- **The Ball you throw with R stands in the middle of its tab**, a little wider, instead of
  over the red band.
- **Dojo Leaders gives away one Leader at a time**: only the first one still to be found has
  a name, a place and a hint in the Quest Book, and the hints say less. The others are
  `??????`; a Leader you find out of order is named all the same.
- **The Raging Bull starts after you beat Jasmine.** Once the sick Miltank is well the farm
  sells its Moomoo Milk; after Jasmine's Badge something scares the herd, and the farmer
  has no milk and sends you to the barn until the Tauros is gone. If you had already said
  yes to the farmhand, nothing changes.
- **The note of a catch on the map names the box** the Pokémon went to.

### Fixed
- **A battle no longer says that a Pokémon went to the same box that was full**: it
  happened when the box had changed with a catch on the map. And when you send one of
  your party to the PC to keep the Pokémon you caught, the box named is the one it went to.
- **The runner of the National Park and the Tauros of Route 39 no longer run through the
  Pokémon that follows you**: they wait for it as they do for you.
- **The compulsory nickname of a Nuzlocke can no longer be skipped** by pressing A or B at
  the right moment after a catch.
- **Changing Pokémon in the summary no longer flashes four marks** over the stats and the
  moves.

### Fixed
- **Maps that looked broken after crossing into them**: between some neighbours (Ecruteak
  and its routes, Route 34 and Ilex Forest, Routes 32 and 33, the Ruins of Alph, Routes 40
  and 41, the border of Kanto on Routes 22, 26 and 28...) the new map was drawn with the
  tiles and colors of the old one until you went through a door. You saw it above all with
  PokeDaisy's FREE FLIGHT, which flies over borders you cannot walk across; on foot, the
  sea of Route 41 now has its own color as soon as you surf into it.
  The edge of the map you just left can still show a few wrong tiles until it scrolls away.

## 2.0.6.PLUS.21

### Changed
- **Options and challenges have the look of the START menu**: slanted tabs, a colored
  band on the selected row, six rows at a time with every choice in sight, a bar that
  shows how far down you are and the buttons written at the bottom. They now follow
  **DARK UI** also with COLOR on DEFAULT. FRAME shows a sample of the frame beside its
  description. Same options, same buttons.
- **The SWSH party menu has the same look**: slanted slots, the selected Pokémon in a
  large ball on the right with its level and item, and the buttons written at the
  bottom. A fainted Pokémon is dark red, the one you are moving is white. The follower
  toggle shows if it is on, long lists of actions no longer run off the screen, and
  the background stands still. Same buttons, and CLASSIC is as it was.
- **FRAME TYPE 22: dialogues have the same look.** Message box, name plate, signs and
  windows are slanted, in the colors of COLOR and DARK UI, and the choices on the map
  (Yes/No, shop, PC, lists) are strips without a box; long lists that scroll keep their
  window. New games start with it. **Your save keeps the frame it has**: TYPE 22 is in
  OPTIONS, under FRAME, and the other 21 have not changed.
- **The battle panel has the same look**, whatever FRAME you chose: messages, commands,
  moves, Yes/No, level-up and move info are slanted strips in the colors of COLOR and
  DARK UI. The type is shown with its icon, with the effectiveness mark beside it. The
  Battle Arena's judgment can be read in DARK UI too. Same buttons.
- **The HP bars have the same look**, in singles, doubles and the Safari Zone: slanted
  boxes that come out of the screen's edge, in the colors of COLOR and DARK UI. Long
  nicknames no longer run into the level, statuses are colored plates, the shiny star and
  the caught Ball stand beside the bar, and a shiny's box is another color altogether. The
  types of the opponent are tags attached to the slanted edge of its box, with the same
  symbols and colors as the move's type. **The BATTLE UI option (GEN 3 /
  GEN 4) is gone**: there is only this one, also for the saves that had chosen GEN 4.
- **The rest of the battle follows**: the ability pop-up, the Ball you throw with R, MOVE
  INFO, the row of Balls of the two parties and the VS screen are in the same colors, and
  the Mega Evolution button sits against the slanted edge of your box.
- **The PC boxes have the same look**: the panel on the left shows what you are doing, how
  many Pokémon the box has and the selected one in a large ball; menus, questions, marks
  and the search are slanted, in the colors of COLOR and DARK UI (now also with COLOR on
  DEFAULT). The names of the longest items are no longer cut. Your wallpapers are as
  they were, and so is every button.
- **The Pokégear's menu and calls have the same look**: the options beside a large ball,
  the time in the header, and a phone book of eight contacts at a time with the picture
  of the chosen one, where they are and a mark on who wants a rematch. Mom, Prof. Elm
  and Baoba have a picture drawn for this. A call you
  receive while you walk has the slanted box in the colors of COLOR and DARK UI too,
  whatever FRAME you chose. Same buttons.
- **So do the rest of the Pokégear's pages, maps aside**: the radio with a dial and the
  station on a tab, the Condition graph, the search and Ribbons lists with the chosen
  Pokémon's icon, and the page of a Pokémon's ribbons. Same buttons.
- **The Trainer Card has the same look**, on both sides: your rows on the left, your
  picture beside them with the colour of the card's rank, the badges below, and the keys
  written at the bottom. It follows COLOR and DARK UI, and the flip and the keys are
  the same as before.
- **Voltorb Flip and the wall clock have the same look**: a panel beside the board with
  the note marks, the level and the keys; a title and the keys around the clock. The
  board, the clock face and the keys themselves are unchanged.
- **The sign with the name of a place has the same look**: its picture on the left, the
  name on a slanted tab with the region under it, one cut for Johto and two for Kanto.
  It follows COLOR and DARK UI.
- **The maps have the same look** (Pokégear, Fly and the wall map): a header that names
  the place under the cursor and the buttons at the bottom. Same buttons.
- **Legends & Mysteries keeps its secrets longer.** Every line is `??????` until
  you catch that Pokémon, and the places show by region: Johto's once you are the
  **Champion**, Kanto's with the **16 Badges**, the rest after you beat **Red**.
- **The Quest Book says where quests start.** A quest you have not found yet is
  still `??????`, but shows the place where it begins: Johto's quests once you are the
  Champion, Kanto's with the 16 Badges, the others after Red.
- **Al, Cody and Cara hand over every waiting prize at once.** Al tells each item
  once, with how many you got; Cody and Cara list everything in a single message.
  With a full Bag, the prizes of the areas and routes that do not fit wait for you.
- **The quest book has the same look**: rows with the state on the right, the picture
  in a large ball at the bottom, COLOR and DARK UI in every combination. Same buttons.
- **DexNav and its search box have the same look**, with the buttons written at the
  bottom. Same buttons.
- **The bag and the shop have the same look**: six rows with the chosen one on a band,
  the pocket in the header, the item's picture in a ball and its description at the
  bottom. Their menus (use, sort, Yes/No) are slanted strips, and their messages and
  the money, quantity and register boxes are slanted too, whatever FRAME you chose.
  The shop now follows COLOR as well as DARK UI. Item descriptions are no longer cut
  in the middle of a word.
- **The summary is in the style of Black and White**, from RavePossum's screen, in the
  colors of COLOR and DARK UI. The Pokémon is on the right with its shadow and moves
  now and then; the held item is on the first page, the ability on SKILLS, and there is
  a bar for the HP. **A** on a moves page opens power, accuracy and description beside
  the list. IVs, EVs, the Pokédex, the relearner, contest moves and the alpha mark work
  as before, with the same buttons.
- **The move relearner looks like the summary's moves page**, with the category in the
  header, one dot for each category that has moves and SELECT for contest data. Same
  buttons.
- **The IV/EV editor has the same look**: the Pokémon in a ball, the six stats in a
  table with the chosen row on a band, and dots for the party. Same buttons.
- **The main menu and the name keyboard have the same look**, in the COLOR and DARK UI of
  your save. CONTINUE shows name, time, Pokédex and badges in one block; the question and
  the keys are on the keyboard screen. Same buttons.
- **The screen where you pick words has the same look** (letters, the phrases of the
  Battle Tower, the interview at the Day Care): slanted slots for the phrase, groups,
  letters and words on a list under it, in every COLOR and DARK UI. The list opens at
  once, and the fifth row of a letter is no longer hidden under it while you fill it.
  Same buttons.
- **The Pokédex has the same look**: flat pages without the grid, slanted titles, the
  page tabs in the same header as the other menus, in every COLOR and DARK UI. The
  list, the search and the entry pages keep their layout and buttons.

### Fixed
- **NICKNAMES off: no question at all after a catch.** It was written on screen for a
  moment before going away by itself. Compulsory nicknames of the Nuzlocke still ask.
- **After a catch with a full party, the Yes/No box goes away with each answer**: it
  stayed over the battle while you read where the Pokémon had gone.
- **Long contest descriptions in the summary** ran out of their box and were cut.
- **Sacred Ash in the SWSH party menu:** the large picture, the name and the item
  stayed on the first Pokémon healed. They now follow the one that is recovering.
- **Fog on the water at night:** the Pokémon you surf on, the wild ones in the water
  and the reflections were almost white when the fog was already there. They now
  look like the rest of the scene, and splashes and grass shine less at night.
- **The GS Ball is now a Key Item**, as in Crystal: it cannot be thrown, sold or tossed,
  so Kurt always finds it. In an old save it moves to the KEY ITEMS pocket by itself, and
  the Pokémon you caught with it keep their Ball.
- **S.S. Aqua, the lost granddaughter:** the grandfather was called SAILOR in the
  corridor and had no name in his cabin, and the girl was a TWIN. They are GRANDPA and
  LITTLE GIRL everywhere. The captain no longer says two lines in a row.
- **Name plates:** after a trip that starts from a talk (a ship, a guide), the first
  scene of the new map no longer shows the name of who you were talking to before.
- **Forest Creatures** without a GS Ball no longer sends you to Kurt, who had nothing
  to say: it tells you how to find another one.
- **Forest Creatures** of an old save is completed also when the Spiky-eared Pichu is at
  the Day Care, not only in the party or in the PC.

## 2.0.6.PLUS.20

### Added
- **Your Pokémon fights on the map.** With OVERWORLD CATCH on, tap **L** to
  switch from the Ball to the Pokémon that follows you, then press **R** in
  front of a wild one, up to 5 tiles away: it runs there and the two fight
  without a battle screen, while you keep walking.
  - **It wins:** the wild Pokémon is gone and yours earns a third of the usual
    Exp., at the cost of up to 25% of its maximum HP.
  - **It loses:** it comes back with a sad face and half of its maximum HP less,
    never below 1.
  - A note at the top of the screen says what happened: Exp. and HP, a new
    level, a move the Move Relearner can now teach, or a defeat. No evolution
    and no new moves on the spot.
  - Shiny, alpha, roaming and outbreak Pokémon are left alone, and so are the
    Pokémon of the story.
  - **Another wild Pokémon touches you or your Pokémon** while they fight: it
    becomes a real **double battle**, your first two Pokémon against both, with
    the HP lost so far. With only one Pokémon able to battle, a normal one.
  - In a Nuzlocke a win uses up the area's encounter, a defeat does not; the
    double battle does.
  - Everything else: [FAQ](docs/plus/FAQ.md#catching-on-the-map).
- **The old Elite Four**, four new quests after the 16th Badge: **Lorelei's Watch**,
  **The Nameless Grave** (Agatha), **The Hundredth Defeat** (Bruno) and **The First
  Scale** (Lance). Somebody tells you a story, somebody else has a keepsake to
  bring back, and at the end each of them battles you with the Pokémon they had in
  Red and Blue (Lv. 70-76) and gives you an **Egg that is always shiny**:
  Lapras, Gastly, Machop, Dratini. The Eggs keep their species with the
  randomizer on. Their Pokémon cannot be caught with the TcloneR. The battles
  against Bruno and Lance at the League do not change.
- **Five stories of Heart & Soul are now in the Quest Book**: **Forest Creatures** (the
  GS Ball, Celebi and the Spiky-eared Pichu), **Sinjoh Tour**, **Alola Tour**, **Baoba's
  Business** and **Bill's Grandpa**. They open by themselves the first time you talk to
  Kurt with the GS Ball, to Meara, to the Route 13 captain, to Baoba (his call in Fuchsia
  City) and to Bill's grandpa, and show each step until the end. Old saves find them at the
  right step. **Sinjoh Tour** also lists its sixteen Plates: once you have met Steven at
  the ruins, each one still missing shows where it is.
- **Legends & Mysteries**, a new quest, last in the story order and open from the
  start: the 29 legendary and mythical Pokémon you can catch, ticked as they enter the
  Pokédex as caught (those of an old save count). Once you are the Champion, each one
  still missing shows where it is, and nothing else.
- **Three delivery quests**: **The Famous Soup** (a cook in the Azalea Pokémon
  Center), **A Sea of Milk** (the owner of the Olivine Cafe) and **Friends in the
  Woods** (a Bug Catcher at the south gate of Viridian Forest). Bring what they ask
  for and get a prize; with a full Bag the prize is kept for you.
- **Six more quests around Johto and Kanto:**
  - **The Moon Dance** (Mt. Moon Square, at night): Amy studies the Clefairy.
    Bring what she needs and spy on their dance from behind the trees: Crystal's
    dance, with four Clefairy around the doll. The corner east of the square is now a hidden
    clearing behind two big trees; the small trees around it hold no Pokémon.
  - **Rebuilding Cinnabar** (Blaine): three rounds of materials for his Gym, and
    an Egg of his Magcargo's. Blaine no longer leaves the island for good after
    one talk, and the rematch at the Fighting Dojo stays as it was.
  - **A New Contestant** (Contest lobby, Viridian City), **A Real Clefairy**
    (Fan Club, Vermilion City), **Original Copy** (the Copycat, Saffron City) and
    **The Delivery** (Mahogany Town): somebody wants to see a Pokémon. Show one
    from your party: you keep it. With random wild Pokémon, any of the same type
    will do. The middle two open after the Copycat's lost doll.
- **Help Wanted**: the nurse's Chansey is hurt, and the **Fuchsia City Pokémon
  Center heals nobody until you give her another one** (Routes 12-15 and 47).
  Old saves too: if you lose a battle in the meantime you wake up in Celadon
  City (Vermilion City if you have never been there), or at the last Center you
  used. You can still Fly to Fuchsia. The Chansey does not come back; the prize
  is a Lucky Egg. With the One Type challenge on a type that rules Chansey out,
  or with a party limit of 1, the Center works as it always did.
- **Shadow on the Tower** (Sprout Tower, after Falkner): something laughs on the
  top floor at night. Go and see: a battle, and a Pokémon you can catch.
- **Flickering Lights** (Power Plant, once you are the Champion): something too
  fast to see is after the generators. It fights like a totem Pokémon, with
  every stat raised and Electric Terrain from the first turn; you can catch it.
- **The Deadly Buzz** (National Park): a boy runs round and round the park, and
  what he runs from is close behind. Three Beedrill in a row, with no rest in
  between; only the last one, an alpha, can be caught.
- **The Raging Bull** (Route 39, once the farm's Miltank is well): an alpha
  Tauros has taken over the pasture and charges at whoever comes near. While it is there the
  Miltank stay in the barn and **the farm sells no Moomoo Milk**. You can catch
  it whatever your Badges.
- **Living Fossils** (Pewter City Museum): a scientist who has only ever seen
  bones asks for all five revivable fossils, alive. You keep them.
- **From Zero to 68** (Pokémon Center of the Indigo Plateau): a veteran wants to
  see a Pokémon you met at Lv. 10 or lower and raised to Lv. 68 or higher.
- **A Shining Memory** (National Park): a photographer looks for a shiny Pokémon
  you caught yourself. Gyarados, Eggs and gifts do not count, and he says so.
- **Stubborn Magikarp** (Lake of Rage): a fisherman believes in Magikarp. Show him
  one at Lv. 50 or higher.
- **A Mighty Flash** (Olivine Lighthouse, once Amphy is well): a sailor would like
  to know another Ampharos, raised by its Trainer.
- **Contest Star** (Contest lobby, Viridian City): a judge wants to see a Pokémon
  with a Contest ribbon; the prize is the scarf of its category.
- **A Shadow in the Fog** (Route 25, after Bill's Grandpa): the old man has a story
  about a song that comes from the sea. Spend a night on the cape with him: a scene,
  and an alpha you can catch whatever your Badges. If it goes wrong, talk to him again.
- **The Mahogany shop sells Tiny Mushrooms**, once Team Rocket is gone.
- **The story order of the Quest Book is new**, with every quest at the place where
  you meet it: Johto, eastern Kanto, western Kanto, what opens after the 16th Badge.
  Favorites and **NEW** marks of an old save stay on the same quests.
- **Four items on SELECT** instead of two: **REGISTER** in the Bag asks for a
  direction, and the **SEL** badge shows which one an item is on. A tap on SELECT
  uses the last one (red badge). **Hold SELECT** for the **item wheel**: choose
  with the D-pad, let go to use it, B closes. It follows DARK UI and COLOR, like
  the Ball / Pokémon selection. The two items of an old save stay: the one on
  "tap" is up, the one on "hold" is right.
- **Dojo Leaders**, a new quest: after the voyage to Kanto the Quest Book tells
  where each of the 16 Gym Leaders is waiting to be invited to the Fighting Dojo
  for rematches. Leaders already invited count.
- **`FAST TRANSITION`** (Options, BATTLE; OFF by default) (#230): a short fade in
  place of the flashes and wipes before a battle. Gym Leaders, the Elite Four and
  the rival keep theirs.
- **Catch'em all in Kanto!** (#223): once you are the Champion, Al asks for Kanto too,
  **39 areas** (routes, cities with Pokémon on the water, caves, the Safari
  Zone, Mt. Silver), with its own quest in the Quest Book, the same prizes per
  area, calls on the Pokégear and, for the whole of Kanto, a **partner
  Pikachu** (Lv. 5, all IVs 31) and a Gold Bottle Cap.

- **`DYNAMIC WEATHER`** (Options, OVERWORLD; OFF by default): the weather changes
  with the place and the hour, on the map and in battle. Clear sky, drifting
  cloud shadows, overcast, fog, rain, storms and, rarely and only by day, harsh
  sun. It changes when you move to another map, and lasts through a save. All of
  Johto and Kanto has a climate of its own: Azalea Town is rainy, Lavender Town
  and the Ruins of Alph misty, the open sea stormy, and it snows only around
  Blackthorn City and Mt. Silver. Places with their own weather keep it. Where, when
  and what it does: [FAQ](docs/plus/FAQ.md#dynamic-weather).
- **End credits**: two pages for the people behind the ideas of the item wheel
  (aarant, GruntLucas, Pokabbie, Jaizu, je19921) and of the dynamic weather (jtebbe,
  Kurrokin, je19921).

### Changed
- **New look for the Ball / Pokémon selection** at the bottom left of the map: a
  round window with the picture of the selected Ball or of your Pokémon, its name
  under it on a tab like the Start menu's, and how many Balls are left or its
  level. Dots on both sides when **L + Left/Right** has other Balls to pick; a tap
  of **L** drops the ball and brings it back up with the other choice. White or
  black inside with DARK UI off or on, and it follows COLOR.
- **"The Strongest of All" is now two quests.** **Cody** (Cherrygrove) takes
  care of Johto's 20 routes, **Cara** (Vermilion) of Kanto's 18, each with their
  own Quest Book entry, Pokégear number and calls; a Bottle Cap every fifth prize
  (Cody) or every third (Cara), and a Gold Bottle Cap at the end; then a **shiny Larvitar** (Johto) or a
  **shiny Dratini** (Kanto). Prizes already collected stay collected.
- **The DexNav Census is now "Catch'em all in Johto!" and covers the whole of
  Johto** (#223): besides Routes 29-46, now
  also Routes 26, 27, 47 and 48, the caves, towers and forests (one entry each,
  all floors together), the Safari Zone and the cities with Pokémon on the
  water: **48 areas**, each with its own Exp. Candy and Bottle Cap, and a Gold
  Bottle Cap every sixth prize. Old saves keep the prizes already collected;
  whoever had closed the census can collect the new areas' prizes, but not the
  final one again.
- **The world notices what you did**: 22 townspeople have something new to say
  after the Radio Tower, the League, the Kanto League or Red, and 13 Gym
  Leaders greet the Champion in their Gyms.
- The **Shiny Genome** (Viridian City) costs 30,000 instead of 1000.

### Fixed
- **DexNav search with L + R**: its window came up with the background and the
  text half erased.
- **Hard-to-read panel and notes after a call**: once Elm, Mom or anyone else in
  the story had called on the Pokégear, the Ball panel and the notes at the top
  of the screen kept the call's colors (blue on blue with the dark UI) until the
  next message.
- **Lines of dialogue nobody could read**: in 18 maps a line was printed below
  the message box. Also a few typos and doubled words.
- The description of the train Pass no longer runs out of its window.
- The totem Alolan Raticate belongs to the Alolan forms, not to Kanto's.

An audit of the challenge modes against each other (Nuzlocke, randomizer, IVs
and EVs, level cap, One Type, TcloneR, overworld Pokémon).
- **LEVEL CAP:** in the SwSh party menu several Rare Candies at once went past
  the cap, and one Exp. Candy could use up the whole stack. An Exp. Candy used
  on a Pokémon already above the cap took its levels away.
- **PLAYER EVs: NO** did not stop the vitamins in the SwSh party menu.
- **Nuzlocke:**
  - After a defeat an Egg could be overwritten, or stay behind an empty slot,
    and losing a battle fought with a partner replaced the first Pokémon even
    if it was alive. The Rattata given with an empty PC now has its moves.
  - Southern Island, Birth Island, the Power Plant, the Embedded Tower, the
    Olivine Lighthouse, the Indigo Plateau and the S.S. Aqua shared their
    encounter with other areas: each has its own.
  - EASY: Revives no longer work in battle, as its description says.
  - Compulsory nicknames win over NICKNAMES OFF for wild catches too.
- **Randomizer:**
  - The DexNav lists and finds the randomized Pokémon with MAP SEEDED; without
    it, or with CHAOS, every encounter is drawn anew and the list is empty.
  - Alphas are the randomized Pokémon of the area too.
  - With random items and CHAOS, a quest prize could remove items from the bag.
  - The "Catch'em all" quests are closed with CHAOS, which has no fixed areas.
  - A random evolution by trade no longer changes the Pokémon's level.
  - Random types no longer give Fairy with ADD FAIRY TYPE off.
- **TcloneR:** a caught Pokémon follows PLAYER IVs and PLAYER EVs, and never has
  more than 510 EVs (TRAINER EVs EXTREM gave 1008).
- **One Type Challenge:** the block of one wild battle no longer stays on for the
  Trainer or scripted battle after it.
- **One Type Challenge with the TcloneR:** cloning a Pokémon of the wrong type with
  a full party offered to swap it in, then sent **both** Pokémon to the PC and left
  an empty first slot. It now goes straight to the PC.
- **Poison that is survived** no longer gives 65,535 HP to a fainted Pokémon.

## 2.0.6.PLUS.19

### Added
- **IV and EV editor, from the black belt in Saffron City.** Side quest
  "Hyper Training" now goes on after the Gold Bottle Cap: for **100,000 once**
  the black belt edits the **IVs and EVs** of any Pokémon (any level, Eggs
  excepted), free for good, on a full-screen editor (±1, ±10, Max, 0; EV caps
  252 per stat and 510 in total, IV 31; HP lost is kept when the HP EV changes).
  Paying closes the quest and **ends the Hyper Training**, which the editor
  replaces; a save that had the quest finished sees it open again at the
  payment step, and the cap is not given twice. With the challenge option
  **PLAYER IVs** on, there is no Lv. 100 step: he asks for the 100,000 at once
  and edits **EVs only**; if the option goes back to normal after paying, show
  him a Lv. 100 Pokémon once (no cap this time) and the IVs open too. A
  stat that was Hyper Trained shows its IV as 31 in blue, and editing it turns
  the Hyper Training of that stat off. With the editor handling IVs the Bottle
  Caps are useless, and he says so (they sell for 10,000 and 30,000). The
  **PLAYER EVs = NO** challenge holds here too: until Red is beaten the EV
  column is locked (IVs only), and with the IVs locked as well he turns you away.
  The editor is ported from Team Aqua's Hideout's *EV / IV Stat Editor UI*
  (`sandbox` branch of `TeamAquasHideout/pokeemerald`), with the ±10 step from
  Legacy Enhanced's version; the screen has no graphics of its own and follows
  the light, dark and COLOR themes.
- **Shiny Pokémon on the map** keep sparkling: after the sparkle they appear
  with, a small star rises above their head every second or so, until you
  battle or catch them, they leave or you change map. It follows them in the
  water and grows with an alpha's size; it hides while the Pokémon is inside a
  thrown Ball.
- **TcloneR:** with it in your bag, in the trainer battles where it can take
  Pokémon, a species you have already caught shows a faint ball on the
  opponent's health box (the full ball of wild battles, at half strength), so
  you can tell which ones you still lack. Without the TcloneR, trainer battles
  look as before.
- **DexNav with OVERWORLD CATCH on:** hold **L** and press **R** to start the
  search for the registered species (R alone still throws a Ball). Off the
  bike and not on `L=A`; with OVERWORLD CATCH off, R alone searches as before.
- **Name plates by trainer class:** a trainer's name plate takes the color of
  their class (swimmers sea blue, hikers brown, Team Rocket dark red, and so
  on for 40 classes), in every theme. Passers-by, named characters and the
  story classes (Gym Leaders, Elite Four, Champion, rival, Rocket Admins,
  Frontier Brains) keep the theme's plate, before and after the battle.
- **End credits:** they now open with "Pokémon Heart & Soul PLUS" and seven
  pages for this hack: Marcogn as director, lead developer and playtester,
  Soulgold and Eemeliri, the battle backgrounds (CDRX73, PurrfectDoodle, Ruki,
  Skeli789 and the CFRU team), Team Aqua's Asset Repo (Zatsu, Guille), the
  menus (Mont, pollythadon, PokemonSanFran), the Ride System (Pokabbie, Aio
  Silver, Lucky Capybara) and the wild Pokémon on the map (Bivurnum,
  HashtagMarky, YoDrehDenSwagAuf). Near the end, one page says Claude was used
  to develop the new parts of Plus only, not Heart & Soul or the credited work.
- **Title screen:** under the HEART & SOUL pill there is now a gold **PLUS**
  pill between two Poké Balls, in place of the "+" beside it. The logo and
  both pills are now centred on the lighthouse (they sat a few pixels to the
  left). The version under PRESS START is unchanged.

### Changed
- **Gen 8 type icons:** the 32×16 type icons (Pokémon types, move types and
  the five contest categories) are now the Gen 8-style set drawn by
  **missiri**, with a symbol and a three-letter tag. They show wherever the
  old ones did: summary (info, battle moves, contest moves), HGSS Pokédex,
  DexNav and the move relearner. The in-battle type labels stay text. From
  [Team Aqua's Asset Repo](https://github.com/Pawkkie/Team-Aquas-Asset-Repo)
  (free to use with credit). Closes #214.
- **Shop menu by Mudskip:** the buy screen (Poké Marts, Kurt's Balls and the
  Battle Point shops) has a new panel over a slowly scrolling Poké Ball
  background, in place of the frozen view of the shop around you. With
  DARK UI on, the whole screen is dark, item description, money/BP box,
  quantity, Yes/No and messages included (before, the shop always stayed
  light); without it, it uses warm peach and cream colors derived from the
  same art. The COLOR themes do not change it. From
  [Team Aqua's Asset Repo](https://github.com/Pawkkie/Team-Aquas-Asset-Repo)
  (free to use with credit).

### Fixed
- **Crash with wild Pokémon on the map:** where many effects share the screen
  (surfing in the Violet City pond, with reflections, ripples and Pokémon in
  the water) the game could freeze when a wild Pokémon disappeared to make
  room for an effect. It no longer does; at worst that Pokémon leaves without
  its splash.
- **Name plates in the dark theme:** the name is white with a dark shadow
  again (it was near-black with a white shadow, hard to read). With a dark
  COLOR theme, whose plate is light, the name is dark without a shadow.
  Light themes look the same, and the dialogue text is unchanged.
- **Alpha Hunter:** the quest book now says where the camper is: the
  south-west corner of Violet City, in the pocket by the road to Route 32
  (it only said "Violet City").
- **Dragon's Den:** after Clair gives you the TM in the cavern, your follower
  Pokémon no longer disappears until you change map (it came back only after a
  step in some cases, and not at all after opening a menu or a battle).
- **Throw Master:** with two or three challenges done at once he says "you've
  finished a challenge" once, then hands over every prize.
- **CANDY JAR:** when it creates more than one kind of candy, all of them are
  shown (one page for the first, two per page after that) instead of only the
  first.
- **Party menu (SwSh style):** the grey strip at the top right of the screen is
  gone.
- **Bag:** with the light theme and a COLOR (Gold, Silver, Crystal), the dots
  that show the pocket are visible again (they had the same color as the sky
  behind them). Light without COLOR and the dark theme are unchanged.
- **Move relearner from the summary:** for a Pokémon in a PC box, coming back
  from the relearner (after learning a move or pressing B) shows the same
  Pokémon again, instead of an egg, a Pokémon with random moves or a blue
  error screen.
- **Battle backgrounds:** after the Pokédex page of a newly caught species
  (and after the party menu that follows when your party is full), the new
  backgrounds are no longer shown flipped left to right; the evolution scene
  shows them the right way round too. The old (HnS) backgrounds are unchanged.
- **FAST INTRO:** in the Battle Tower multi battles with a partner, the option
  is now honoured too: with it on, the battle opens like every other one
  instead of showing black bands across the scene. Every other battle already
  skipped the slide: checked on wild, trainer, double and story multi battles,
  after changing the option and after saving and loading.
- **Battle animations:** Moonblast, Moonlight, Discharge and the other moves
  that fade the scenery to black or white now cover the whole new background;
  part of it stayed lit as colored bands.
- **Poké Ball flash:** when a Ball opens in battle (on the wild Pokémon you
  throw it at, whether it breaks free or not, and when a Pokémon comes out of
  its Ball) the whole new background now flashes white; blocks of the scene
  stayed visible through the flash, most of all on the sea and the lakes.
- **Surf:** the Pokémon you surf on is now reflected in ponds and lakes, as
  the trainer already was (shiny colors and the larger size of an alpha
  included). Water that never reflected, such as the Lake of Rage, still
  does not.
- **Alpha follower on ice:** its reflection is now drawn like every other ice
  reflection. It used a scaling slot that was not its own, and could reset
  another Pokémon's size when it went away.

## 2.0.6.PLUS.18

### Added
- **New battle backgrounds.** With BATTLE TERRAIN on MODERN, outdoor and cave
  battles use the full-scene art that CDRX73 shared, free to use, as "Usable
  Battle background" on r/PokemonROMhacks: tall grass, beach, sea, lake,
  mountain, path, snow, underwater, brown cave, gray cave and a gray cave with
  a stream. Kanto's mountain routes (3, 4, 9 and 10), whose rock is gray
  rather than Johto's brown, get the gray mountain. The Pokémon stand on the
  platforms of PurrfectDoodle's battle backgrounds (Team Aqua's Asset Repo),
  taken out of their own backdrops, recolored toward the ground around them
  so they do not stand out, and pasted into each scene. Most scenes
  follow the time of day with their own night picture (stars, aurora,
  fireflies), and beach and path also have a sunset one, platforms relit to
  match; the rest show the day picture at sunset. The brown cave with water,
  the volcano cave and the ice cave, which the pack does not have, are its
  caves recolored (the last two toward the colors of the HnS ones). Gym
  leaders, and every trainer inside a gym, fight in the gym of the
  Complete-Fire-Red-Upgrade team (CFRU, via Team Aqua's Asset Repo; red
  walls, Poké Ball platforms); Blackthorn and the Seafoam Islands keep their
  volcano cave. The Elite Four, the Champion and the Battle Tower fight in the same
  gym, tinted to the color HnS gives each room (purple for Will, green for
  Koga, yellow for Bruno, teal for Karen, deep purple for Lance, lilac gray
  for the Battle Tower). Other buildings and the sky keep the HnS
  backgrounds. OLD still shows the original ones. Credits: CDRX73 (scenes),
  PurrfectDoodle with Zatsu and Guille, from RavePossum and Ruki (platforms),
  and the Complete-Fire-Red-Upgrade team, Skeli789 and the CFRU-expansion
  contributors (gym).
- **Name plates for passers-by and Trainers** (first step). Talking to a
  passer-by shows their role in the plate above the message box (45 roles:
  FISHERMAN, LASS, NURSE, CLERK, OLD MAN, SCIENTIST, BUG CATCHER, ROCKET…),
  on every line of the conversation. Trainers show
  their name only (JOEY, not YOUNGSTER JOEY) when they challenge you, after
  the battle and when you talk to them again. PROF.ELM shows his name in
  his lab. Signs, items on the ground, Pokémon and lines like "obtained the
  item" or "registered in the POKéGEAR" have no plate.
- **Name plates for the Johto characters.** PROF.ELM, PROF.OAK, the rival
  (with the name you gave him, and "???" until he shows his TRAINER CARD),
  the eight Gym Leaders, the Elite Four and the Champion, EUSINE, KURT, BILL,
  MOM, the Team Rocket executives and the Kimono Girls show their name on
  every line, in cutscenes too. The "NAME:" written in front of their lines
  is gone, since the plate says it.
- **Name plates for Kanto and the post-game.** BROCK, MISTY, LT.SURGE, ERIKA,
  SABRINA, BLAINE, BLUE, GIOVANNI, JANINE, STEVEN, SCOTT, DAISY, MR.FUJI,
  SAMSON, LOOKER, MARY, RED and the COPYCAT show their name on every line,
  in cutscenes too (Route 22, Tohjo Falls, the Sinjoh lab, the Rocket
  infiltrators' prize scene). The "NAME:" in front of their lines is gone.
  The "received the BADGE" line of every Gym (Johto too) has no plate.
- **Name plates, last round.** BUENA, the Radio Tower DIRECTOR, BEN, the
  Kimono Girls of the Ecruteak dance theater (ZUKI, NAOKO, MIKI, SAYO, KUNI),
  the twins and the couples of the Gyms, the weekday siblings (MONICA,
  TUSCANY, WESLEY, ARTHUR, FRIEDA, SANTOS, SUNNY), the Bug-Catching
  Contest, the Battle Frontier staff and brains, CLAIR and the ELDER in the
  Dragon's Den, STEVEN, SAMSON and EUSINE in their scenes show their name.
  Trainers who challenge you from a script of their own (KEVIN, TULLY…)
  show their name and not their class before the battle.
- Fixed: "received the Pokémon", "transferred to the PC", Battle Frontier
  prizes, Battle Points and symbols, and "registered" lines no longer carry
  the name of whoever was talking; the Theater and Radio Tower 5F lines
  after a battle no longer show the name of the beaten Grunt.

## 2.0.6.PLUS.17

### Added
- **Options: COLOR.** In the general tab, right after DARK UI: DEFAULT (the
  colors of today), GOLD, SILVER or CRYSTAL, each light or dark as DARK UI
  says. So far it colors the message box and the name plate above it,
  signposts, the YES/NO box, the save window, the debug menu and every menu
  drawn with FRAME TYPE 1, including the small menus of the BAG and the
  party; the other 19 frames keep their own colors and only their inside
  follows the theme. In battle it colors the message box, the command and
  move boxes and their cursor, the move description, the level-up box, the
  ability pop-up, the MOVE INFO and last-ball tabs and the health boxes of
  both BATTLE UI skins; the HP and EXP bars keep their colors. The pause
  menu strip, the BAG screen (with a theme it no longer follows the player's
  gender: pink and blue give way to the theme) and the Quest Book follow
  too, and so do both PARTY MENU styles (background, panels and the
  Pokémon's boxes; fainted boxes stay red and, in the CLASSIC menu, the
  partner and "picked for Switch" boxes keep their colors too) and the four pages of the Pokémon summary,
  whose headers keep their own color so the pages are still easy to tell
  apart. With GOLD a
  shiny Pokémon's health box is ruby, since the normal ones are already
  golden; with SILVER and CRYSTAL it stays gold. The Pokédex (list, info,
  stats, evolution and search pages), the OPTIONS and CHALLENGE menus, the
  move relearner windows and the DexNav screen follow too, and so do the
  dialogs of the PC (the pop-up menu, the messages and YES/NO of the box
  screen; the box wallpapers and panels keep their colors). The Pokégear
  and the Fly map keep their own look.
- **FRAME TYPE 21**, a nod to Game Boy Color Gold and Silver: a double square
  line. It is the only frame that also changes the message box (same double
  line). It takes the COLOR theme (lines and the gap between them) and, with
  DEFAULT, neutral grays.

### Changed
- The HGSS **Pokédex** now follows DARK UI at runtime (before it was a
  compile-time switch, always off). With DEFAULT it uses the dark palettes
  the code already had: the red header and buttons turn gray, the page body
  stays light.
- **DARK UI** now also darkens the background of the CLASSIC party menu,
  which stayed light gray under a dark message box, and the portrait
  background of a shiny Pokémon in the summary, which stayed light.
- **Summary:** the START badge of the move relearner tag ("START RELEARN",
  battle moves page) is now gray with white letters, like the START, L and R
  badges of the skills page, instead of black and white.

### Fixed
- **Summary:** on the contest moves page, opening a move with A and closing
  it with B showed the "START RELEARN" tag, although START does nothing
  there. It now shows only on the battle moves page.
- **Catching on the map:** throwing a Ball while the name of the place was
  still on screen (right after leaving a house) recolored the name's pop-up
  until it went away. The pop-up now waits while the Ball panel is open and
  comes when the panel closes, also when you cross into a new place while
  throwing.

## 2.0.6.PLUS.16

### Added
- **Quest Book: "The Journey".** A new quest, always open and first in the
  book, that tells you the next step of the main story, from Prof. Elm's Lab
  to the end of the game: one step per event the story needs, with the place
  and a picture (the steps: Spoilers below). It saves nothing: it reads how
  far the story is, so it is right on an old save too. Its subquests are the
  sixteen Gyms, Johto then Kanto, ticked as you win them.
- **PC: alpha mark.** An alpha Pokémon now shows the same red mark as on
  its summary screen in the top-left corner of the picture on the left of the
  PC, in the boxes and in the party, also while you carry it. (#165)
- **Options: ALPHA SIZE.** In the overworld tab, BIG (the default) or
  NORMAL: your own alpha Pokémon, following you or carrying you (Surf and
  the Ride Capsule, on land, swimming or flying), are drawn 1.5 times as big
  or at their real size. Wild alphas on the map stay big. An alpha ridden
  with the Ride Capsule is now drawn big too, with you sitting on its back.
- **Quest Book: story order.** The second order of the Quest Book (START,
  next to A-Z) now follows the story, the way you meet the quests, instead of
  the order they were written in. Favourites stay on top.

### Changed
- **Catching on the map:** tapping L no longer switches to sending out a
  Pokémon; L is only for the Balls (hold it to see the panel, L + Left/Right
  to pick one). (#170)
- **Surf:** with AUTORUN (SURF) on and OVERWORLD CATCH on, holding B while surfing
  is now a slow, silent glide, as B is on land with AUTORUN on: wild
  Pokémon on the water no longer hear you coming (they can still see you).
  With AUTORUN (SURF) off B is still the faster speed. (#149)
- **Quest Book:** "Johto Badges" and "Kanto Badges" are gone: The Journey
  has the same Gyms as its subquests.
- **Critical captures** can now happen without the Catching Charm too, on
  1 throw in 100, in battle and on the map; the charm makes them ten times
  likelier (1 in 10). The chance is the same for every Pokémon, Ball and
  Pokédex count, so they help the hard catches most: one shake decides the
  catch instead of four. Before, they needed the charm, and depended on the
  Pokédex count and on how easy the catch already was.
- **Options and Challenges: ON is always on the left.** Every ON / OFF row
  now lists ON first and OFF second; about twenty rows showed OFF / ON. Only
  the screen changes: your settings stay exactly as they were (issue #159).
- **The critical capture animation means a critical capture.** A Ball
  thrown in battle at a species already caught no longer shakes once in the
  air after a normal catch: the animation shows only when the critical roll
  came up (issue #150).
- **Alpha Pokémon: one stat animation at the start of the battle.** When an
  alpha's aura flares to life, its five stats now rise with a single
  animation, as a move that raises several stats does, instead of one
  animation per stat (the message was already one). (#169)
- **Dark theme: a shiny Pokémon's HP box can be told apart again.** Its body
  is now dark bronze under the gold border, instead of near-black with only
  two thin gold lines; the text stays as readable. On the Gen 3 box the
  diagonal tail is gold too. Normal boxes and the light theme are unchanged.
  (#146)

### Fixed
- **Wild Pokémon on water popping in and out.** While surfing, one of the
  Pokémon on the water was replaced about twice a second instead of every six
  seconds, so they kept diving and resurfacing before you could get close.
- **TcloneR against two Trainers at once.** When two Trainers spotted you
  together and the battle ended with a TcloneR catch, the Trainer you robbed
  spotted you again right away, and the one whose team you had beaten
  battled again when talked to. Now the beaten one counts as beaten and pays
  their prize money at the end of the battle, and the robbed one waits, as a
  single robbed Trainer does: they challenge you again only if you talk to
  them or after you leave the area. (#177)

<details><summary><b>Spoilers:</b> what The Journey covers</summary>

- In Johto, besides the Gyms: the Slowpoke Well, the red Gyarados and the
  Rocket hideout, the Radio Tower, the Kimono Girls and Ho-Oh or Lugia,
  the Elite Four.
- In Kanto: the ship, the Power Plant and Misty's date on Route 25 (Misty is
  not at her Gym until then), the eight Gyms, Blue, and Red at the summit of
  Mt. Silver. Once Red is beaten the quest stays complete.
- Where the game leaves the order free (the Kanto Gyms, Chuck and the
  medicine for Ampharos), the book shows the first one not done yet.
</details>

## 2.0.6.PLUS.15

### Added
- **Riding Pokémon (PokeRide).** With the new key item, the RIDE CAPSULE,
  you get on the first rideable Pokémon of your party and go faster, the
  faster the higher its base Speed. L and R switch mount. Kanto badges
  unlock more: 2 to jump up ledges, 4 to swim (waterfalls too, see the FAQ),
  8 to fly over the map you are on with B. The Capsule is given in Kanto; how,
  and the details, are in the FAQ under "Riding Pokémon". Ported from
  [EE-Ride-System](https://github.com/silversisama/EE-Ride-System) (Pokabbie's
  Emerald Rogue, with Aio Silver and Lucky Capybara's adaptation).
- **Side quest "Rocket Infiltrators"**, in the Quest Book: fifteen Team Rocket
  grunts hide among the people of Kanto, and you unmask them one by one in battle.
- **"Added to the Quest Book" banner.** Accepting a side quest now shows a
  note at the top of the screen, "“<quest>” was added to the Quest Book!",
  with a short jingle; A or B closes it. Every side quest that is accepted from
  someone has it; The Johto Pokédex, which opens by itself, does not.

### Changed
- The side quest "The strongest of all" is now spelled "The Strongest of
  All", like the other quest names.

### Fixed
- **Classic party menu: a Pokémon's level could drop after learning a TM.**
  After an Exp. Candy that gave no level, teaching a move to another
  Pokémon that already knew four, through the summary to forget one, set
  that Pokémon's level to the candy one's (e.g. Lv. 38 → 21, stats
  unchanged). The SwSh menu was already right.
- **SwSh party menu: moving the Pokémon you surf on** to another slot made
  a different Pokémon appear under the player. Now it stays the same one,
  as in the classic menu.
- **SwSh party menu, Battle Frontier entry:** it now follows the
  FRONTIER BANS option and the held-item rule of the Battle Pyramid, as the
  classic menu does.
- **SwSh party menu, catching with a full party:** a Pokémon that knows an
  HM can no longer be sent to the PC to make room, as in the classic menu.
- **SwSh party menu: Dive without the badge** now says that a new badge is
  needed, as in the classic menu, instead of "Can't use that here".
- **SwSh party menu: Milk Drink or Soft-Boiled in the Union Room or during
  a link** showed leftover text instead of "Can't use that here".

<details><summary><b>Spoilers:</b> Rocket Infiltrators: who gives it, where, the fifteen places and the prizes</summary>

- **Side quest "Rocket Infiltrators"**: Looker, an investigator on Team Rocket's
  trail, finds you in **Lavender Town** once you are the Champion. A report speaks of
  about fifty Team Rocket agents slipped into Kanto disguised as ordinary people: Looker
  catches most of them, fifteen are yours, and your fifteenth is the fiftieth and last.
  After each one he says how many are left, and the Quest Book keeps the count. Your
  fifteen are in **Pallet Town, Viridian City, Pewter City, Cerulean City, Vermilion
  City, Celadon City, Saffron City, Fuchsia City, Cinnabar Island, Route 2,
  Route 5, Route 11, Route 15, Route 22 and Route 25**. Talk to a grunt and,
  still in disguise, it says something about its town or route that is not quite
  right; then it unmasks and challenges you. After the battle Looker appears beside
  you and takes the grunt away with his Abra's Teleport: that grunt does not
  come back. Their Pokémon cannot be caught with the TcloneR.
- **Prizes**: Looker pays after the 5th, 10th and 15th grunt: 2 Nuggets, 3
  Nuggets and 2 Big Nuggets. With a full Bag he keeps the prize, and the next
  grunt, or Looker in Lavender Town, gives it to you.
</details>

## 2.0.6.PLUS.14

### Added
- **Alpha Pokémon on the map** (with OVERWORLD CATCH on): about 1 in 20
  visible wild Pokémon comes out as an alpha, drawn half again as large,
  10 levels above the area and always aggressive. How far it sees and hears
  you grows with your badges: 2 tiles with up to 3 badges, 4 with 4-6, 7
  from the seventh on, so early on it is easy to run from. Each map has its own list of up to 3 species that
  can be alphas, some of them evolutions not found there otherwise (which
  ones: Spoilers below); a species of the map's table keeps its time of
  day. At most one
  alpha per map: once you have met it (battled, caught or run away), no
  other comes out until you leave the map. Alphas also swim on water, with
  their own list per map (fishing species included, by their time of day)
  and counted apart from the land one. Never in the Safari Zone or the
  Bug-Catching Contest. An alpha can be shiny.
- **Alphas in battle and caught.** An alpha starts the battle with its aura
  flaring, +1 Attack, Defense, Sp. Atk, Sp. Def and Speed, like a totem. It
  can only be caught up to a level that grows with your badges: the level
  cap plus nothing with up to 3 badges, plus 8 with 4-6, plus 12 from the
  seventh on, and any alpha once you are the Johto Champion. Above that a
  Ball thrown in battle is refused with a message and stays in the bag, and
  one thrown on the map bounces off (it comes back to the bag, a note says
  the alpha is too strong) and the alpha charges; you can still beat it or
  run. A caught alpha stays an alpha for good, in the party and in the PC:
  it has its Hidden Ability (if the species has one) and one move it would
  not learn by level, an egg move or else a tutor move, in a free move slot
  or else in place of its last move. With ARCEUS FORMULAS on, catching one on the map is harder, as
  in Legends: Arceus (its rank counts 4 higher). Old saves are not touched:
  none of your Pokémon becomes an alpha.
- **A caught alpha shows it.** A red α in the top left corner of its picture
  in the summary, on every page, in the light and the dark theme. With an
  alpha in the lead, the Pokémon following you is drawn half again as large,
  like a wild alpha; it goes back to its size when you change the lead.
  Surfing on an alpha, the Pokémon you ride is drawn half again as large too.
- **Alpha Hunter**, a new quest with rewards for catching 1, 5, 10 and 30
  alphas. Every alpha you catch counts, also the ones caught before the
  quest starts. In the quest book from the first talk (who and where:
  Spoilers below).
- A DexNav search no longer makes the map's alpha disappear (it would not
  have come back until you left the map).
- **Move relearner: change category inside the screen.** Left/right and L/R
  now cycle through Level up, Tutor, Egg and TM moves without going back to
  the summary screen; categories with nothing to teach, or not paid for yet,
  are skipped. The side arrows only show when there is another category to go
  to.
- **Move relearner: SELECT shows the contest data** (category, appeal and jam
  hearts) and back; a box in the bottom-left corner says what SELECT switches
  to. The message box moved right to make room for it.
- **Move relearner: the title names the category** (LEVEL-UP, EGG, TM or
  TUTOR MOVES), and the move type and contest category are the summary's
  coloured icons instead of words.
- **Summary: Start just opens the move relearner.** The tag on the moves page
  is "START RELEARN" again: L/R no longer pick the category there, the
  relearner opens on the first one with moves and changes it itself. The tag
  no longer shows while choosing a move to forget, where Start did nothing,
  and it is readable the first time the summary opens with the dark theme
  (it used to borrow the colours of the previous screen).
- **FAST WEATHER** (Options, BATTLE tab, from Soulgold, issue #109): with
  ON, weather that goes on no longer shows its message and animation every
  turn ("The sunlight is strong."). The message when the weather starts and
  ends, sandstorm and hail damage and the weather abilities stay. OFF by
  default, and older saves read OFF.

### Changed
- **One battle message for several stats** (from Soulgold, issue #109): when
  a move raises or lowers more than one stat of the same Pokémon, a single
  line names them all, "Gyarados's ATTACK and SPEED rose!", instead of one
  line per stat; with the five main stats it says "all stats". It covers
  the multi-stat moves (Dragon Dance, Shell Smash with one line for the
  drops and one for the raises, Coil, Quiver Dance, Bulk Up, Calm Mind,
  Cosmic Power, Growth, Shift Gear, Geomancy, Victory Dance, Fillet Away,
  Tickle, Noble Roar, Venom Drench, Memento, Parting Shot, Curse, Stockpile,
  Octolock, Superpower, Close Combat, V-create, Coaching, Decorate, Gear Up,
  Magnetic Flux, Rototiller, Extreme Evoboost), the all-stat boost of
  Ancient Power and its kind, Commander, Battle Bond, Opportunist and the
  boost of alphas and totems (one line instead of five at the start of the
  battle). One-stat moves and Intimidate are unchanged. Defiant and
  Competitive still trigger after each drop: their holder's drops are shown
  one at a time. A drop stopped by Mist, Clear Amulet or an ability is
  announced after the drops already shown, naming the right stat. A stat
  that cannot go higher or lower is still announced where it was before
  ("…'s SPEED won't go any lower!" with Curse). A long
  list wraps between stat names and never runs out of the message box.
- **Blackthorn's Move Tutor no longer takes Heart Scales**: level-up moves
  are relearned for free from the summary (Start on the moves page), so
  paying a Heart Scale for them made no sense. He now explains where to find
  them, and points to the Egg Move Master for egg moves.

### Fixed
- **"Won't go any higher/lower" names the right Pokémon** (issue #123):
  Superpower used at Defense −6 said "The opposing X's DEFENSE won't go any
  lower!" about the foe, and Spicy Extract on a foe already at Attack +6
  said "won't go any higher" about the user. The line now names the Pokémon
  whose stat is at its limit, also for Tera Blast Stellar, Aromatic Mist,
  Syrup Bomb and Opportunist. Close Combat still shows no line for its own
  drops, as before and as in the official games.
- **Stat messages around Defiant and Competitive**: when one of their drops
  came after another stat change in the same move, the battle went on with
  that other change's details after the messages (no visible effect in
  today's moves; it could have misnamed a stat in a later message). The
  same safeguard now holds when a stat drop from a move's side effect hits
  a Defiant or Competitive Pokémon.
- **Shadow of an alpha**: on bare ground the shadow of an alpha drawn half
  again as large sat a tile below it, under the player for an alpha
  follower. It is now at its feet.
- **Reflection of an alpha follower**: next to water its reflection showed up
  as a stray blob up and to the left of it. It now sits under the follower
  like any other.
- **Move relearner with many TMs**: a Pokémon that can learn more than 60 of
  the TMs in your bag (Mew with all 100) made the TM page overflow its list
  and crash the game. The lists now hold up to 100 moves, and the build
  checks that TMs, tutor moves and level-up moves always fit.
- **Egg moves on every stage of the line**: the EGG page of the move
  relearner now lists the egg moves of the Pokémon's own form and of every
  form below it, without repeats. Before, only the baby form's were shown
  (Snorlax missed Fissure and Power-Up Punch, Marill the ones of its own).

<details><summary><b>Spoilers:</b> alphas that are evolutions, Alpha Hunter</summary>

- 17 alpha species are not in their map's wild table, among them Tyranitar
  on Mt. Silver 3F, Rhyperior in Victory Road B2F and Gengar on Tin Tower
  9F. 16 maps with wild Pokémon have no alpha, among them Sprout Tower,
  Slowpoke Well, Ice Path B4F, Tin Tower 3F-6F and the Rocket Hideout.
- Alpha Hunter is given by a camper by the road to Route 32 in Violet City.
  Rewards: 10 Ultra Balls at 1 alpha, a Gold Bottle Cap at 5, 2 Big Nuggets
  at 10 and a Master Ball at 30; skipping a step gives them all at once.

</details>

## 2.0.6.PLUS.13

### Added
- **Thirteen new side quests**, written for this fork: Throw Master, Ninja
  School, Eevee in the Sun, Hyper Training, Oak's Starters, The Johto Pokédex,
  Type Collector, Kurt's Balls, Unown Report, Egg Survey, Safari Challenge,
  DexNav Census and The strongest of all. Each one goes into the quest book
  once you find it; who gives it, where and what it pays are in the spoilers
  below.
- **Quest marks**: the "!" bubble Trainers show when they spot you, in red,
  stays over every character who has one of the side quests above to offer,
  until you accept it; a blue one while a prize waits to be collected from
  them.
- **Bottle Cap seller**, for Hyper Training, late in the game.

<details><summary><b>Spoilers:</b> the thirteen side quests, the prizes and the Bottle Cap seller</summary>

- **Side quest "Throw Master"**: a Camper on Route 36, just outside Violet
  City, sets three tests of Ball throwing, counted from the moment you
  accept: catch 10 Pokémon before they notice you, 5 with a Ball thrown from
  5 tiles away, and 3 while they are on the water (from the shore or from
  Surf). Each test done earns 10 Quick, Ultra or Dive Balls; all three, the
  **Catching Charm**. With OVERWORLD CATCH off only the first test can be
  done: a catch in battle on the first turn with a Poké, Great or Ultra Ball
  counts as unseen. The quest appears in the quest book once accepted.
- **Side quest "Ninja School"**: a student of Janine's, outside the Fuchsia
  Gym, challenges you to start 5 battles by touching a wild Pokémon that has
  not noticed you. Wild Pokémon that saw you first, or that you sent a
  Pokémon at, do not count. The prize is a **Focus Sash**. It appears in the
  quest book once accepted.
- **Side quest "Eevee in the Sun"**: once you have been all the way down Red's
  Path, the old lady of the Celadon Mansion tells of the Eevee she once gave
  to a Trainer and asks to see an Umbreon. Show her one (from your party) and
  she gives you her last Eevee, Lv5, already very fond of you.
- **Side quest "Hyper Training"**: a black belt outside the Saffron Dojo wants
  to see a Lv. 100 Pokémon and gives you a **Gold Bottle Cap** for it. After
  that he does Hyper Training on Lv. 100 Pokémon: the first time free, on
  every stat; then a **Bottle Cap** for one stat, a **Gold Bottle Cap** for
  all of them. He sells no caps. Only with PLAYER IVs at the normal setting:
  with any other he turns you away and the quest stays out of the book.
- **Side quest "Oak's Starters"**: in his lab in Pallet Town, Professor Oak
  tells you what became of the starters Red left in his care. Once you have
  won 3, 5 and 7 challenges of Red's Path he offers you, one at a time, a
  Bulbasaur (Lv. 5), a Squirtle (Lv. 10) and a Charmander (Lv. 5), all with
  OAK as the Original Trainer (ID No. 15196). If you say no he asks again next
  time; with a full party the starter goes to the PC. The quest shows up in the
  quest book once he has told the first story.
- **Side quest "The Johto Pokédex"**: once you are back at the lab with the
  Pokédex, Professor Elm asks how many Pokémon you have caught. At 50, 100,
  150, 200 and 250 Pokémon caught in the Johto Pokédex he hands over 10 Ultra
  Balls, a Bottle Cap, 2 Exp. Candies XL, 2 Bottle Caps and 3 Rare Candies;
  for the whole Johto Pokédex (282), the **Shiny Charm**. Past more than one
  step at once, the prizes come one after the other.
- **Side quest "Type Collector"**: a new aide in Elm's lab studies how
  Pokémon are spread across the types, and asks for your help once you have
  the Pokédex. For every type with at least five
  species caught in your Pokédex (a dual type counts for both, a regional
  form for its own types) the aide gives you a **Bottle Cap**; with all 18 types,
  4 **Gold Bottle Caps**. One line per type in the quest book.
- **Side quest "Kurt's Balls"**: once the Slowpoke Well is done, Kurt in
  Azalea Town challenges you to catch a Pokémon with each of his seven Balls
  (Love, Lure, Friend, Heavy, Moon, Fast, Level), counted from the moment you
  accept, in battle or with a Ball thrown on the map. Each new Ball earns a
  prize: Bottle Caps, 5 Quick Balls, 5 Premier Balls and, with all seven,
  5 **Dream Balls**. One line per Ball in the quest book.
- **Side quest "Unown Report"**: after the Zephyr Badge, a scientist in the
  Ruins of Alph lab asks for help cataloguing Unown forms. At 7, 14, 21 and
  28 different forms caught he gives a **Bottle Cap**; with all 28, a
  **Gold Bottle Cap** and a **Choice Scarf**. Forms you already caught count.
- **Side quest "Egg Survey"**: the grandson of the Day Care couple (Route 34)
  asks for the data of 10 hatched Eggs, counted from the moment you accept.
  At 1, 3, 5 and 7 Eggs he gives a **Bottle Cap**; at 10, the **Oval Charm**.
  It appears in the quest book once accepted.
- **Side quest "Safari Challenge"**: after the Soul Badge, a warden in the
  Safari Zone entrance (Fuchsia City) asks you to catch four Pokémon, one in
  each area: **Beldum** on the beach, **Castform** in the brush, **Bagon** in
  the cave and **Absol** on the mountain (a catch in another area does not
  count). All four earn a **Gold Bottle Cap**. It appears in the quest book
  once accepted, with one line per Pokémon.
- **Side quest "DexNav Census"**: once you have the Pokédex and Elm's lab is
  done, Elm's aide Al wanders outside in New Bark Town and asks you to help
  him survey the wild Pokémon of Johto's routes (29 to 46). Say yes and his
  number goes into the POKéGEAR. A route is done once every wild Pokémon the
  DexNav lists there (grass and water, day and night) is caught in your
  Pokédex; ones you caught before count. When a catch finishes a route Al
  calls you at your next step (one call lists every route it finished), and
  you can call him from the POKéGEAR to ask whether prizes are waiting. Each
  route gives an **Exp. Candy** (XS for the first four routes up to XL for
  the last two) and a **Bottle Cap**, and every sixth prize a **Gold Bottle
  Cap** besides. Once all 18 prizes are collected he gives you the third
  starter of Elm's lab (Lv. 5, it can be shiny; its Poké Ball leaves the lab)
  and one more **Gold Bottle Cap**. The quest book lists the 18 routes.
  With the wild Pokémon randomizer and MAP BASED on, the routes list the
  randomized Pokémon you really meet there; with the randomizer fully random
  there is nothing fixed to survey and Al says so.
- **Side quest "The strongest of all"**: once you have the POKéGEAR, an Ace
  Trainer wandering in Cherrygrove City (and his colleague in Vermilion City)
  invites you to a POKéMON LEAGUE challenge: beat every Trainer on every route
  of Johto and Kanto (38 routes, 171 Trainers). Say yes and their number goes
  into the POKéGEAR. Trainers you beat before count. When a battle beats the
  last Trainer of a route he calls you at your next step, and you can call him
  to ask whether prizes are waiting. Each route gives a held item, collected
  from either of the two: 29 that the game gives nowhere else (Air Balloon,
  Assault Vest, Booster Energy, Choice Band, Eviolite, Heavy-Duty Boots,
  Rocky Helmet, Weakness Policy and more) and second copies of Leftovers,
  Life Orb, Choice Specs, Choice Scarf, Focus Sash, Expert Belt, Light Clay,
  Black Sludge and Loaded Dice; a **Bottle Cap** every fifth prize and a
  **Gold Bottle Cap** with the last. The quest book lists the 38 routes.
- **Bottle Cap seller**: a Hiker in Victory Road, just before the way out to
  the Indigo Plateau, sells Bottle Caps (₽20,000) and Gold Bottle Caps
  (₽60,000) to pay for his trip to Galar.
- **Blue marks early**: Eevee in the Sun and Hyper Training turn blue when an Umbreon or a Lv. 100 Pokémon is in your party.

</details>

- **Critical captures with the Catching Charm**: with the charm in the bag a
  Ball can now land a critical capture, in battle and when thrown on the
  map: a single shake decides the catch. The more Pokémon species you have
  caught, out of all those Heart & Soul has, the more often it happens.
  Without the charm nothing changes.
  EASY CATCH and the Master Ball skip it, as their catch is already certain.

### Changed
- **TcloneR: the Ball always holds on a Trainer's Pokémon**: whenever the
  TcloneR lets you throw (it is in the bag, an ordinary Trainer battle), the
  catch is certain, like a Master Ball: three shakes and it is yours. Wild
  battles are unchanged.
- **Fewer wild Pokémon on the map, renewed more often**: with OVERWORLD
  CATCH on, at most 3 on land (was 4) and 2 in the Safari Zone (was 3);
  water and caves stay at 2. When the area is full one of them is replaced
  every 6 seconds instead of 8, so new faces still come along. A save made
  with more on the map loses the extra one a moment after loading (shiny
  ones always stay).
- **Shiny healthbox under the dark theme**: now dark like the other boxes,
  with a gold border (Gen 3 skin) or gold lines (Gen 4 skin) to tell it is
  shiny. It was a bright gold box under white text, hard to read.

### Fixed
- **FRB on the Gen 4 battle UI**: a frostbitten Pokémon showed BRN on its
  healthbox with the Gen 4 skin (the colour was already the frostbite one).
- **Aspear Berry and Ice Heal descriptions**: they said "defrosts"; in this
  game frostbite replaces freeze, so they now say they heal frostbite.
- **Shiny healthbox on level-up**: for a moment after the level-up flash
  the box of a shiny Pokémon went back to the normal palette.
- **"Already knows four moves" under the dark theme** (SwSh party screen):
  the message box had no frame and its text came out hollow and hard to
  read. Under the dark theme the party screen's messages now use the same
  framed box as every other dark message. The light theme is unchanged.
- **Catch notes**: between one note and the one under it a row of the map
  showed through (the frame's bottom edge ends in transparent pixels). The
  notes now join with no gap, with every frame.
- **Night after the TcloneR scientist leaves**: at night, once he walked off
  (wherever he appears) the whole town stayed darker
  than the night until you went through a door.
- **Unown A caught on the map**: an Unown A met on the map (thrown at or
  walked into) became another letter once caught. It stays an A now.

### Notes
- **Save format 16**: the game now remembers which Unown letters you have
  caught, for a coming side quest. Loading an older save counts the Unown
  already in your party and PC.
- **ARCEUS FORMULAS and one-hit KOs**: checked, not a bug. The damage the
  game deals matches the formula exactly; with Pokémon of the same level a
  neutral STAB move takes 2-3 hits (3-4 with the classic formula) and a
  super-effective one often only 1 from mid game on, as in Legends: Arceus.
  Kept as it is.

## 2.0.6.PLUS.12

### Added
- **Throwing Balls at wild Pokémon on the map**: the third to fifth steps
  of the overworld catching. **R** throws the selected Ball straight ahead, up to 5 tiles,
  at the first visible wild Pokémon on the line. The player holds out an
  arm, the Ball (drawn as the Ball you threw) flies in an arc to where the
  Pokémon stood, opens and draws it in, drops to the ground and shakes up
  to three times. It does not follow a Pokémon that moves: one that has
  walked or run off by the time it lands is missed. If it holds, it clicks
  and the Pokémon is yours without a battle: a banner at the top says so,
  with a short sound, while the game goes on. Catches in a row pile up like
  notes, up to three: the newest lies on top, the older ones peek out under
  it, a strip of paper and its edge each, and they go from the bottom of the pile, each
  about three seconds after it came or to make room for a newer one, and they clear when a message or a
  menu opens. No nickname is asked (the Name Rater renames), except with the
  Nuzlocke's compulsory nicknames, asked once the volley is over. If the
  Ball does not hold, the Pokémon breaks out, notices you and flees or
  attacks as its temperament says.
  - The odds are the battle's own at full HP, **doubled if the Pokémon had
    not noticed you** (see *Sneaking up* below). `EASY CATCH`, the missing
    badge penalty and every Ball's bonus apply as in battle; the Quick
    Ball's bonus is for a Pokémon that has not noticed you.
  - **A Ball is only used up when it catches**: the count in the bag goes
    down when the Pokémon stays inside, not at the throw. A Pokémon that
    breaks out, or a Ball that hits nothing, costs nothing. With nothing on
    the line it flies the 5 tiles and drops; against a wall, a tree, a person
    or the edge of a raised platform it hits it and drops. A Ball lying on
    the ground cannot be walked over. It flies over ledges and over a Pokémon on
    another level. Water and the shore count as one level: you can throw
    from the shore at a Pokémon in the water and from Surf at one on land. A follower
    on the line goes back into its Ball as you throw (the Ball flies over
    it) and comes out again at your next step.
  - While a Ball is out (about four seconds at most) the Start menu does
    not open, and a Pokémon inside a Ball cannot be walked into. A battle
    that starts meanwhile ends the shaking first: a Pokémon still inside
    comes out, and the notes of what was caught wait and show up when you
    are back on the map (also after a message or a menu).
  - You can keep throwing while Balls are in the air (about one every half
    second), as many as the Balls you have. A full party sends the Pokémon
    to the PC. A Ball that arrives at a
    Pokémon another Ball has already hit drops and comes back.
  - The Nuzlocke, Species Clause and One Type rules refuse the throw with
    the battle's messages, and a catch uses the area's encounter. No
    throwing in the Safari Zone, the Bug-Catching Contest or the Battle
    Frontier. Roamers and outbreak Pokémon start their battle instead.
  - **L** switches between Ball and Pokémon; **L held with Left/Right**
    picks which Ball or which party Pokémon (you stand still meanwhile).
    In Pokémon mode R sends that Pokémon at the wild one and the battle
    starts with it in front, from where you stand; your party order does
    not change. With `BUTTON MODE` on `L=A` there is no switching: R throws
    what is selected.
  - **Selection panel**: a small box at the bottom left shows what R will
    use: the Ball's name and how many you have, or the Pokémon's name and
    level. It is up while L is held and for about two seconds after a
    change or a throw, and goes away when a message, a menu or a script
    takes over, and during a DexNav search (whose window is in the same
    place). It uses the message box's frame, so it follows the dark UI.
- **Free flight in the PokeDaisy fork**: the companion-app table
  (`HASEPSYM`) also lists what PokeDaisy 1.6.0's flight needs (the sprite,
  map grid and sound functions, the map connections, the map groups' sizes
  and the heal locations). With the fork's 1.6.0.1 you can take off from the
  MAP tab and fly over the map, fly to a town the scenic way and fly in a
  balloon, a helicopter, a zeppelin or a plane (`FLY ON`). Nothing changes
  in game. The table also says where `ARCEUS FORMULAS` is stored, so the
  fork's PC view can show the stats that option gives (PokeDaisy Hasep
  1.6.1.2).

### Changed
- **Options and Challenges menus reorganised.** The options menu has four
  tabs instead of three: GENERAL, OVERWORLD, BATTLE and SOUND (the first one
  was full at 20 rows). The challenge menu has five: the FEATURES tab is gone,
  its SHINY CHANCE, ITEM DROP and FRONTIER BANS rows are now at the end of MODE.
  Moved between the menus: `CLOCK TYPE` and `ALT SHINY` to Options · GENERAL,
  `EASY CATCH` and `LEVEL SCALING` to Challenges · DIFFICULTY (both still
  changeable in either direction mid-game). `BATTLE SCENE` and `BATTLE STYLE`
  are in BATTLE, `DARK UI` in GENERAL. Moving an option does not change its
  value: an existing save keeps every setting. On a new game, `EASY CATCH` and
  `LEVEL SCALING` now start OFF like every other challenge, while `CLOCK TYPE`
  and `ALT SHINY` carry over like every other option: from the title screen's
  Options, or from the save already on the cartridge if they were not touched.
- **`OVERWORLD CATCH`** (Options · OVERWORLD, ON by default) turns the
  overworld catching on and off, also mid-game. OFF is the game as it was
  before it: up to 6 visible Pokémon on land, 3 on water and in caves, 4 in
  the Safari Zone, replaced every 4 seconds; no throwing, no selection panel,
  L does nothing on the map and R starts a DexNav search on the registered
  species; holding B with `AUTORUN` on is a normal walk again (still the slow
  walk during a DexNav search), and wild Pokémon see you in a 4×3 box in
  front of them, through trees and grass, and only hear you running or
  cycling. The cheaper Balls and the shops stay as they are. Turning it on
  with more Pokémon around than the new cap drops the extra ones in a moment.
- **`ARCEUS FORMULAS`** (Options · BATTLE, OFF by default): stats, damage
  and overworld catches as in Pokémon Legends: Arceus.
  - **Stats**: every Pokémon, yours and the wild and trainers' ones, uses
    Arceus' stat formula. The effort levels (0-10) come from what the
    Pokémon already has: its IV gives the starting level as in Arceus (20
    and up 1, 26 up 2, 31 gives 3) and its EVs add up to 7 more (one per 36
    EVs), so the top level takes a 31 IV and 252 EVs: IVs and EVs both keep
    counting. The IV and EV challenges and `BST EQUALIZER` keep
    working through them. Switching the option recomputes the party at once,
    each Pokémon keeping its share of HP (a hurt one stays hurt, a fainted
    one stays fainted, status stays); Pokémon in the PC follow when withdrawn.
  - **Catching with a thrown Ball** (battles keep the formula of today):
    Arceus' formula, with **one catch rate, 135, for every species** except
    the legendary and mythical ones, which keep their own. Your rank is your
    Johto badges plus 1 as Johto Champion: a Pokémon more than one rank above
    yours (rank = level / 10, rounded up) gets much harder to catch, and
    with a Poké Ball can become impossible. A Pokémon that has not noticed
    you counts twice as one that has, and hitting it from behind adds
    three quarters. Poké, Great and Ultra Ball have Arceus' values (0.75,
    1.5, 2.25); every other Ball keeps its own bonus, times 0.75. Master
    Ball and `EASY CATCH` still always catch.
  - **Damage**: Arceus' formula, which weighs the level more and the
    defending stat less than today's, so hits land harder on both sides and
    battles are a hit or two shorter. Same-type moves get ×1.25 instead of ×1.5 (Adaptability
    ×1.5), a double weakness ×2.5 instead of ×4 and a double resistance
    ×0.4 instead of ×0.25. Stat stages, abilities, items, weather and
    critical hits stay as they are; the messages ("It's super effective!")
    too. Whatever raises or lowers Attack or Defense (stat stages, Huge
    Power, Choice Band, badge boosts) multiplies the damage, as Arceus does
    with its stat boosts: Swords Dance still doubles your hits.
  - **Early game**: with the bigger HP totals the potions heal what they
    heal in Legends: Arceus (Potion 60, Super Potion 100, Hyper Potion 150;
    the bag says so), and wild Pokémon hit softer until your third Johto
    badge (×0.6 with no badges, ×0.75 with one, ×0.9 with two). Trainers'
    Pokémon and yours are not affected.
- Save version 15: an existing save loads with every setting as it was and
  `OVERWORLD CATCH` ON. A bit left over from the old TRAINER CATCH option,
  set in some saves, is cleared on the way.
- **Egg moves and tutor moves are no longer free in the move relearner.**
  They are the one thing that changes for existing saves: until you pay, the
  summary screen's relearner (START on the Battle Moves page) offers only
  level-up moves and TMs. The Egg Move Master in Blackthorn City (house with the
  Move Deleter) opens egg moves for ¥44,444, once; the Tutor Move Master in
  Olivine City (house with the fishing guru) opens tutor moves for ¥22,222,
  once. Both fees are halved again once you are Johto Champion (¥22,222 and
  ¥11,111). TMs stay available as before. Script and texts are Soulgold's; the
  fees are half of Soulgold's.
- **R no longer starts a DexNav search** on the registered species: open
  the DexNav from the Start menu. On a bike R still swaps Mach and Acro. With
  `OVERWORLD CATCH` off R starts the search as before.
- **Fewer visible Pokémon**: the first step of the overworld catching
  (`docs/plans/overworld-catch.md`). Up to **4** wild Pokémon on land
  (was 6), **2** on water and in caves (was 3) and **3** in the Safari Zone
  (was 4), and a full area replaces one of them every 8 seconds instead of
  every 4. Measured on Route 29 over 67 seconds of play: 4 at most (before:
  up to 6, above 4 for most of the run) and in Union Cave 1F: 2 at most.
  A map that has more of them than its cap (a game saved before this
  version, or land Pokémon around you when you start surfing) drops the
  extra ones within a second or two, and Pokémon left from land or water
  are replaced quickly when you start or stop surfing.
- **Cheaper special Balls**: Net, Nest, Dive, Dusk, Timer, Repeat and
  Luxury Ball now cost 100 (Luxury was 3000, the others 1000) and Heal Ball
  50 (was 300). Poké, Great, Ultra and Quick Ball are unchanged.
- **Special Balls in every Poké Mart**, which did not sell any: Heal, Nest
  and Repeat Ball from the start, Net, Dive, Dusk, Timer and Luxury Ball from
  the first badge, and Kurt's seven (Love, Lure, Friend, Heavy, Moon, Fast,
  Level) from the second badge at 500 each (their price was 1000). Kurt still
  makes them from Berries. Cherrygrove's Mart keeps its short list until the
  story restocks it.
- **Sneaking up on wild Pokémon**: the second step of the overworld
  catching. With `AUTORUN` on, **holding B is now a slow walk** (it was a
  normal walk), and wild Pokémon on the map cannot hear it. They hear you
  running or cycling within 5 tiles and walking within 2, in every
  direction. They see you in a cone in front of them (1 tile wide right in
  front, 3 at two or three tiles, 5 further on), 4 or 5 tiles deep
  depending on their temperament (it was a 4×3 box for all), and not
  through trees, walls or people. Standing in tall grass hides you from
  anything but the tile right in front. With `AUTORUN` off nothing changes:
  B still runs and there is no slow walk.
- **`AUTORUN` is on by default on a fresh cartridge** (it was off), so the
  slow walk is there from the start. Existing saves keep the setting they
  have, and so does a New Game started over one (the title options carry
  over): turn `AUTORUN` on in the options to get the slow walk.
- **DexNav creeping is on B**: during a DexNav search holding B is the
  slow, quiet walk (it was A), whatever `AUTORUN` says.

## 2.0.6.PLUS.11

### Added
- **Symbol table for companion apps**: the ROM now carries a small table
  (`HASEPSYM`, right after the ROM headers) with the addresses of the party,
  the save blocks, the bag, the battle state and the functions an app calls,
  written by the linker at every build. The PokeDaisy fork
  ([Marcogn/pokedaisy-hasep-support](https://github.com/Marcogn/pokedaisy-hasep-support))
  reads it, so every Hasep release works there without a new app version:
  party, bag, map, battle, Pokédex and guide, EXPAND (the wide screen), FLY,
  FLASH, the PC from anywhere, bike and surf, the foe's team, SHINY ODDS
  and the Repels from the bag.
  Nothing changes in game. `tools/hasep_symbols.py` prints and checks it.

## 2.0.6.PLUS.10

### Fixed
- **Daycare above the level cap** (fix from Soulgold): a Pokémon left at the
  Daycare while already above the level cap (traded, or deposited before the
  cap was set) was charged for a nonsensical number of levels, e.g. "grew by
  241 levels" and 24,200 to pay, and the Daycare showed a level above the
  cap that it would not have on withdrawal. Shown level, cost and withdrawn
  level now agree.
- **X items in the Battle Pyramid bag** (fix from Soulgold): choosing "Use"
  on an X item in battle closed the menu and did nothing. They now work as
  in the normal bag (on the active Pokémon in singles, chosen from the party
  in doubles).
- **Bug-Catching Contest held item** (fix from Soulgold): an item taken from
  the lead Pokémon during the contest stayed in the bag and came back on the
  Pokémon afterwards (duplicated); one given to it during the contest was
  lost. The lead now keeps whatever it holds when the contest ends.

### Upstream
- Soulgold evaluated up to `3f4d90aa8`. HnS: no new commits.

## 2.0.6.PLUS.9

### Changed
- **Dark UI** now covers much more than battle and the bag: the messages
  and menus outside battle (dialogue, signposts, yes/no, choices, the save
  prompt, the bag's own menus), the Summary (all four pages, move details
  included) and the party screen (the whole SwSh screen, the menus of the
  classic one). Each Summary page keeps its own colour, darker. The shop's
  buy list, the PC boxes, the Pokédex, the DexNav screen, the Trainer Card,
  the Fly map and Town Map and the screen of an egg hatching stay as they
  were. In Soulgold the same option only darkens battle and the bag: the
  rest was built for this fork.

## 2.0.6.PLUS.8

### Added
- **Item description box** (from Soulgold): picking up, finding or being
  given an item now shows its icon and description in a box at the top of the
  screen, every time, until the "put away in the pocket" message is
  dismissed. Berries picked from a tree show it too. Long descriptions
  wrap by width into two lines.
- **Frostbite** (from Soulgold, from Pokémon Legends: Arceus) replaces
  freezing. A Pokémon hit by an Ice move is no longer locked in place: it
  keeps moving, its special moves do half damage and it loses 1/8 of its HP
  at the end of every turn (the same as a burn in this game). The "FRB"
  icon shows in the battle box, the Summary and both party menus; an Ice
  Heal cures it. A Pokémon already frozen in an old save stays frozen
  until it thaws. The Ice Punch tutor now says "frostbite".

### Changed
- **Red's Path Leaders** now fight with the Smart Trainer AI: they switch a
  Pokémon that is losing the matchup and pick their moves more carefully.
  The Leaders of the post-game keep their stronger AI.
- **The TcloneR quest** no longer speaks of several scientists: there is
  one, and the quest book tells you to find the scientist again.

### Fixed
- **Headbutt with a blank wild Pokémon**: Headbutting a tree could start a
  battle against a nameless Lv0 Pokémon that fainted at once, when a visible
  wild Pokémon appeared nearby during the battle transition. The Headbutt
  script let go of the player before the battle had started, so the
  overworld kept running and the new Pokémon overwrote the one from the
  tree. Headbutt now waits for the battle like Rock Smash does.
- **TcloneR in story scenes**: a Ball no longer works in a battle that is
  part of a scene (the Mahogany hideout alarm grunts, Silver, the Team Rocket
  admins, the Kimono Girls, Red and the like). Catching there cut the scene
  short: the Trainers stayed on the map or walked off into the dark, and the
  story did not move on. The Trainer knocks the Ball away and it is not used
  up. Gym Leaders, the Elite Four and the Champion can still be cloned, and
  so can every Trainer who spots you or that you talk to, Rocket grunts
  included.

## 2.0.6.PLUS.7

### Added
- **The version in the save menu**: the save window now shows the version
  of the hack under the play time, the same one as on the title screen, so
  it can be read off the save screen when reporting a bug.

### Changed
- **New pause menu**: a strip of icons at the bottom of the screen, over the
  map, in the style of Pokémon Unbound: Pokédex, DexNav, Party, Bag, Quests
  and Options, with the name of the selected entry and the day and time.
  **Start** saves, **L** opens the Trainer Card and **R** the Pokégear; B
  closes. **Select** picks up the icon under the cursor: move it with left
  and right, put it down with A or Select (B puts everything back). The
  order is kept with your save, and an icon you do not have yet keeps its
  place for when you get it. The Safari Zone, the Bug-Catching Contest, the Battle Pike and
  Pyramid, the Union Room and link rooms keep the classic list. The bar and
  the Pokédex, Party, Bag and Options icons come from pollythadon's
  Unbound-style start menu; the DexNav and Quests icons are new. It follows
  the Dark UI option.
  Credit: pollythadon's Unbound-style start menu.

### Added
- **Quest book: the first four quests.** The Quests entry of the pause menu
  now lists **Johto Badges** and **Kanto Badges** (one line per Gym, and what
  to do next; Kanto shows up once you are Champion), **The TcloneR** (hidden
  until you meet the first scientist; how many Pokémon you have cloned, how
  many the next prize wants, and one line per prize, "Reward" when one is
  due) and **Red's Path** (hidden until the introduction; one line per
  challenge, "Reward" when a prize waits). A finished quest shows where it
  ended, not its first step. **NEW** marks a quest you have not looked at
  since it appeared, became "Reward" or was completed. Select keeps the
  cursor on the quest it marks as favourite.
  They read the state the game already has, so they work on old saves.
  Credit for the screen: PokemonSanFran's Unbound Quest Menu.
- **Red's Path**, the eight Kanto Gyms replayed with Red's team of the time
  against the Leaders as he met them (FireRed's). Three years after Red saved
  the region from Team Rocket, the Pokémon League lets trainers relive his
  Gym battles in first person with an interactive VR headset.
  - **Where, in which order, the scene and the prizes**: in the spoilers below.

<details><summary><b>Spoilers:</b> Red's Path: where, in which order, the scene, the prizes</summary>

- **Red's Path, where**: the guide at the entrance of each Kanto Gym, once you have
  beaten that Gym's own Leader. Erika's Gym now has a guide too. The first
  time you walk out of a Kanto Gym after beating its Leader, the guide
  calls you over and explains.
- **In order**, like Red: Brock, Misty, Lt. Surge, Erika, Koga (in
  Fuchsia), Sabrina, Blaine (on the Seafoam Islands), Giovanni (in
  Viridian). A guide whose challenge is not next tells you which one is,
  and whether you still have to beat that Gym's Leader first.
- **The scene**: you put on the headset, and in the Gym you are Red, in
  front of the Leader as he met them (Koga instead of Janine, Giovanni
  instead of Blue), then the battle. In it you play as Red (his FireRed
  sprite and mugshot), you cannot run, Red's Pokémon gain no experience
  and do not evolve, winning pays no prize money, and losing costs no
  money and does not send you to a Pokémon Center: your own team is back
  either way, and you can try again. The battle texts call you RED.
- **Red's Path prizes**: each Leader's ace (Onix, Starmie, Raichu, Vileplume,
  Weezing, Alakazam, Arcanine, Rhydon) at Lv70 with its level-up moves,
  all IVs 31, a random nature, the Leader as its Original Trainer and a
  Poké Ball. It always goes to your party: with a full party the guide
  keeps it until you come back with room. Shininess is rolled when you
  collect it, at the normal odds: save in front of the guide and you can
  reset for a shiny.

</details>


## 2.0.6.PLUS.6

### Changed
- **Level scaling: routes you left behind no longer follow your team.** A wild
  Pokémon now ends up at most 15 levels above what the area would give it
  without scaling, and never above the current level cap. Where you are
  playing nothing changes (Route 43 with a Lv38 team: still 34-36); going
  back is different: Route 29 never goes above Lv18 (table 2-3), and
  Kanto's Route 1 tops out at Lv57-63 even with a Lv100 team (it was 96-98).
  Trainers are unchanged. The option's description says so.
- **The TcloneR replaces the `TRAINER CATCH` option.** Catching a Trainer's
  Pokémon is no longer a switch in the challenge menu: it works while the
  TcloneR, a new key item, is in your Bag. How it works is unchanged: one
  Pokémon per battle, the battle ends with the catch, the Trainer is not
  beaten and challenges you again. Saves that had the option on start with
  it off, like everyone else, until they get the item.
- **Clones count towards rewards.** Every Trainer counts once: catching from
  the same Trainer again still works, it just scores nothing (a rematch with a
  new team counts as a new Trainer). In a battle against two Trainers the
  clone counts for the one it belonged to.
- **Rewards every 10 clones, up to 100**, handed out by a character you meet
  along Team Rocket's story; details in the spoilers below.

<details><summary><b>Spoilers:</b> the TcloneR rewards and the scientist</summary>

- **Rewards every 10 clones, up to 100**: 20 Quick Balls, 10 Nuggets, 20 Ultra
  Balls, 15 Max Repels, 10 Rare Candies, 10 Big Nuggets, then a shiny
  Totodile, Chikorita and Cyndaquil at Lv5 and, at 100, a shiny Weezing,
  Arbok and Meowth at Lv50. The Pokémon always go to the PC. With a full Bag
  or full Boxes the reward waits for the next time.
- **Elm's former assistant hands out the TcloneR and the rewards.** You meet
  him in five places, following Team Rocket's story: Azalea Town (by the
  Slowpoke Well), the Mahogany hideout entrance (or outside the shop once it
  is cleared), outside the Radio Tower once Team Rocket takes it, outside the
  Cerulean Pokémon Center, and finally Prof. Oak's lab, where he stays for
  good. Each meeting pays out every reward you have earned so far.
- Meetings only go forward: meet him further along and the earlier ones are
  gone. Whichever meeting comes first gives you the TcloneR, and his lines
  adjust so nothing is said twice or answers something never said, so a save
  already past Azalea is not stuck.

</details>

### Fixed
- **Overworld Pokémon in towns no longer vanish at every step.** In towns
  and cities with wild Pokémon (Lake of Rage, Violet, Cherrygrove, Ecruteak,
  Olivine, Cianwood, Blackthorn, New Bark and more) every visible Pokémon
  disappeared as soon as you moved one tile, so it looked like they fled from
  far away and could not be reached. They now stay; the Pokémon of the route
  you came from still disappear when you walk into town.

## 2.0.6.PLUS.5

### Added
- **Level scaling for Trainers and wild Pokémon**, one option in the BATTLE
  page of the options menu (`LEVEL SCALING`), OFF by default: with it off
  the game plays exactly as before, saves from earlier versions included.
- Both follow the average level of your team, leaving out any Pokémon 7 or
  more levels below your strongest, so a fresh catch or an HM carrier does
  not pull everything down.
- **Trainers**: the strongest Pokémon of a team comes one level above your
  average (or level with it, fixed per Trainer, so a rematch brings the same
  levels); the others keep their distance from it, at most 2 levels. **No
  Pokémon is ever below the level HnS gives it**, Gym Leaders included: if
  you are behind, you play HnS as it is. A Trainer's Pokémon evolves when the
  level allows it and the evolution has only one possible result (an Ivysaur
  at 38 is a Venusaur; Slowpoke, Eevee, Kirlia and trade or stone
  evolutions stay as written). Their moves stay as written. The first rival
  battle and the partner in multi battles are not scaled.
- **Prize money** from a scaled Trainer is worked out on the level you
  actually fought, plus 1% for every 5 levels of the current level cap
  (+7% at cap 38, +14% at 70).
- **Wild Pokémon** come 2 to 4 levels below your average, never below the
  level of the area: random encounters, visible ones, fishing, Rock Smash,
  Headbutt and the DexNav (the level the search shows is the one you
  battle). Repel and Keen Eye compare the level you would actually meet.
  The Bug-Catching Contest is left as it is.
- **Scripted battles** (the red Gyarados, Snorlax, Sudowoodo, Lapras, the
  Rocket Electrode…) come at the current level cap,
  never below their own level. With `LEVEL CAP` off in the challenge
  settings the cap is the NORMAL one for your badges. Legendary, mythical
  and Ultra Beast Pokémon, roamers, the Fighting Dojo training battles and
  the Route 41 Tentacruel keep their level.
- The engine comes from Soulgold, with HnS rules instead of Soulgold's.

## 2.0.6.PLUS.4

### Added
- **Wild Pokémon visible in the overworld.** They walk in tall grass, on
  water and in caves, up to 6 at a time on land, 4 in the Safari Zone and 3
  on water, in caves and indoors. Walk into one, or let it reach you, to
  battle it; tall grass, surfing and caves no longer start battles at
  random. Fishing, Rock Smash, Headbutt trees, Sweet Scent and the DexNav
  work as before. From pokeemerald-expansion (PR #8434, expansion 1.16),
  with its fixes up to 1.16.4.
- **Each wild Pokémon has a temperament**, rolled when it appears: some
  wander, some watch you, some come to look, some chase you, some run away
  and some vanish when they notice you. The odds depend on the species
  family (a table reviewed by hand, modelled on the Wilds of Kanto mod), so
  two Pidgey can behave differently.
- On water they swim, half under the surface, with the same sprites HnS uses
  for the Pokémon you surf on (37 of the 41 wild water species; Golbat,
  Grimer, Muk and Magikarp keep their own sprite).
- Shiny ones sparkle and play the shiny sound when they appear, and do not
  disappear while you stay on the map. Roamers can show up among them, and
  a battle with one is a normal roamer battle.
- Always on, saves from earlier versions included. `WILD BATTLES` OFF in the
  challenge settings still turns off all wild battles, visible ones too.
- Bug-Catching Contest: the National Park keeps the classic random
  encounters during the contest, and the gate attendant says so after the
  rules.
- Safari Zone: battles with visible Pokémon are Safari battles, and a
  Pokéblock feeder affects them as it does random encounters (nature,
  perfect IVs, Hidden Ability).

### Fixed
- **The game could freeze when an icon had no room on screen.** If the
  "!", "?", heart or a follower's emote could not get a sprite, the script
  waiting for it (talking to the follower, a Trainer spotting you) waited
  forever. The icon is now skipped. Rare before, likely with many sprites on
  screen; found while testing the visible wild Pokémon.
- **DexNav in Dark Cave after Flash.** Flash only widens the light to level
  1, never back to 0, and the DexNav treated anything above 0 as too dark:
  searches and hidden Pokémon stayed off in a Flash-lit cave. Reported in
  Mikeagan's fork, which fixed the search but not the hidden Pokémon.
  Soulgold never showed it because there Flash lights caves fully.
- **Pokédex: Espeon and Umbreon on Eevee's EVO page.** The page prints at
  most 10 methods and Eevee has 12 in HnS, Espeon and Umbreon last: they
  had an icon but no method. Each evolution's first method now comes before
  any second method for the same one, and Eevee's Johto spots come before
  the Kanto ones, so the lines that drop are Viridian Forest and Seafoam
  Islands. Evolutions themselves are unchanged. Day
  and Night read D and N. Also reported in Mikeagan's fork, which fixed it
  by adding Sun and Moon Stone evolutions instead.
- **Reflections on water could take another sprite's palette.** A Pokémon's
  reflection used the same palette tag as the shiny form of that species,
  and the high-bridge reflection the same as Pidgey's: whichever loaded
  first coloured the other. From expansion (PR #9925); with visible wild
  Pokémon it showed as a follower's reflection in shiny colours. The fix's
  own tags for untagged palettes overlapped HnS's surf mount palettes and
  were moved.

## 2.0.6.PLUS.3

### Added
- **PC boxes: SORT.** This box or all boxes, by Pokédex number or by name.
  Johto numbers until the National Dex, national ones after; highest level
  first within a species; Eggs and empty slots last. Sorting all boxes asks
  first.
- **PC boxes: SEARCH.** Letter group, then species, then A jumps to each
  match box after box. Shiny matches get a sparkle.
- Prof. Oak mentions the national sort order when he hands over the
  National Dex.

### Fixed
- A follower re-entering its Poké Ball after surfing could read past its
  animation table (from Soulgold).

### Upstream
- Soulgold evaluated up to `4d4acbe98`. HnS: no new commits.

## 2.0.6.PLUS.2

### Added
- **Fast HMs** (`FAST HMS`, from Soulgold 1.2): no prompt, message or pose
  for field moves.
- **Battle music theme** (`BATTLE MUSIC`, from Soulgold 1.2): HG Johto, HG
  Kanto, FRLG, RSE, DPPt or random for wild, Trainer, Gym and Elite Four
  battles.
- **Night music in Pokémon Centers** (`NIGHT CENTER`, from Soulgold 1.2).
- The title screen shows the version under PRESS START.

### Fixed (from Soulgold 1.2)
- Mirror Armor no longer leaves the attacker as the target of the rest of
  the move.
- Bad Dreams no longer hides later ability pop-ups.
- Revive and half/quarter heals on a Pokémon with 1-3 max HP.
- A Pokémon fainting to hazards no longer runs its switch-in effects.
- Party count after a catch that swaps out a party Pokémon.
- Day-Care Everstone on a foreign regional father.
- SwSh party menu: confirming an incomplete team in battle facilities.

## 2.0.6.plus.1

First release of the fork. Everything listed in the tables of
[`README.md`](README.md) up to this point: the Soulgold ports (speed-ups,
SwSh party menu, bag, dark UI, shiny healthbox, Candy Jar, …), the
features added here (Enhanced DexNav, Trainer catch, Easy catch, …) and the
ones switched on and finished (DexNav, move relearner, type icons).

# pokeemerald-expansion changelogs

The engine's own changelogs, inherited from upstream, are in
[`docs/changelogs/`](docs/changelogs/). This fork is built on
pokeemerald-expansion **1.15.2**.
