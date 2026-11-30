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
  - "include/side_quests.h"
---

# Quest book (piano in `docs/plans/quest-log.md`)

Missioni secondarie: `docs/plans/side-quests.md`.

## Missioni secondarie: fondamenta (`src/side_quests.c`)

- **Ogni cattura passa da `SideQuests_OnCatch`**: in lotta da
  `Cmd_givecaughtmon` (se non `MON_CANT_GIVE`), nel lancio da `GiveCaughtMon`.
  Mai per un lancio a vuoto. Una missione che conta catture si aggancia lì.
- **Unown: la specie vince sulla personality** (da un OWE la forma è la
  specie): leggere sempre con `SideQuests_GetUnownLetter`.
- `firstTurn` = `battleTurnCounter == 0`; `unnoticed` = `!IsOWEAwareOfPlayer`
  all'impatto; `distance` in caselle.
- Var `VAR_SQ_<MISSIONE>`; flag 0x498-0x4CE (liberi 0x4CF-0x4FF, `save.md`).
  Sette var sono `VAR_GIFT_UNUSED_1..7`: Mystery Gift le azzera (`#error`).

### A, Maestro del lancio (fase 2)

- Camper Percorso 36; `VAR_SQ_THROW_MASTER` (layout di ogni var in
  `constants/side_quests.h`), conta da accettata. "Non notato" (D2): `unnoticed`;
  a OVERWORLD CATCH **spenta** lotta al primo turno con Poké/Great/Ultra, mai il
  TcloneR. "Da 5 caselle": `distance` del Pokémon **colpito**.
- `sThrowMasterTasks` e `quests.h` **allineate a mano**; `giveitem` passa dal
  randomizer (l'amuleto no). Amuleto già in borsa: lo script chiude.
- **Critica** (D3): `CriticalCapture` pubblica (la chiama `RollShakes`), tira
  solo con `ITEM_CATCHING_CHARM`; Master/**EASY CATCH** escono prima.

### B, C, J (fase 3)

- **B**: `SideQuests_OnWildBattleStart` in `StartWildBattleWithOWE`. **"Non
  notato" si legge a inizio contatto** (`SideQuests_NoteWildContact`). Non
  contano l'OWE che urta il giocatore né il Pokémon mandato.
- **C**: `FLAG_SQ_EEVEE_*`. Amicizia 200: **un livello non basta per Espeon** (220).
- **J**: **PLAYER IVs ≠ 0 riletto a ogni dialogo** (rifiuta; libro `??????`).
  `MULTI_STATS_HNS` è nell'ordine di `STAT_*`; `hypertrain` vuole un letterale.

### D, Starter di Oak (fase 4)

- `PalletTown_Lab_EventScript_Oak` (gruppo 11 num 4), a `call` in testa.
  `VAR_SQ_OAK_STARTERS`: bit 0-2 starter dato, 3-5 storia raccontata (la prima
  mostra il libro). Soglie 3/5/7 = `Oak_GetChallengesWon`.
- **`special Oak_GiveStarter` DOPO i `msgbox`** (riscrivono `VAR_RESULT`).
  OT "OAK", ID 15196; squadra piena = PC; PC pieno = `OakStarterNoRoom`.

### F, G e il venditore di Tappi (fase 5)

- **F**: `call` in testa a `NewBarkTown_Lab_EventScript_Elm`, **prima** dei rami
  di storia; aperta da `FLAG_SYS_POKEDEX_GET` e `VAR_NEWBARKTOWN_LABSTATE` ≥ 6.
  `sJohtoDexSteps` e `sJohtoDexBookSteps` **allineate a mano**.
- **G**: 18 tipi in `sTypeCollectorTypes` (ordine = `quests.h`); premio dato:
  bit 0-15, poi `FLAG_SQ_TYPES_PRIZE_16/17`. Conteggi in cache per frame.
- **Tappi**: montanaro a Via Vittoria 1F, `pokemart`; i Tappi di `giveitem`
  passano dal randomizer, quelli comprati no.

### E, Ball di Kurt e H, Rapporto Unown (fase 6)

- **E**: `call` in testa a `AzaleaTown_KurtsHouse_EventScript_Kurt`, prima dei
  rami 8-9; aperta da `VAR_AZALEA_TOWN_STATE` ≥ 3. `VAR_SQ_KURT_BALLS`: bit 0-6
  Ball usate **dall'accettazione** (`KurtBalls_OnCatch`), 7 accettata, 8-10
  premi dati. Il premio N scatta a N Ball; `sKurtBallPrizes`, `sKurtBalls` e
  `quests.h` allineate a mano. La Poké Ball non conta.
- **H**: `Scientist1` del laboratorio. `VAR_SQ_UNOWN_REPORT`: bit 0-2
  premi dati, 3 raccontata. Conto = `SideQuests_CountUnownLetters` (retroattivo).
  Passo finale: il Tappo si segna appena dato (bit 4); **niente
  `checkitemspace`** (non vede il randomizzato né due oggetti per tasca).
- `giveitem` sovrascrive `gStringVar1` e 0x8006/0x8007: richiamare lo special.

### I, Egg Survey e M, Safari Challenge (fase 7)

- **I**: `Route34_DayCare_hns` (4,3). `VAR_SQ_EGG_SURVEY`: bit
  0-3 uova **contate da noi** (`SideQuests_OnEggHatched`, accanto allo stat in
  `field_control_avatar.c`; niente base da `GAME_STAT_HATCHED_EGGS`), 4-6 premi,
  7 accettata. Soglie 1/3/5/7/10 in `sEggSurveyPrizes` (allineata a `quests.h`).
- **M**: custode (6,6), sotto la fila di trigger del bancone (y=5).
  `VAR_SQ_SAFARI_WARDEN`: bit 0-3 area, 4 accettata, 5 premio. L'area è la
  **mappa** del giocatore (`sSafariTargets`; **Absol della boscaglia non
  conta**).

### L, Censimento DexNav (fase 8)

- **Al** (`NewBarkTown_hns`, vaga, `FLAG_TEMP_2`). `VAR_SQ_DEXNAV_CENSUS` =
  premio ritirato (bit 0-15; 16-17 flag); `VAR_SQ_DEXNAV_CALL` = specie.
- **Specie da `gWildMonHeaders`** (`sCensusMaps`, erba+acqua, tutte le fasce),
  mai a mano; randomizer: MAP BASED = per slot, senza `CENSUS_STATE_RANDOM`.
- Ritiro tutto o niente: `DoesBagTakeAll` sugli id **già randomizzati**.
- **Chiamata solo da cattura nuova** (`newDexEntry`); `*dest = EOS` prima di
  comporre (StringVar1 ha il conteggio). Evoluzioni e scambi non chiamano.

### K, The strongest of all (fase 9)

- Cody (Cherrygrove, `FLAG_TEMP_1` senza Pokégear) e Cara (Vermilion):
  **stesso script** `CherrygroveCity_EventScript_AceTrainer`, un numero.
  Flag: accettata 0x4A7, premio ritirato `FLAG_SQ_ACE_PRIZE_START` + indice.
- **Tabella generata** (`tools/gen_ace_trainer_routes.py`, `--check` in CI):
  38 percorsi, 171 id. Ordine Johto poi Kanto = `sAcePrizes` = `sAceSubquests`,
  **allineate a mano**. "Battuto" = `HasTrainerBeenFought` (retroattivo).
- Aggancio in `SetBattledTrainersFlags` **dopo** i `FlagSet`; `VAR_SQ_ACE_CALL`
  = 2 slot da 6 bit (indice + 1) **accodati**: un allenatore può attaccare
  prima del passo della chiamata. Caps in `VAR_0x8008`, premio segnato prima.
- **Try Battle del debug**: opponentB 0xFFFF, `GetTrainerBFlag` va in overflow
  u16 e **accende 0x4FF**: non usarlo per provare stati del blocco 0x4A7+.

`src/quest_book.c` (port di `complex_quests`, PSF) legge lo stato da
`quest_log.c`. Ricetta: skill `add-quest`.

## Comandi e stato

- A apre le sottomissioni, B torna, R cambia filtro, Start
  ordina A-Z (le bloccate in fondo, per non rivelare i nomi), Select preferita.
  Lista circolare.
- **"NEW"** rosso finché il cursore non è passato sulla missione **al suo
  livello attuale** (2 bit: `seen` + `seenHigh`, `SAVE_VERSION 13`);
  `QuestLog_SyncSeen` all'apertura abbassa il salvato quando il livello scende.
- **Stato in cache** (`RebuildListOn`): se il libro cambierà lo stato, va riletto.
- Entrate: icona Missioni della striscia (`strip_menu.md`); `questlog
  QUEST_LOG_OPEN` da script, seguito da `waitstate` (chiede `SCREFF_HARDWARE`).
- `QUEST_BOOK_TEST_QUESTS`: a 0 prima del commit.

## Testi

- `done` = testo della missione completata (lo step lì è spesso lo 0);
  sottomissione non fatta = `??????`. `{STR_VAR_2}` = mappa dello step,
  `{STR_VAR_1}`/`{STR_VAR_3}` da `bufferText`. `map` NULL: niente "Location".
- **Nomi di missione: non oltre ~20 caratteri** (a fianco il glifo A e
  "NEW"; l'etichetta di stato parte a x=200). **Footer: massimo due righe**
  (~38 caratteri; la terza esce dal riquadro).
- Stato `REWARD`: con `desc` NULL il libro stampa "Your reward is waiting.
  Return to {mappa}!" (Red's Path); con un `desc` stampa quello (TcloneR).
- **Kanto** si sblocca con `FLAG_IS_CHAMPION`. TcloneR: 12 sottomissioni = `sRewards`.

## Immagini e grafica

- Immagini in due slot; **la stessa immagine non si ricrea**
  (`DestroySpriteAndFreeResources` libera foglio e palette condivisi); due
  oggetti con la stessa palette: `ShowPicture` distrugge prima il vecchio
  (se no magenta).
- Palette (indici contati sul `.png`): 1 e 6 = riquadro dell'immagine (**solo
  lì**), 2 carta, 3 righe, 4/5 cornice, 7/8 margine, 9-12 pannello blu;
  `menu_dark.pal` ridefinisce 1-12. Senza immagine 1 e 6 vanno al colore 10.
- **Testo scuro**: pal 15 è `sDarkTextPalette`; il testo chiaro sta sulla entry
  10, **non** sulla 2 (glifi A e R). Intestazione e lista: `GetHeaderColors()`.
- Palette 15 da `gStandardMenuPalette`. Righe: buffer da 48 byte, `StringAppendN`.

## GDB e mGBA

SaveBlock1: `flags` 6540, `vars` 6844; `gSaveBlock1Ptr` cambia (ASLR). Il libro
legge lo stato all'apertura: chiudilo e riaprilo. Guida: `docs/claude/emulator.md`.
