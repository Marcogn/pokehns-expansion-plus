---
paths:
  - "src/move_relearner.c"
  - "src/menu_specialized.c"
  - "src/pokemon_summary_screen*.c"
  - "include/config/pokemon.h"
  - "src/data/pokemon/level_up_learnsets/**"
---

# Ricorda mosse e learnset

Port della schermata di Soulgold (categorie nella schermata, liste limitate,
bug delle liste oltre 60 MT): `docs/plans/move-relearner-sg.md`.

- **Categorie nella schermata (fasi 2-3)**: ←/→ e L/R (letti grezzi come nel
  riassunto, non con `GetLRKeysPressed` che risponde solo in modalità tasti
  L/R) cambiano categoria (`TryCycleRelearnerPage`, `RebuildMoveRelearnerMoveList`).
  La categoria di apertura è `primaryState` e **va rimessa all'uscita**
  (`RestorePrimaryRelearnerPage`): `gMoveRelearnerState` è letto da
  `party_menu.c`. **Dal riassunto START apre e basta** (04/12, utente): niente
  L/R sul tag, `OpenMoveRelearnerFromSummary` riparte da LEVEL e prende la
  prima categoria con mosse; il tag segue `IsOnRelearnerMovesPage` (prima
  compariva anche in "dimentica mossa", dove START non fa niente). Decide `CanBoxMonRelearnMoves` (flag pagati
  inclusi), **tranne se apre uno script**: `gRelearnMode` `SCRIPT` (Pokémon
  dalla squadra, `ChooseMonForMoveRelearner`) **o `NONE`** (dal PC di
  `chooseboxmon`, che non lo tocca): niente ciclo, perché un NPC insegna la
  categoria che offre (quelli a Scaglia Cuore la tolgono per qualunque mossa:
  oggi solo Fallarbor e Two Island, mappe non di HnS). Per questo l'uscita verso il menu squadra rimette `NONE`:
  restava `PARTY_MENU` e il NPC successivo lo ereditava. Frecce laterali solo
  se c'è un'altra categoria (il ciclo gira in tondo: basta una direzione).
  **Differenza voluta da SG**: `sExtraRelearnerPages` ha anche LEVEL.
- **Scheda gare su SELECT (fase 3, 04/12)**: `ToggleRelearnerContestView`
  rianima gli stati `CONTEST_MODE` di expansion; la vista resta cambiando
  categoria e tornando dal riassunto, si apre sempre in lotta.
  `RELEARNERWIN_LEGEND` (`menu_specialized.c`, colonne 0-5, tile 0x26E dopo il
  sì/no) dice dove porta SELECT; per farle posto `RELEARNERWIN_MSG` è a
  `tilemapLeft` 7 (era 4), **stessa larghezza**: i messaggi lunghi
  ("X is trying to learn") stavano già al limite dei 176 px. In alto non c'è
  spazio: le due finestre partono dalla riga 0.
- **Titolo = categoria, icone del riassunto** (04/12): il titolo fra le frecce
  è `GetRelearnerCategoryTitle` (`menu_specialized.c`); tipo e categoria gare
  sono uno sprite `gSpriteTemplate_MoveTypes` (`MoveRelearnerShowHideTypeIcon`,
  dalla callback del cursore **e** da `ToggleRelearnerContestView`, che non la
  richiama). Le palette sono slot **fissi** 13-15 (`gTypesInfo[].palette`,
  `gContestCategoryInfo[].palette`), caricate con `LoadPalette` come nel
  riassunto: le palette a tag di questa schermata (cuori, frecce, icona
  fisico/speciale) prendono gli slot bassi, quindi non si toccano finché
  restano meno di 13.
- **Ritorno al riassunto di un Pokémon del PC** (#197): `MENU_STATE_RETURN_TO_FIELD`
  lo riapre con `PC_MON_CHOSEN` (`ShowPokemonSummaryScreen` legge box e posizione da
  `gSpecialVar_MonBoxId/MonBoxPos`). Con l'indice nudo e un modo RELEARNER
  `isBoxMon` restava falso (lo alzano solo `SUMMARY_MODE_BOX` e `PC_MON_CHOSEN`):
  il box letto come squadra, uovo, mosse a caso o `assertf` "INVALID MOVE".
  `gSpecialVar_0x8004` non è l'indice al ritorno (lo riscrivono imparare e
  rinunciare): vale `sMoveRelearnerStruct->partyMon`.
- `STR_VAR_3` (categoria) dopo il giro nel riassunto (dimentica mossa → B)
  resta giusto: la review lo dava sovrascritto, in emulatore non lo è (04/12).

- **Liste limitate (fase 1, 30/11)**: `MAX_RELEARNER_MOVES` è **100** (le MT
  del ramo `IS_HNS` di `tms_hms.h`; tutor 60, livello 40), con tre `STATIC_ASSERT`
  in `move_relearner.c` e `numMoves < MAX_RELEARNER_MOVES` nelle quattro liste.
  Con 60, Mew con 100 MT scriveva oltre `movesToLearn`: `assertf` "INVALID
  MOVE" (schermata blu) in `CreateLearnableMovesList`. Le mosse uovo sono
  l'unione degli stadi dalla forma attuale alla base (`GetRelearnerEggMoves`) e
  `HasRelearnerEggMoves` fa lo stesso giro: devono restare **allineate**, o il
  tag del riassunto mente. Con le mosse classiche (Gen 3) uno stadio
  intermedio senza voce in `gEggMoves_Gen3` non dà niente
  (`GetRelearnerStageEggMoves`): `GetSpeciesEggMoves` ripiegherebbe sulla
  lista moderna (Mr. Mime di Galar sopra Mime Jr.). Il valore di SG (160) non si copia (CLAUDE.md §2).

- **Ricorda mosse dal riassunto**: è una feature di expansion 1.15.2
  (`P_ENABLE_MOVE_RELEARNERS`), non di Soulgold. Hasep ne aveva però solo metà:
  `ShowRelearnPrompt()` disegnava il prompt e **nessuno gestiva START**.
  **Egg e tutor a pagamento (fase 7 di `overworld-catch`, 20/11)**:
  `P_ENABLE_MOVE_RELEARNERS` **TRUE** come in SG (verificato su `310bf6a9`: SG la
  tiene TRUE e chiude egg/tutor con i suoi `AreEggMovesUnlocked/AreTutorMovesUnlocked`;
  le MT restano libere, l'ho letto sul suo `CheckRelearnerStateFlag`). Con FALSE la
  finestra del tag (`tilemapLeft` 22 invece di 18) esce dallo schermo: "TM START"
  tagliato in "STAR", visto in emulatore, non da codice. Qui egg/tutor sono
  `P_FLAG_EGG_MOVES` = `FLAG_EGG_MOVES_UNLOCKED` (0x304, ex `FLAG_UNUSED_36`,
  `flags_hns.h`) e `P_FLAG_TUTOR_MOVES` = `FLAG_TUTOR_MOVES_UNLOCKED` (0x305),
  controllati **da soli** (senza `|| P_ENABLE`) in `move_relearner.c`, in
  `CheckRelearnerStateFlag` e in `move_relearner.inc`. Zero nei salvataggi vecchi
  = chiusi. Ordine del ciclo come SG: LEVEL, TUTOR, EGG, TM.
  `include/config/summary_screen.h` è incluso **prima** di `IS_HNS`: la guardia è
  `#ifdef POKEMON_HNS`. Maestri, script e testi di SG: Egg Move Master in
  `BlackthornCity_House3_hns` (NPC nuovo a (2,6)), Tutor Move Master in
  `OlivineCity_House3_hns` (NPC nuovo a (7,4): SG ha una House4 che qui non
  esiste). Prezzi (utente, 20/11): metà di SG, 44.444 / 22.222, metà ancora con
  `FLAG_IS_CHAMPION` (Lance battuto), 22.222 / 11.111. `checkmoney` vuole una
  costante: due rami, prezzo nel testo con `bufferstring`. Pagano e
  alzano il flag; la scelta della mossa resta nel riassunto. **Il "Move Tutor"
  a Scaglia Cuore di Blackthorn (stessa casa, (7,4)) non insegna più** (utente,
  04/12): le mosse di livello sono gratis dal riassunto, quindi venderle per
  una scaglia non aveva senso; ora spiega solo dove trovarle.
  Prova: frecce nella schermata da LEVEL: prima del pagamento il ciclo è
  LEVEL↔TM, dopo EGG si aggiunge, dopo TUTOR pure. Confronto fatto con SG
  `310bf6a9` (`Marcogn/soulgold`, lettura pubblica).
  Attenzione prima di gridare al bug sulla categoria LEVEL: `P_LVL_UP_LEARNSETS`
  qui è **GEN_7**, e con "modern moves" attivo il gioco usa quel learnset, non
  il gen 3 di `gLevelUpLearnsets_Gen3`. Le due tabelle non coincidono: Cyndaquil
  impara SMOKESCREEN a 6 in gen 1-6/8-9 ma EMBER a **8** in gen 7. Un Cyndaquil
  Lv6 che conosce solo Tackle e Leer quindi non ha davvero niente da ricordare,
  e `HasRelearnerLevelUpMoves` risponde giusto. Verificato con una build
  strumentata che stampava cache, specie, numero di voci del learnset e livello
  (`0101 0 155 18 1 6`): 18 voci = gen 7.

- **Learnset e relearner, da dove pesca**: `GetSpeciesLevelUpLearnset()` sceglie
  fra `gLevelUpLearnsets_Gen3` e `gSpeciesInfo[].levelUpLearnset` (gen 7) in base
  a `tx_Mode_Modern_Moves`, che si imposta **solo a inizio partita** — il
  challenge menu è raggiungibile unicamente da `oak_speech_hns.c`. Creazione e
  relearner passano entrambi da lì, senza bypass: dentro una stessa partita non
  possono divergere. Verificato in emulatore: un Pidgey Lv7 creato ora nasce con
  TACKLE + PECK + SAND ATTACK, cioè il gen 7.
  Da ricordare: **le mosse di livello 1 arrivano solo alla creazione**.
  `MonTryLearningNewMoveAtLevel` cerca solo entry con `level ==` il livello
  appena guadagnato, quindi un livello 1 non è mai raggiungibile salendo. E
  `GiveBoxMonInitialMoveset` tiene le **ultime quattro** mosse disponibili al
  livello di cattura, scartando le prime: per un selvatico di livello alto è
  normale che il relearner offra mosse che non ha mai avuto.
