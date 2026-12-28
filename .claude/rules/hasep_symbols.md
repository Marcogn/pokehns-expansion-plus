---
paths:
  - "include/hasep_symbols.h"
  - "src/hasep_symbols.c"
  - "tools/hasep_symbols.py"
  - "ld_script_modern.ld"
  - "ld_script_test.ld"
  - "src/battle_controller_player.c"
  - "src/event_object_movement.c"
  - "src/field_camera.c"
  - "src/field_move.c"
  - "src/fldeff_flash.c"
  - "src/pokemon.c"
  - "src/region_map.c"
  - "src/script.c"
  - "src/sprite.c"
  - "src/fieldmap.c"
  - "src/heal_location.c"
  - "src/hasep_app.c"
  - "include/hasep_app.h"
  - "src/pokemon_summary_screen.c"
  - "src/quest_log.c"
---

# Tabella dei simboli per le app companion (`HASEPSYM`)

Serve al fork di PokeDaisy (`Marcogn/pokedaisy-hasep-support`). PokeDaisy
riconosce le ROM per SHA-1 e usa indirizzi cablati per *quella* build: ogni
build di Hasep sposta RAM e codice, quindi la ROM dichiara da sé dove stanno le
cose e il fork le legge per nome. Analisi: HnS 2.0.6 ricompilato dal sorgente
coincide con la release in tutta la EWRAM, Hasep no (party +0x58, borsa +0xC...).

- **Formato**: header `struct HasepSymbolsHeader` (magic `HASEPSYM`, formato,
  versione del layout, dimensione voce, puntatore alla fine) subito dopo
  l'header RHH, poi voci da 48 byte `{char name[44]; u32 value}`. Il linker
  script tiene le due sezioni (`.text.header_hasep`, `.text.hasep_symbols`) e
  definisce `__hasep_symbols_end`; senza quelle righe `--gc-sections` le butta.
- **Esportare un simbolo**: `HASEP_EXPORT(sym)` a livello di file. Una
  funzione o tabella `static` si esporta **dal suo file** (così non cambia
  linkage): oggi `battle_controller_player.c`, `event_object_movement.c`,
  `field_camera.c`, `field_move.c`, `fieldmap.c`, `fldeff_flash.c`, `heal_location.c`, `pokemon.c`,
  `pokemon_summary_screen.c`, `quest_log.c`, `region_map.c`, `script.c`, `sprite.c`. Quelli di EXPAND (camera, ordine
  degli sprite, controlli bloccati, palette e grafica degli oggetti) servono
  alla riga nativa `pk_wide` che il fork costruisce dalla tabella. `HASEP_EXPORT_VALUE` per
  espressioni (`gTrainers[DIFFICULTY_NORMAL]`) e costanti.
- **Le funzioni hanno il bit Thumb** (valore dispari), come i puntatori a
  funzione del gioco e come li vuole PokeDaisy.
- **Layout**: il fork riusa gli offset di HnS 2.0.6 (BattlePokemon 0x88,
  SpeciesInfo 0x10C, SaveBlock1 party 0x23C...). Gli `STATIC_ASSERT` in
  `hasep_symbols.c` li fissano: se uno salta, alza
  `HASEP_SYMBOLS_LAYOUT_VERSION` e aggiorna il fork. **Un nome esportato è
  un'API**: non rinominarlo senza aggiornare il fork.
- **Cosa usa il fork, da PLUS.11**: `gEnemyParty` / `gBattlerPartyIndexes` /
  `gBattleStruct` (squadra avversaria, SHINY ODDS con `SHINY_ODDS` = ciò che il
  gioco disegna, non le probabilità dell'opzione sfida), `gPlayerAvatar` (bici e
  surf: in HnS sta 0x30 *prima* di `gObjectEvents`; dal PokeRide `flags` è `u16`, byte basso
  a +0 come prima, `transitionFlags` spostato in coda: +5/+7 e dimensione invariati), gli id dei Repellenti e
  `REPEL_LURE_MASK`. Un'app che non trova un nome si comporta come prima.
- **FREE FLIGHT del fork (PokeDaisy 1.6.0), da PLUS.12**: le funzioni di sprite, griglia della mappa e suoni
  (`CreateSprite`, `MapGridGetMetatileBehaviorAt`, `PlaySE`, ...), `CB2_Overworld`, `gPaletteFade`, l'uccello di FLY
  (`gFieldEffectObjectTemplate_Bird`), i follower, `sMapConnectionFlags` (da `fieldmap.c`), `sHealLocations` con
  `HEAL_LOCATION_SIZE` / `HEAL_LOCATION_COUNT` (da `heal_location.c`: la voce è di 8 byte, non 6) e `MAP_GROUP_COUNT`
  (un **indirizzo**, l'array di `data/map_group_count.h`, sotto un nome maiuscolo che lo script stampa come costante)
  con `MAP_GROUPS_COUNT` (lo script lo controlla con `nm` come un indirizzo: `ADDRESSES`). Movimenti, suoni e terreni di atterraggio sono quelli di HnS 2.0.6: gli `STATIC_ASSERT`
  `HasepFlight*` li fissano, con gli offset di ObjectEvent / Sprite / MapHeader / HealLocation che `pk_flight.c` usa, se uno salta il volo del fork va aggiornato. Verificato con il `mgba_dump` del fork:
  decollo da New Bark Town, Percorso 27, atterraggio; il percorso panoramico calcolato dall'app fino a Cherrygrove.
- **Il volo attraversa confini che a piedi non si passano**: 29 collegamenti `_hns` su 219 uniscono mappe con tileset
  primario diverso, e `LoadMapFromCameraTransition` caricava solo il secondario (mappa illeggibile fino a un warp).
  Lo fa `LoadConnectedMapTilesets` (`fieldmap.c`); `CameraUpdate` ridisegna la vista. Non togliere nessuno dei due.
  Limite che resta: in VRAM c'è un solo primario, quindi la striscia della mappa lasciata, finché è a schermo, ha i
  metatile del nuovo (un riquadro d'acqua fra Amarantopoli e il Percorso 38). Con un warp sullo stesso punto è uguale.
- **ARCEUS FORMULAS, da PLUS.12**: con l'opzione accesa `CalculateMonStats` non è la formula classica, e il fork
  calcola da sé le statistiche dei box del PC (`readPcBoxes` → `gen3Stats`; quelle della squadra le legge dalla
  RAM). Esportati `gSaveBlock3Ptr`, `SAVEBLOCK3_EXTRA_OPTIONS_OFFSET` (0x60, `STATIC_ASSERT`) e
  `ARCEUS_FORMULAS_MASK` (1): il fork (1.6.1.2) legge la modalità dal vivo e usa `hasepArceusStats`, un port di
  `GetArceusMaxHP`/`GetArceusStat` (float a 32 bit compresi), con test sui valori del nostro C. **Una modifica alla
  formula delle statistiche va portata anche lì.** L'editor del salvataggio del fork non apre ROM sopra i 16 MB:
  Hasep non ci passa.
- **Da PLUS.22 (issue #330)**, tutto facoltativo per l'app (nome assente = come prima):
  - `gLocalTime` (ore a +2); `SAVEBLOCK1_DAYCARE_STEPS_OFFSET`; `gPokemonStoragePtr`; evoluzioni per scambio.
  - **Oggetti: l'app chiama `HasepApp_UseItemOnMon`**, non `ExecuteTableBasedItemEffect` (che ha 6 argomenti, e
    l'app ne passa 4): tiene le regole del menu (sfida senza EV, Shedinja). Una sfida nuova che blocca un oggetto
    dal menu va aggiunta lì. Restituisce TRUE = nessun effetto.
  - Riepilogo: `SUMMARY_*_OFFSET` sono **valori** perché la struct è 0x800 byte più corta di quella di HnS 2.0.6
    (0x38C0, non 0x40C0). La `MainCB2` statica si esporta come `SummaryScreen_MainCB2` (`ALIASES` nello script).
  - Box: l'app rifà `BoxMonToMon` + `CalculateMonStats` (natura delle mente, allenamento speciale, PS persi, stato).
    `gHasepEqualizedBaseStat` = sfida delle statistiche uguali. **Un termine nuovo nelle statistiche va anche lì.**
  - **Libro delle missioni: `gHasepQuests*`, una copia in EWRAM tenuta da `hasep_app.c`** (l'app non può chiamare le
    ~50 funzioni di stato). Contiene solo ciò che il libro mostra: segreti e indizi si decidono qui, con
    `QuestLog_GetText` / `QuestLog_GetSubquestText`, le stesse del libro. Una missione per frame, dopo
    `SideQuestMarks_SetDirty`. **Quelle lente (tipi, censimenti, box) si preparano a pezzi** (`QuestLog_PreparePiece`):
    intere costano fino a 7 frame, e solo su un salvataggio avanzato; a pezzi, al massimo 84k cicli su 281k. Una
    missione nuova che scorre Pokédex o box va aggiunta lì. `gHasepQuestsReady` = tutte lette. Un segreto nuovo del
    libro va messo in quelle due funzioni, non in `quest_book.c`. Spazio finito per righe, luoghi o testi:
    lo dicono i test "Companion app: ..." (`test/hasep_app.c`).
- `gHasepAppScratch[32]` (EWRAM) è la RAM dove l'app scrive argomenti e lo
  script del PC; HnS usava la coda inutilizzata della EWRAM.
- **Verifica**: `tools/hasep_symbols.py pokehns.gba --elf pokehns.elf`
  confronta ogni indirizzo con `nm` (esce 1 su un errore). Verificato anche dal
  vivo con `mgba_dump` del fork: party, SaveBlock, borsa e mapsec letti dalla
  tabella su una nuova partita; PC ovunque, Volo (verso Cherrygrove), Flash
  (Grotta Oscura) ed EXPAND (centro esatto in 59/60 e 203/204 frame) con le
  chiamate dell'app agli indirizzi della tabella.
