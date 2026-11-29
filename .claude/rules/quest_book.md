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

Le 13 missioni secondarie hanno il loro piano: `docs/plans/side-quests.md`.

## Missioni secondarie: fondamenta (`src/side_quests.c`)

- **Ogni cattura passa da `SideQuests_OnCatch`** (`struct SideQuestCatch`):
  in lotta da `RecordSideQuestCatch` in `Cmd_givecaughtmon`
  (`battle_script_commands.c`), solo se `GiveCapturedMonToPlayer` non dà
  `MON_CANT_GIVE`; nel lancio da `GiveCaughtMon` (`overworld_catch.c`). Mai
  per un lancio a vuoto o una Ball che si rompe. Una missione che conta
  catture si aggancia **lì**, non in uno dei due posti.
- `species` è quella salvata, e **per un Unown la specie vince sulla
  personality**: in lotta normale è `SPECIES_UNOWN` con la lettera nella
  personality; da un OWE (lancio o lotta toccandolo) è la specie forma
  (`SPECIES_UNOWN_B`...) con una personality qualsiasi, e la A è
  `SPECIES_UNOWN` con lettera A (`CreateMonFromOWE`). Leggere sempre con
  `SideQuests_GetUnownLetter`.
- `firstTurn` = `gBattleResults.battleTurnCounter == 0` (sale a fine turno);
  `trainerMon` = TcloneR. Campi del lancio: `unnoticed` (`!IsOWEAwareOfPlayer`
  all'impatto), `thrownFromLand`, `targetOnWater`, `distance` (caselle, dal
  record del lancio).
- Var `VAR_SQ_<MISSIONE>` già nominate per A, B, D, E, F, G, H, I, K, L; 16
  flag da `SIDE_QUEST_FLAGS_START` (0x498) da nominare nella fase che li usa.
  Sette var sono `VAR_GIFT_UNUSED_1..7`: con `FREE_MYSTERY_GIFT` FALSE la build
  si ferma (`#error` in `side_quests.c`).

### A, Maestro del lancio (fase 2)

- Camper sul Percorso 36 a (52,17), `Route36_EventScript_ThrowMaster`;
  tutto in `VAR_SQ_THROW_MASTER` (layout in `constants/side_quests.h`).
  Libro `QUEST_SOURCE_FUNC`, nessuno slot proprio.
- Conta **solo da accettata e fino all'amuleto** (`ThrowMaster_OnCatch`).
  "Non notato" (D2): lancio con `unnoticed`; a OVERWORLD CATCH **spenta** una
  lotta al primo turno con Poké/Great/Ultra, mai il TcloneR. "Da 5 caselle":
  `distance` è il Pokémon **colpito**. "In acqua" vale anche dal Surf (gli
  OWE d'acqua nascono solo in Surf, `ShouldSpawnWaterOWE`).
- Premi: `sThrowMasterTasks` e le sottomissioni in `src/data/quests.h`
  **allineate a mano**. `giveitem` passa dal randomizer (le Ball cambiano,
  l'amuleto no). Amuleto già in borsa: lo script lo salta e chiude.
- **Critica** (D3): `CriticalCapture` è pubblica, la chiama anche `RollShakes`;
  tira solo con `ITEM_CATCHING_CHARM`. `CAPTURE_GUARANTEED` (Master, **EASY
  CATCH**) esce prima. Fasce sulle catture contro il totale 482 di HnS.

### B, C, J (fase 3; testi e prove nel piano §5.3)

- **B**: studentessa fuori dalla palestra (7,33); `VAR_SQ_NINJA` = conto
  (bit 0-2), accettata (3), premio dato (4).
  `SideQuests_OnWildBattleStart` sta in `StartWildBattleWithOWE` prima dei
  rami. **"Non notato" si legge a inizio dello script di contatto**
  (`SideQuests_NoteWildContact`): poi ogni OWE è allertato. Non contano
  l'OWE che urta il giocatore (`TryTrigger...` dice chi si è mosso) né il
  Pokémon mandato contro un selvatico.
- **C**: vecchia del 1F della Villa di Azzurropoli (vecchio testo prima di
  Red's Path completo). `FLAG_SQ_EEVEE_*` (0x498-9). Amicizia 200: **un
  livello non basta per Espeon** (soglia 220).
- **J**: cintura nera fuori dal Dojo (47,13), flag `FLAG_SQ_HYPER_*`
  (0x49A-C). **PLAYER IVs ≠ 0 riletto a ogni dialogo** (rifiuta; se non
  finita, `??????`). Servizio solo Lv 100: prima volta gratis su tutte
  (`Hyper_TrainAll`), poi Tappo = una, Tappo d'Oro = tutte; **non vende
  tappi** (utente). Nessun tappo preso se niente è allenabile
  (`Hyper_CanTrainAny`). `MULTI_STATS_HNS` è **nell'ordine di `STAT_*`**:
  `hypertrain` vuole un letterale (sei `HyperStatCase`).

### D, Gli starter di Oak (fase 4)

- Oak (`PalletTown_Lab_EventScript_Oak`, **gruppo 11 num 4**: in
  `map_groups.h` `MAP_x = num | group << 8`), a **`call`** all'inizio, così
  il discorso di prima continua anche dopo un no. `VAR_SQ_OAK_STARTERS`: bit
  0-2 starter dato, 3-5 storia raccontata (la prima mostra il libro).
- Soglie 3/5/7 = conteggio di `RedsPath_IsChallengeWon` (`Oak_GetChallengesWon`).
  Libro: attesa (`{STR_VAR_1}` sfide mancanti), poi `REWARD` con lo starter.
- **`special Oak_GiveStarter` va DOPO i `msgbox`**: `msgbox` lascia un suo
  valore in `VAR_RESULT` e `Common_EventScript_GiftMon` lo legge. OT "OAK",
  ID 15196 (`OTID_STRUCT_PRESET`), Ball Poké; squadra piena = PC (come C);
  PC pieno = `MON_CANT_GIVE`, ramo `OakStarterNoRoom`.

`src/quest_book.c` è il port di `complex_quests` (PSF); lo stato lo legge da
`quest_log.c`. Ricetta per una missione: skill `add-quest`, `quest-log.md` §6;
verifiche e ricette GDB nell'appendice del piano.

## Comandi e stato

- A apre le sottomissioni, B torna, R cambia filtro, Start
  ordina A-Z (le bloccate in fondo, per non rivelare i nomi), Select preferita.
  Lista circolare (Su dalla prima voce: "Close").
- **"NEW"** rosso finché il cursore non è passato sulla missione **al suo
  livello attuale** (2 bit: `seen` + `seenHigh`, `SAVE_VERSION 13`);
  `QuestLog_SyncSeen` all'apertura abbassa il salvato quando il livello scende.
- **Stato in cache** (`RebuildListOn`): se il libro cambierà lo stato, va riletto.
- Entrate: icona Missioni della striscia (`strip_menu.md`); `questlog
  QUEST_LOG_OPEN` da script, seguito da `waitstate` (chiede `SCREFF_HARDWARE`).
- **Missioni di prova**: `QUEST_BOOK_TEST_QUESTS` in `constants/quests.h`: a 0 prima del commit.

## Testi

- `struct QuestStep` (`desc`, `map`, `sprite`, `spriteType`) da
  `QuestLog_GetStep`; `done` = step della missione completata (spesso lo 0);
  `struct QuestSubquestInfo` (nome, testo, mappa, immagine, etichetta; prima
  di averla fatta si vede `??????`). `{STR_VAR_2}` = mappa dello step;
  `{STR_VAR_1}`/`{STR_VAR_3}` li riempie `bufferText` (TcloneR: cloni fatti e del
  prossimo premio). `map` NULL non stampa "Location".
- **Nomi di missione: non oltre ~20 caratteri** (a fianco il glifo A e
  "NEW"; l'etichetta di stato parte a x=200). **Footer: massimo due righe**
  (~38 caratteri; la terza esce dal riquadro).
- Stato `REWARD`: con `desc` NULL il libro stampa "Your reward is waiting.
  Return to {mappa}!" (Red's Path); con un `desc` stampa quello (TcloneR).
- **Kanto** si sblocca con `FLAG_IS_CHAMPION`. **TcloneR**: 12 sottomissioni,
  una per premio di `sRewards`: le due liste vanno allineate a mano.

## Immagini e grafica

- `QUEST_SPRITE_OBJECT/ITEM/MON`, due slot alternati, vecchio distrutto dopo il
  nuovo; **la stessa immagine non si ricrea** (`DestroySpriteAndFreeResources`
  libera foglio e palette condivisi). Due immagini oggetto con la stessa
  palette non si creano "nuovo prima, vecchio dopo" (magenta): `ShowPicture`
  distrugge prima il vecchio. Gli oggetti si distruggono con quella funzione
  (con `OW_GFX_COMPRESS` il foglio resterebbe in VRAM).
- Palette (indici contati sul `.png`): 1 e 6 = riquadro dell'immagine (**solo
  lì**), 2 carta, 3 righe, 4/5 cornice, 7/8 margine, 9-12 pannello blu;
  `menu_dark.pal` ridefinisce 1-12. Senza immagine 1 e 6 vanno al colore 10.
- **Testo scuro**: pal 15 è `sDarkTextPalette`; il testo chiaro sta sulla entry
  10, **non** sulla 2 (glifi A e R). Intestazione e lista: `GetHeaderColors()`.
- La palette 15 si carica da `gStandardMenuPalette` (PSF ereditava quella del
  campo). Righe limitate a un buffer da 48 byte con `StringAppendN`.

## GDB e mGBA

- SaveBlock1: `flags` 6540, `vars` 6844; **`gSaveBlock1Ptr` cambia a ogni
  ritorno al campo (ASLR)**: rileggilo prima di scrivere. Il libro legge lo
  stato all'apertura: chiudilo e riaprilo. Guida: `docs/claude/emulator.md`.
- **Tema via GDB**: `challengeSettings.darkUi` (bit 2 del byte a
  `gSaveblock3 + 47`); azzerarlo dà il tema chiaro.
- In una ROM di prova a mano: `NewGameInitData` lascia `OneTypeChallenge` a 0
  (= tipo Normale: i Pokémon di altro tipo finiscono nel PC), il valore "off" è 31.
