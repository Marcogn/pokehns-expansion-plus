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
- **Unown: la specie vince sulla personality** (lotta: `SPECIES_UNOWN` con la
  lettera nella personality; da un OWE: la specie forma `SPECIES_UNOWN_B`...,
  la A è `SPECIES_UNOWN`). Leggere sempre con `SideQuests_GetUnownLetter`.
- `firstTurn` = `battleTurnCounter == 0`; `trainerMon` = TcloneR; `unnoticed`
  = `!IsOWEAwareOfPlayer` all'impatto; `distance` in caselle.
- Var `VAR_SQ_<MISSIONE>`; 16 flag da 0x498 (usati 0x498-0x4A1). Sette var
  sono `VAR_GIFT_UNUSED_1..7`: Mystery Gift acceso le azzererebbe (`#error`).

### A, Maestro del lancio (fase 2)

- Camper Percorso 36 (52,17); tutto in `VAR_SQ_THROW_MASTER` (layout in
  `constants/side_quests.h`); libro `QUEST_SOURCE_FUNC`. Conta **da accettata
  all'amuleto**. "Non notato" (D2): lancio con `unnoticed`; a OVERWORLD CATCH
  **spenta** lotta al primo turno con Poké/Great/Ultra, mai il TcloneR. "Da 5
  caselle": `distance` del Pokémon **colpito**; "in acqua" vale anche dal Surf.
- `sThrowMasterTasks` e `quests.h` **allineate a mano**; `giveitem` passa dal
  randomizer (l'amuleto no). Amuleto già in borsa: lo script chiude.
- **Critica** (D3): `CriticalCapture` pubblica (la chiama `RollShakes`), tira
  solo con `ITEM_CATCHING_CHARM`; Master/**EASY CATCH** escono prima.

### B, C, J (fase 3; prove in `docs/claude/side-quests-history.md`)

- **B**: studentessa (7,33); `VAR_SQ_NINJA` conto 0-2, accettata 3, premio 4.
  `SideQuests_OnWildBattleStart` in `StartWildBattleWithOWE`. **"Non notato" si
  legge a inizio contatto** (`SideQuests_NoteWildContact`). Non contano l'OWE che
  urta il giocatore né il Pokémon mandato.
- **C**: vecchia della Villa 1F (vecchio testo prima di Red's Path completo);
  `FLAG_SQ_EEVEE_*`. Amicizia 200: **un livello non basta per Espeon** (220).
- **J**: cintura nera (47,13), `FLAG_SQ_HYPER_*`. **PLAYER IVs ≠ 0 riletto a ogni
  dialogo** (rifiuta; libro `??????`). Solo Lv 100: prima volta gratis
  (`Hyper_TrainAll`), poi Tappo = una stat, Tappo d'Oro = tutte; non vende tappi.
  `MULTI_STATS_HNS` è nell'ordine di `STAT_*`; `hypertrain` vuole un letterale.

### D, Starter di Oak (fase 4)

- `PalletTown_Lab_EventScript_Oak` (**gruppo 11 num 4**), a **`call`** in testa.
  `VAR_SQ_OAK_STARTERS`: bit 0-2 starter dato, 3-5 storia raccontata (la prima
  mostra il libro). Soglie 3/5/7 = `Oak_GetChallengesWon`.
- **`special Oak_GiveStarter` DOPO i `msgbox`** (riscrivono `VAR_RESULT`).
  OT "OAK", ID 15196; squadra piena = PC; PC pieno = `OakStarterNoRoom`.

### F, G e il venditore di Tappi (fase 5)

- **F**: `call` in testa a `NewBarkTown_Lab_EventScript_Elm`, **prima** dei rami
  di storia; aperta da `FLAG_SYS_POKEDEX_GET` e `VAR_NEWBARKTOWN_LABSTATE` ≥ 6.
  `sJohtoDexSteps` e `sJohtoDexBookSteps` **allineate a mano**.
- **G**: aiutante (`LOCALID_TYPE_AIDE`, 10,6); 18 tipi in `sTypeCollectorTypes`
  (ordine = `quests.h`); premio dato: bit 0-15, poi `FLAG_SQ_TYPES_PRIZE_16/17`.
  Le forme regionali hanno la loro voce di Pokédex. Conteggi in cache per frame.
- **Tappi**: montanaro a Via Vittoria 1F (29,4), `pokemart`; i Tappi dati con
  `giveitem` passano dal randomizer, quelli comprati no.

### E, Ball di Kurt e H, Rapporto Unown (fase 6)

- **E**: `call` in testa a `AzaleaTown_KurtsHouse_EventScript_Kurt`, prima dei
  rami 8-9; aperta da `VAR_AZALEA_TOWN_STATE` ≥ 3. `VAR_SQ_KURT_BALLS`: bit 0-6
  Ball usate **dall'accettazione** (`KurtBalls_OnCatch`), 7 accettata, 8-10
  premi dati. Il premio N scatta a N Ball (non a una Ball precisa);
  `sKurtBallPrizes`, `sKurtBalls` e `quests.h` allineate a mano. La Poké Ball
  non conta. Lista mancanti: `KurtBalls_BufferMissing` mette `\n`/`\p` da sé.
- **H**: `Scientist1` del laboratorio (`switch` in testa; senza medaglia
  `FLAG_BADGE01_GET` dice il vecchio testo). `VAR_SQ_UNOWN_REPORT`: bit 0-2
  premi dati, 3 raccontata. Conto = `SideQuests_CountUnownLetters` (retroattivo).
  Passo finale: Tappo d'Oro + Choice Scarf; il Tappo si segna appena dato
  (bit 4): **niente `checkitemspace`**, che non vede l'oggetto randomizzato
  né due oggetti sulla stessa tasca; si controlla ogni `giveitem`.
- `giveitem` sovrascrive `gStringVar1` e 0x8006/0x8007: richiamare lo special
  prima del testo successivo.

### I, Egg Survey e M, Safari Challenge (fase 7)

- **I**: ragazzo nuovo in `Route34_DayCare_hns` (4,3). `VAR_SQ_EGG_SURVEY`: bit
  0-3 uova **contate da noi** (`SideQuests_OnEggHatched`, accanto allo stat in
  `field_control_avatar.c`; niente base da `GAME_STAT_HATCHED_EGGS`), 4-6 premi,
  7 accettata. Soglie 1/3/5/7/10 in `sEggSurveyPrizes` (allineata a `quests.h`).
- **M**: `Warden` nell'ingresso del Safari (`FuchsiaCity_SafariZoneEntrance_hns`,
  (6,6): **vicino all'addetto del Safari, che fa pagare**). `VAR_SQ_SAFARI_WARDEN`
  (era di K): bit 0-3 area, 4 accettata, 5 premio. L'area è la **mappa** del
  giocatore (`sSafariTargets`: Beldum spiaggia, Castform boscaglia, Bagon
  caverna, Absol montagna; **Absol compare anche nella boscaglia e non conta**).
  Il Safari non apre il libro: Start chiede di uscire.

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
- **Kanto** si sblocca con `FLAG_IS_CHAMPION`. **TcloneR**: 12 sottomissioni
  allineate a mano a `sRewards`.

## Immagini e grafica

- Immagini in due slot alternati; **la stessa immagine non si ricrea**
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

- SaveBlock1: `flags` 6540, `vars` 6844; **`gSaveBlock1Ptr` cambia a ogni
  ritorno al campo (ASLR)**: rileggilo prima di scrivere. Il libro legge lo
  stato all'apertura: chiudilo e riaprilo. Guida: `docs/claude/emulator.md`.
