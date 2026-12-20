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

Missioni secondarie: `docs/plans/side-quests.md`. Giocatori: `docs/plus/FAQ.md`
(a mano). Premi in `quests.h`: CI `tools/check_quest_prizes.py`; tabella nuova lì.

## Missioni secondarie: fondamenta (`src/side_quests.c`)

- **Ogni cattura passa da `SideQuests_OnCatch`** (`Cmd_givecaughtmon`, `GiveCaughtMon`).
- **Unown: la specie vince sulla personality**: `SideQuests_GetUnownLetter`.
- `firstTurn` = `battleTurnCounter == 0`; `unnoticed` = `!IsOWEAwareOfPlayer`; `distance` in caselle.
- Var `VAR_SQ_<MISSIONE>`; flag 0x498-0x4D3 (0x4CF PokeRide, `save.md`).
  Sette var sono `VAR_GIFT_UNUSED_1..7`: Mystery Gift le azzera.

### A, Maestro del lancio

- Var in `constants/side_quests.h`; conta da accettata. "Non notato" (D2): `unnoticed`;
  a OVERWORLD CATCH **spenta** lotta al primo turno con Poké/Great/Ultra, mai il
  TcloneR. "Da 5 caselle": `distance` del Pokémon **colpito**.
- `sThrowMasterTasks` = `quests.h`; `giveitem` passa dal randomizer.
- **Critica** (D3, poi #150): `CriticalCapture`, 1% dei lanci, 10% con `ITEM_CATCHING_CHARM`; Master/**EASY CATCH** prima. `B_CRITICAL_CAPTURE_IF_OWNED` è GEN_8: GEN_9 accendeva l'animazione dopo ogni cattura di una specie posseduta.

### B, C, J

- **B**: `SideQuests_OnWildBattleStart` in `StartWildBattleWithOWE`. **"Non
  notato" si legge a inizio contatto** (`SideQuests_NoteWildContact`). Non
  contano l'OWE che urta il giocatore né il Pokémon mandato.
- **C**: amicizia 200: **un livello non basta per Espeon** (220).
- **J**: **PLAYER IVs ≠ 0 riletto a ogni dialogo** (rifiuta; libro `??????`).
  `MULTI_STATS_HNS` è nell'ordine di `STAT_*`; `hypertrain` vuole un letterale.

### D, Starter di Oak

- `call` in testa a `PalletTown_Lab_EventScript_Oak` (la prima storia apre il libro). Soglie 3/5/7 = `Oak_GetChallengesWon`.
- **`special Oak_GiveStarter` DOPO i `msgbox`** (riscrivono `VAR_RESULT`).
  OT "OAK", ID 15196; squadra piena = PC; PC pieno = `OakStarterNoRoom`.

### F, G e i Tappi

- **F**: `call` in testa a `NewBarkTown_Lab_EventScript_Elm`, **prima** dei rami
  di storia; aperta da `FLAG_SYS_POKEDEX_GET` e `VAR_NEWBARKTOWN_LABSTATE` ≥ 6.
- **G**: `sTypeCollectorTypes` (ordine = `quests.h`); conteggi in cache per frame.
- **Tappi**: montanaro a Via Vittoria 1F; quelli di `giveitem` passano dal
  randomizer, quelli comprati no.

### E, Kurt e H, Unown

- **E**: `call` in testa a `AzaleaTown_KurtsHouse_EventScript_Kurt`; aperta da
  `VAR_AZALEA_TOWN_STATE` ≥ 3. Ball contate **dall'accettazione**
  (`KurtBalls_OnCatch`), premio N a N Ball; `sKurtBallPrizes`, `sKurtBalls` =
  `quests.h`. La Poké Ball non conta.
- **H**: conto = `SideQuests_CountUnownLetters` (retroattivo). Passo finale:
  il Tappo si segna appena dato; **niente `checkitemspace`** (non vede il
  randomizzato né due oggetti per tasca).
- `giveitem` sovrascrive `gStringVar1` e 0x8006/7: richiamare lo special.

### I, Egg Survey e M, Safari Challenge

- **I**: uova contate da noi (`SideQuests_OnEggHatched`); `sEggSurveyPrizes` = `quests.h`.
- **M**: l'area è la **mappa** del giocatore (`sSafariTargets`; Absol della
  boscaglia non conta).

### L, Censimento DexNav

- **Al** (`NewBarkTown_hns`, vaga, `FLAG_TEMP_2`).
- **Specie da `gWildMonHeaders`** (`sCensusMaps`, erba+acqua, tutte le fasce),
  mai a mano; randomizer: MAP BASED = per slot, senza `CENSUS_STATE_RANDOM`.
- Ritiro tutto o niente: `DoesBagTakeAll` sugli id **già randomizzati**.
- Visibilità di Al: nello script, **non** dallo special.
- **Chiamata solo da cattura nuova** (`newDexEntry`; due catture senza passi
  perdono la prima chiamata, non il premio); `*dest = EOS` prima di comporre.
- Chiamate di L e K **dopo Safari e Gara** (il `return` salterebbe passi o timer).

### K, The Strongest of All

- Cody (Cherrygrove, `FLAG_TEMP_1` senza Pokégear) e Cara (Vermilion):
  **stesso script**. Premio ritirato = `FLAG_SQ_ACE_PRIZE_START` + indice.
- **Tabella generata** (`tools/gen_ace_trainer_routes.py`, `--check` in CI);
  ordine 26, 27, 30-47, Kanto (**Percorso 30 = indice 2**) = `sAcePrizes` =
  `sAceSubquests`. Battuto = `HasTrainerBeenFought`.
- Aggancio in `SetBattledTrainersFlags` **dopo** i `FlagSet`; `VAR_SQ_ACE_CALL`
  = 2 slot da 6 bit (indice + 1) **accodati**: un allenatore può attaccare
  prima del passo della chiamata. Caps in `VAR_0x8008`, premio segnato prima.
- Vermilion nei testi solo con `FLAG_VISITED_VERMILION_CITY`.

### N, Alpha Hunter (`overworld-catch`, fase 14)

- Campeggiatore a Violapoli (13,48): `VAR_SQ_ALPHA_HUNT` conta **ogni** alfa
  catturato (`SideQuestCatch.alpha`, lotta e lancio); `sAlphaHuntPrizes` = `quests.h`.
  Posto nel libro: `sText_VioletCamper` ("south-west corner", #192): l'NPC sta in
  una tasca dell'angolo SO, raggiungibile da Route 32 (ingresso sud, ~8 passi) e dal
  cancello di Route 31 (stessa componente connessa di `map.bin`).

### O, Rocket infiltrati (`rocket_infiltrators.md`)

- Nessuno slot: stato dai `RocketInfiltrator_*`; riga *n* = flag allenatore 661+n. REWARD prima di COMPLETED.
- **`QuestSubquestInfo.hint` ≠ NULL** (`include/quest_log.h:28`): riga non fatta con nome e luogo, mai immagine. Le altre missioni lo hanno NULL.
- **Tag a destra: ≤ 6 caratteri.**

### Punti esclamativi (`src/side_quest_marks.c`)

- Rosso = da accettare, blu = premio. Tabella NPC (mappa,
  `localId`) → `GetMark_*` sullo **stesso `*_GetState` dello script**: una
  missione nuova con un NPC è una riga lì.
- Stato riletto **solo** da `ResumeMap`, fine di script (`ScriptContext_RunScript`;
  uno di un frame non lo vede `ScriptContext_IsEnabled`), cattura, schiusa. Mai
  a ogni frame (G e L costano). Niente creazione in dissolvenza.
- `CreateSpriteAtEnd` (dopo l'NPC); oltre un confine sparisce.
- Fumetto dei trainer: palette `0x5E51`. Senza sprite o palette niente segno.

### The Journey (`story-quests.md`)

- Passo = **primo non fatto** di `sJourneyDone` (enum `JOURNEY_*`); varianti
  (cond vuota) in `GetJourneyProgress`. **Condizioni che non tornano indietro**
  (`VAR_LEAGUE_STATE` torna a 1: la copre `FLAG_IS_CHAMPION`).
- **Kanto**: nave = `VAR_VERMILION_CITY_STATE` ≥ 1. **Centrale obbligatoria**:
  Misty nascosta dallo sbarco fino al Percorso 25 (`VAR_CERULEAN_CITY_STATE` 3).
  `FLAG_DEFEATED_RED` chiude tutto (lo sbarco riazzera le medaglie 9-16); la Sala
  d'Onore di Kanto riabbassa `FLAG_HIDE_SUDOWOODO` (coperto da `FLAG_IS_CHAMPION`).
- Torre Radio = 7ª medaglia (`SetupElmRocketCall`, tre palestre), non Pryce.
- Id 0, 1 nascosti (`QUEST_HIDDEN_QUESTS`, `QuestLog_IsListed`).

`quest_book.c` (PSF) legge `quest_log.c`; ricetta: `add-quest`.

## Comandi e stato

- **"NEW"** rosso finché il cursore non è passato sulla missione **al suo
  livello attuale** (2 bit: `seen` + `seenHigh`, `SAVE_VERSION 13`);
  `QuestLog_SyncSeen` all'apertura abbassa il salvato quando il livello scende.
- **Stato in cache** (`RebuildListOn`): riletto se il libro lo cambia.
- Entrate: icona Missioni della striscia (`strip_menu.md`); `questlog
  QUEST_LOG_OPEN` da script, seguito da `waitstate` (chiede `SCREFF_HARDWARE`).
- `QUEST_BOOK_TEST_QUESTS`: a 0 prima del commit.
- **Ordine di storia** = `QUEST_STORY_ORDER` (X-macro, `data/quests.h`), non gli id
  (che indicizzano i bit salvati). **Missione nuova: una voce lì**, o il
  `STATIC_ASSERT` ferma la build.

## Testi

- `done` = testo della missione completata (lo step lì è spesso lo 0);
  sottomissione non fatta = `??????`. `{STR_VAR_2}` = mappa dello step,
  `{STR_VAR_1}`/`{STR_VAR_3}` da `bufferText`. `map` NULL: niente "Location".
- **Nomi: ≤ ~20 caratteri** (glifo A e "NEW" a fianco). **Footer: due righe**
  (FONT_NARROW da x=40 su 240 px; la terza esce dal riquadro).

## Immagini e grafica

- Immagini in due slot; **la stessa non si ricrea** (libera foglio e palette condivisi).
- Palette (indici contati sul `.png`): 1 e 6 = riquadro dell'immagine (**solo
  lì**), 2 carta, 3 righe, 4/5 cornice, 7/8 margine, 9-12 pannello blu;
  `menu_dark.pal` ridefinisce 1-12. Senza immagine 1 e 6 vanno al colore 10.
- **COLOR**: `sBookPalette` (EWRAM) è la pal 0 col tema già applicato, letta
  anche da `SetPictureBoxVisible`. La 1 **non** si tema (immagini su fondo chiaro).
- **Testo scuro**: pal 15 è `sDarkTextPalette`; il testo chiaro sta sulla entry
  10, **non** sulla 2 (glifi A e R). Intestazione e lista: `GetHeaderColors()`.

## mGBA

SB1: `flags` +6540, `vars` +6844.
