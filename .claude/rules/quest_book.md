---
paths:
  - "src/quest_book.c"
  - "include/quest_book.h"
  - "src/quest_log.c"
  - "include/quest_log.h"
  - "src/data/quests.h"
  - "include/constants/quests.h"
  - "graphics/quest_book/**"
  - "src/side_quests.c"
  - "src/side_quest_marks.c"
  - "include/side_quests.h"
---

# Quest book (piano in `docs/plans/quest-log.md`)

Piano missioni: `docs/plans/side-quests.md`; giocatori: `docs/plus/FAQ.md` (a mano).
Premi: CI `tools/check_quest_prizes.py`.

## Secondarie: fondamenta (`src/side_quests.c`)

- **Ogni cattura passa da `SideQuests_OnCatch`** (`Cmd_givecaughtmon`, `GiveCaughtMon`).
- **Unown: specie prima della personality**: `SideQuests_GetUnownLetter`.
- `firstTurn` = `battleTurnCounter == 0`; `unnoticed` = `!IsOWEAwareOfPlayer`; `distance` in caselle.
- Var `VAR_SQ_<MISSIONE>`; flag 0x498-0x4DC (`save.md`); Superquattro: `elite_four_quests.md`.
  Sette var sono `VAR_GIFT_UNUSED_1..7`: Mystery Gift le azzera.

### A, Maestro del lancio

- Var in `constants/side_quests.h`; conta da accettata. "Non notato" (D2): `unnoticed`;
  a OVERWORLD CATCH **spenta** lotta al primo turno con Poké/Great/Ultra, mai il
  TcloneR. "Da 5 caselle": `distance` del Pokémon **colpito**.
- **Critica** (#150): `CriticalCapture`, 1% (10% con `ITEM_CATCHING_CHARM`).
  `B_CRITICAL_CAPTURE_IF_OWNED` resta GEN_8.

### B, C, J

- **B**: `SideQuests_OnWildBattleStart` in `StartWildBattleWithOWE`. **"Non
  notato" si legge a inizio contatto** (`SideQuests_NoteWildContact`). Non
  contano l'OWE che urta il giocatore né il Pokémon mandato.
- **C**: amicizia 200: **un livello non basta per Espeon** (220).
- **J** (piano `ev-editor`): stato riletto a ogni dialogo (`Hyper_GetState`,
  `HYPER_STATE_*`); **PLAYER IVs ≠ 0 non rifiuta più**: salta il Lv 100,
  offre subito i 100.000 ₽ e l'editor è solo EV. Completata = `FLAG_SQ_HYPER_PAID`
  (0x4D4, zero nei vecchi salvataggi): chi aveva `FLAG_SQ_HYPER_DONE` la ritrova
  aperta, **step 1** (il Tappo non si dà due volte: lo stato DONE salta il
  promemoria). Il Lv 100 tardivo accende `FLAG_SQ_HYPER_IV_UNLOCKED` (0x4D5).
  `MULTI_STATS_HNS` in ordine `STAT_*`; `hypertrain` vuole un letterale
  (l'Hyper Training resta solo prima del pagamento). `showmoneybox` prima di
  `updatemoneybox`.

### D, Starter di Oak

- `call` in testa a `PalletTown_Lab_EventScript_Oak` (la prima storia apre il libro). Soglie 3/5/7 = `Oak_GetChallengesWon`.
- **`special Oak_GiveStarter` DOPO i `msgbox`** (riscrivono `VAR_RESULT`).
  Squadra piena = PC; PC pieno = `OakStarterNoRoom`.

### F, G e i Tappi

- **F**: `call` in testa a `NewBarkTown_Lab_EventScript_Elm` (**prima** della
  storia), da `FLAG_SYS_POKEDEX_GET` e `VAR_NEWBARKTOWN_LABSTATE` ≥ 6.
- **G**: `sTypeCollectorTypes`.
- **Tappi**: montanaro a Via Vittoria 1F: `giveitem` randomizza, comprati no.

### E, Kurt e H, Unown

- **E**: `call` in testa a `AzaleaTown_KurtsHouse_EventScript_Kurt`, da
  `VAR_AZALEA_TOWN_STATE` ≥ 3. Ball contate **dall'accettazione**
  (`KurtBalls_OnCatch`); `sKurtBallPrizes`, `sKurtBalls` = `quests.h`. Poké Ball esclusa.
- **H**: conto = `SideQuests_CountUnownLetters` (retroattivo). Passo finale:
  il Tappo si segna appena dato; **niente `checkitemspace`** (non vede il
  randomizzato né due oggetti per tasca).
- `giveitem` sovrascrive `gStringVar1` e 0x8006/7: richiamare lo special.

### I, Egg Survey e M, Safari Challenge

- **I**: uova contate da noi (`SideQuests_OnEggHatched`); `sEggSurveyPrizes` = `quests.h`.
- **M**: area = **mappa** del giocatore (`sSafariTargets`; l'Absol della boscaglia no).

### L, Censimento DexNav

- Aree: `data/census_areas.h` (CI `check_census_areas.py`); **id del premio =
  bit salvato, mai rinumerare**; specie dagli header.
- Un solo Al: `Census_SelectRegion` a inizio dialogo (`VAR_0x8006` = regione,
  `giveitem` lo sovrascrive: richiamare `Census_GetScriptState`).
- Ritiro tutto o niente: `DoesBagTakeAll` sugli id **già randomizzati**.
- **Chiamata solo da cattura nuova** (`newDexEntry`; due catture senza passi
  perdono la prima chiamata, non il premio).
- Chiamate di L e K **dopo Safari e Gara** (il `return` salterebbe passi o timer).

### K, The Strongest (Johto e Kanto)

- Due sfide: Cody (Johto, indici 0-19) e Cara (Kanto, 20-37); `VAR_0x800A` =
  regione per gli special, ritiro premi nello script di Cody. Premio ritirato =
  `FLAG_SQ_ACE_PRIZE_START` + indice.
- **Tabella generata** (`tools/gen_ace_trainer_routes.py`, `--check` in CI);
  ordine 26, 27, 30-47, Kanto (**Percorso 30 = indice 2**) = `sAcePrizes` =
  `sAceSubquests`. Battuto = `HasTrainerBeenFought`.
- Aggancio in `SetBattledTrainersFlags` **dopo** i `FlagSet`; `VAR_SQ_ACE_CALL`
  = 2 slot da 6 bit (indice + 1) **accodati** (un allenatore può attaccare prima
  della chiamata). Caps in `VAR_0x8008`, premio segnato prima.

### N, Alpha Hunter (`overworld-catch`, fase 14)

- Campeggiatore a Violapoli (13,48): `VAR_SQ_ALPHA_HUNT` conta **ogni** alfa
  catturato (`SideQuestCatch.alpha`, lotta e lancio); `sAlphaHuntPrizes` = `quests.h`.

### O, Rocket infiltrati (`rocket_infiltrators.md`)

- Stato dai `RocketInfiltrator_*`; riga *n* = flag allenatore 661+n.
- **`QuestSubquestInfo.hint` ≠ NULL** (`include/quest_log.h:28`): riga non fatta con nome e luogo, mai immagine.
- **Tag a destra: ≤ 6 caratteri.**
- **Dojo Leaders** (id 22): riga = `FLAG_HIDE_DOJO_*` **spento** (invitato); il
  battuto non si legge (Kanto: stesso id della palestra). Vale solo dopo lo sbarco.

### P, Legends & Mysteries (id 27)

- Senza NPC né premio; riga = specie **catturata nel Pokédex**. `getSubquestMap` ≠ NULL
  → riga non fatta con **solo** il luogo (da `FLAG_IS_CHAMPION`), altrimenti l'`hint`.
- `RANDOMIZE_FIXED_MON` estrae **a ogni lotta**: niente luoghi, tranne vaganti e Arceus
  (mai randomizzati). Leggendario nuovo: riga in `sLegendsSubquests` e il 29 nei testi.

### Q, storie di HnS (id 28-32)

- Niente `!` né accettazione: `questadded` al primo dialogo. Stato dalle var della storia;
  flag 0x4EE-0x4F1 solo per ciò che il gioco non ricorda (Meara e capitano senza oggetto).
- Baoba si apre con la **telefonata** (`VAR_BAOBA_QUEST_STATE` 1). Il banner ricarica le
  palette (`LoadMessageBoxAndBorderGfx`): una chiamata lascia le sue in 14 e 15.
- **Pichu Spunzorek**: il Pokédex non lo distingue; `FLAG_CAUGHT_SPIKY_EARED_PICHU` dallo
  script, e nei vecchi salvataggi la ricerca in squadra e PC (la Lega lo fa tornare anche se preso).
- **Lastre di Sinjoh** (`sSinjohPlates` e `sSinjohPlateHolders`, stesso ordine): fatte
  quando è battuto chi le teneva, non dallo strumento (si vende). Un regale è battuto con
  var 2 **e** flag HIDE: la sola var dice che il flauto l'ha chiamato. Luoghi da storia 6.

### Punti esclamativi (`src/side_quest_marks.c`)

- Rosso = da accettare, blu = premio. Tabella NPC (mappa, `localId`) →
  `GetMark_*` sullo **stesso `*_GetState` dello script**: una riga per NPC.
- Stato riletto **solo** da `ResumeMap`, fine di script (`ScriptContext_RunScript`:
  `ScriptContext_IsEnabled` non vede uno script di un frame), cattura, schiusa;
  mai a ogni frame (G e L costano), mai in dissolvenza.
- `CreateSpriteAtEnd` (dopo l'NPC); sparisce oltre un confine.
- Fumetto dei trainer: palette `0x5E51`.

### The Journey (`story-quests.md`)

- Passo = **primo non fatto** di `sJourneyDone` (`JOURNEY_*`; varianti in
  `GetJourneyProgress`). **Condizioni che non tornano indietro**
  (`VAR_LEAGUE_STATE` torna a 1: `FLAG_IS_CHAMPION`).
- **Kanto**: nave = `VAR_VERMILION_CITY_STATE` ≥ 1. **Centrale obbligatoria**:
  Misty nascosta dallo sbarco fino al Percorso 25 (`VAR_CERULEAN_CITY_STATE` 3).
  `FLAG_DEFEATED_RED` chiude tutto (lo sbarco azzera le medaglie 9-16); la Sala
  d'Onore di Kanto riabbassa `FLAG_HIDE_SUDOWOODO` (coperto da `FLAG_IS_CHAMPION`).
- Torre Radio = 7ª medaglia (`SetupElmRocketCall`, tre palestre), non Pryce.
- Id 0, 1 nascosti (`QUEST_HIDDEN_QUESTS`, `QuestLog_IsListed`).

Ricetta: `add-quest`.

## Comandi e stato

- **"NEW"** rosso finché il cursore non passa sulla missione **al suo livello
  attuale** (`seen` + `seenHigh`, `SAVE_VERSION 13`); `QuestLog_SyncSeen`
  all'apertura abbassa il salvato se il livello scende.
- Entrate: icona della striscia (`strip_menu.md`); `questlog QUEST_LOG_OPEN`
  + `waitstate` da script (chiede `SCREFF_HARDWARE`).
- `QUEST_BOOK_TEST_QUESTS` a 0 prima del commit.
- **Ordine di storia** = `QUEST_STORY_ORDER` (X-macro, `data/quests.h`), non gli id
  (bit salvati). **Missione nuova: una voce lì** (`STATIC_ASSERT`).

## Testi

- `done` = testo della missione completata (lo step lì è spesso lo 0);
  sottomissione non fatta = `??????`. `{STR_VAR_2}` = mappa dello step,
  `{STR_VAR_1}`/`{STR_VAR_3}` da `bufferText`. `map` NULL: niente "Location".
- **Nomi ≤ ~20 caratteri** (glifo A e "NEW"); **footer due righe** (FONT_NARROW da x=40).

## Immagini e grafica

- Due slot d'immagine; **la stessa non si ricrea** (libera foglio e palette comuni).
- Palette (indici contati sul `.png`): 1 e 6 = riquadro dell'immagine (**solo
  lì**), 2 carta, 3 righe, 4/5 cornice, 7/8 margine, 9-12 pannello blu;
  `menu_dark.pal` ridefinisce 1-12. Senza immagine 1 e 6 vanno al colore 10.
- **COLOR**: `sBookPalette` (EWRAM) è la pal 0 col tema già applicato, letta
  anche da `SetPictureBoxVisible`. La 1 **non** si tema (immagini su fondo chiaro).
- **Testo scuro**: pal 15 = `sDarkTextPalette`; testo chiaro sull'entry 10,
  **non** sulla 2 (glifi A e R). Intestazione e lista: `GetHeaderColors()`.

## mGBA

SB1: `flags` +6540, `vars` +6844
