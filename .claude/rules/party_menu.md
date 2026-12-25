---
paths:
  - "src/party_menu.c"
  - "src/swsh_party_menu.c"
  - "src/party_menu_dispatch.c"
  - "src/party_menu_shared.inc.c"
  - "tools/party_menu_dup.py"
  - "include/party_menu*.h"
  - "include/swsh_party_menu.h"
  - "src/data/swsh_party_menu.h"
  - "test/swsh_party_menu.c"
  - "tools/gen_party_menu_variant.py"
---

# Menu squadra (classico e SwSh)

- **Menu squadra SwSh**: due varianti compilate insieme. `include/party_menu_variant.h`
  e `src/party_menu_dispatch.c` si aggiornano **a mano** dopo aver aggiunto o tolto
  una funzione non `static` in `party_menu.c`. `tools/gen_party_menu_variant.py`
  **non li scrive** (verificato l'08/12: prima questa nota diceva il contrario):
  dopo un `make hns` legge i simboli di `party_menu.o`, toglie i prefissi, trova
  le firme e scrive l'elenco in `/tmp/variant.json`; esce con errore se una
  firma non si trova.
- **Codice condiviso: `src/party_menu_shared.inc.c`** (piano
  `docs/plans/party-menu-dedup.md`, chiuso l'08/12). 301 funzioni uguali nelle
  due varianti; il file è incluso **in fondo** a `party_menu.c` e (prima
  dell'`#endif` finale) a `swsh_party_menu.c`, quindi ogni variante le compila
  con i propri `static` e il proprio prefisso: simboli e ROM come se fossero
  copiate. Il Makefile salta i `*.inc.c` (`C_SRCS`), `scaninc` segue l'include:
  toccarlo ricompila tutte e due.
  - **Funzione nuova che serve a entrambe**: si scrive solo nel condiviso; se
    è `static`, il prototipo va in testa a **tutte e due** le varianti (blocco
    "Defined in party_menu_shared.inc.c"), se no `-Werror` per dichiarazione
    implicita. Una funzione chiamata da una sola variante non va nel condiviso
    (`-Wunused-function`).
  - **`#define` di dati** (`tHP`, `tSlot*`, `tKeepOpen`): le varianti li hanno a
    metà file, il condiviso li ridefinisce prima delle funzioni che li usano.
    Due testi uguali con macro diverse **non** sono la stessa funzione.
  - **`python3 tools/party_menu_dup.py`**: senza argomenti conta;
    `--check` (in CI, `build.yml`) esce 1 se una funzione uguale sta in
    entrambe le varianti; `--apply` la sposta, aggiungendo in coda al
    condiviso e ai prototipi.
  - **Le 117 rimaste diverse** sono volute (layout e flusso della SwSh di SG,
    codice FRLG morto): classi nel §5.2 del piano. Un fix su una di quelle va
    cercato anche nell'altra variante: F1-F7 del §5.3 erano fix rimasti in un
    file solo (livello dopo una Caramella Esp., `VAR_SURF_MON_SLOT`, Frontier,
    MN in cattura, Sub, strumenti importanti).
  - **Livello e mosse da Caramella** (comune dal §5.3):
    `sLevelUpMoveLearningInProgress` (EWRAM, in tutte e due) si alza in
    `ItemUseCB_RareCandy` solo se il livello sale; `RestoreLevelAfterMoveSummary`
    riscrive `sFinalLevel` al ritorno dal summary solo con il flag alzato.

- **Toggle del follower nel menu squadra**: esisteva solo in `party_menu.c`
  (`MENU_PKMN_FOLLOWER`, `CursorCb_PkmnFollower`, `followerEnable`). In
  `swsh_party_menu.c` non c'era **niente**: svista, non scelta. Portato. Il
  codice di disegno delle voci è identico fra i due file, quindi il port è una
  copia di cinque pezzi: enum (prima di `MENU_FIELD_MOVES`, che indicizza le
  mosse campo come `MENU_FIELD_MOVES + j`), voce in `sCursorOptions`, colore
  nel loop di disegno, append in `SetPartyMonFieldSelectionActions`, e
  `GetFirstLiveMonIndex` e `CursorCb_PkmnFollower` (oggi nel condiviso).

- **`swsh_party_menu.c`** si è portato dietro roba di Soulgold mai agganciata
  (`Task_ShinGenome` era già lì). Controlla con
  `nm --defined-only build/hns/src/swsh_party_menu.o` prima di scrivere un doppione:
  un simbolo senza prefisso di variante è una collisione di link che aspetta.
- **`ExecuteTableBasedItemEffect` ha sei parametri** (`modifyStats`, `itemCount`):
  il port della SwSh ne passava quattro, compilava, e applicava caramelle e
  vitamine **due volte** (+2 livelli, statistiche +0). La prima chiamata di
  `ItemUseCB_Medicine`/`RareCandy` è una prova con `modifyStats = 0`, che però
  sospende solo EXP/livello, EV e affetto: HP, PP e stato li applica lei.
  Portando un file, confronta le firme delle funzioni che chiama.
- **Livello riscritto dopo il summary** (F1, 08/12): `sFinalLevel` da solo
  non dice se un passaggio di livello sta insegnando mosse; una Caramella
  senza salita lo lasciava pieno e il ritorno dal summary di «dimentica una
  mossa» (MT, tutore) lo scriveva sul Pokémon successivo. Conta
  `sLevelUpMoveLearningInProgress`, alzato solo se il livello sale. Il
  sottomenu Ricorda mosse del menu squadra è spento
  (`P_PARTY_MOVE_RELEARNER` FALSE): `SetPartyMonLearnMoveSelectionActions`
  non si vede in gioco.

## Aspetto della SwSh (kit, piano `ui-restyle` fase 2)

- **BG**: 0 righe, 2 messaggi e liste (char block 0-1); 1 testata, palla e pannello
  a destra, 3 pagina (char block 2-3). Kit in pal 0. Le tile sono contate in testa a
  `src/data/swsh_party_menu.h`, con `STATIC_ASSERT`: una finestra nuova va aggiunta lì.
- **Lo stato di una riga è solo la sua palette** (pal 3-8, `GetSlotPalette`): i pixel
  usano sempre gli stessi indici (`SLOT_COLOR_*`, `include/swsh_party_menu.h`). Un
  colore nuovo passa da `test/swsh_party_menu.c` (contrasto, otto combinazioni).
- Nome, livello e numeri si toccano: **si ridisegna tutta la riga**
  (`DisplayPartyPokemonData`), mai un pezzo. Unica eccezione i PS che scorrono
  (`RedrawPartyPokemonHP`, solo i numeri): tutta la riga a ogni punto costa più di un
  fotogramma e la barra rallentava (86 contro 56 per una Pozione). `DrawSlotBody` ignora i rettangoli parziali.
- **Pokémon sotto il cursore = `*GetCurrentPartySlotPtr()`**, non `gPartyMenu.slotId`:
  in Scambia, Sposta, Fusione e Ricarica il cursore è `slotId2`.
- **Nome, strumento e tasti si nascondono** con una lista o un messaggio aperti
  (`UpdateSelectedMonInfoVisibility`): chi apre o chiude una finestra a mano deve chiamarla.
- **Le liste non sono del modulo Menu**: in fondo al file `Menu_ProcessInput` e simili
  sono macro verso `Popup_ProcessInput`, per il codice condiviso. Chi copia
  codice con `Menu_*` sopra quel punto parla col modulo vero, che qui non ha cursore.
- Le righe di una lista sono alte 16 px, meno se non entrano (undici azioni: 14).
- `PartyMenuInternal` viene da `Alloc`, **non azzerato**: un campo nuovo va
  inizializzato in `InitPartyMenu`.
- `SWSH_PARTY_BATTLE_DETAILS` e `SWSH_PARTY_MENU_PC_ACCESS` sono FALSE: il disegno del
  primo non c'è più, del secondo restano i blocchi `#if`.
