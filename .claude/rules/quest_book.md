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

- **B**: studentessa fuori dalla palestra di Fucsiapoli (7,33);
  `VAR_SQ_NINJA` = conto (bit 0-2), accettata (3), premio dato (4).
  `SideQuests_OnWildBattleStart` sta in `StartWildBattleWithOWE` prima dei
  rami. **"Non notato" si legge a inizio dello script di contatto**
  (`SideQuests_NoteWildContact`): dopo l'approccio ogni OWE è allertato. Il
  Pokémon mandato contro un selvatico azzera il dato (non è un tocco).
- **C**: la vecchia del 1F della Villa di Azzurropoli (prima di Red's Path
  completo dice il vecchio testo). Flag
  `FLAG_SQ_EEVEE_*` (0x498-9). Amicizia 200: **un livello non basta per
  Espeon** (soglia 220, +2 per livello da 200).
- **J**: cintura nera fuori dal Dojo (47,13), flag `FLAG_SQ_HYPER_*`
  (0x49A-C). **PLAYER IVs ≠ 0 riletto a ogni dialogo** (rifiuta; se non
  finita, `??????`). Servizio solo Lv 100: prima volta gratis su tutte
  (`Hyper_TrainAll`), poi Tappo = una, Tappo d'Oro = tutte; **non vende
  tappi** (utente). Nessun tappo preso se niente è allenabile
  (`Hyper_CanTrainAny`). `MULTI_STATS_HNS` è **nell'ordine di `STAT_*`**:
  `hypertrain` vuole un letterale (sei `HyperStatCase`).

`src/quest_book.c` è il port della schermata di PSF `complex_quests`
(`src/quests.c`). Lo stato lo legge da `quest_log.c`, mai da bit propri.
**Le verifiche per fase (25/10), le ricette GDB e i flag usati stanno
nell'appendice del piano.** Ricetta per aggiungere una missione: skill
`add-quest` e `quest-log.md` §6.

## Comandi e stato

- A apre le sottomissioni, B torna (cursore ripristinato), R cambia filtro, Start
  ordina A-Z (le bloccate in fondo, per non rivelare i nomi), Select preferita.
  La lista è circolare (Su dalla prima voce va su "Close", come tutte le liste).
- **"NEW"** rosso finché il cursore non è passato sulla missione **al suo
  livello attuale** (mai vista / attiva / premio / completata, 2 bit: `seen` +
  `seenHigh`, `SAVE_VERSION 13`). `QuestLog_SyncSeen` all'apertura abbassa il
  salvato senza NEW quando il livello scende (TcloneR: premio ritirato). Limite:
  premio ritirato e successivo già maturato senza aprire il libro restano
  allo stesso livello, niente NEW.
- **Stato in cache**: `RebuildListOn` legge ogni missione una volta
  (`ReadQuestStates` → `sBook->states`). Se il libro un giorno cambierà lo
  stato (premio dal libro), va riletto.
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
- **Kanto** si sblocca con `FLAG_IS_CHAMPION`, non con l'ottava medaglia.
- **TcloneR**: 12 sottomissioni, una per premio di `sRewards`: **le due liste
  vanno tenute allineate a mano**.

## Immagini e grafica

- `QUEST_SPRITE_OBJECT/ITEM/MON`, due slot alternati, vecchio distrutto dopo il
  nuovo; **la stessa immagine non si ricrea** (`DestroySpriteAndFreeResources`
  libera foglio e palette condivisi). Due immagini oggetto con la stessa
  palette non si creano "nuovo prima, vecchio dopo" (magenta): `ShowPicture`
  distrugge prima il vecchio. Gli oggetti si distruggono con quella funzione
  (con `OW_GFX_COMPRESS` il foglio resterebbe in VRAM).
- Tile e tilemap sono di PSF; cambiano le palette. Indici contati sul `.png`
  (= `.4bpp`): 1 e 6 = riquadro dell'immagine (**solo lì**), 2 carta, 3 righe
  tratteggiate, 4/5 cornice oro, 7/8 margine, 9-12 pannello blu. `menu_dark.pal`
  ridefinisce 1-12. Senza immagine `SetPictureBoxVisible(FALSE)` mette 1 e 6 al
  colore 10 (pannello).
- **Testo scuro**: pal 15 è `sDarkTextPalette`; il testo chiaro sta sulla entry
  10 e **non** sulla 2 (i glifi A e R sono una pillola bianca con la lettera
  sulla 2). Intestazione e lista usano `GetHeaderColors()`.
- La palette 15 si carica da `gStandardMenuPalette` (PSF ereditava quella del
  campo). Righe limitate a un buffer da 48 byte con `StringAppendN`.

## GDB e mGBA

- Offset in SaveBlock1: `flags` 6540, `vars` 6844; **`gSaveBlock1Ptr` cambia a
  ogni ritorno al campo (ASLR)**: rileggilo subito prima di scrivere, o la
  scrittura va nella copia vecchia. Il libro legge lo stato all'apertura:
  chiudilo e riaprilo dopo ogni scrittura. `interrupt` è asincrono: aspetta
  "SIGINT" prima dei comandi.
- **Tema via GDB**: `IsDarkUiEnabled` legge `challengeSettings.darkUi` (bit 2 del
  byte a `gSaveblock3 + 47`); azzerarlo dà il tema chiaro.
- `xdotool search --class mgba` restituisce **due** finestre: i tasti arrivano
  solo all'ultima (`tail -1`).
