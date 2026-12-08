---
paths:
  - "src/party_menu.c"
  - "src/swsh_party_menu.c"
  - "src/party_menu_dispatch.c"
  - "include/party_menu*.h"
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
- **Codice condiviso: `src/party_menu_shared.inc.c`** (dal 08/12, fase 1 del
  piano `docs/plans/party-menu-dedup.md`). 301 funzioni identiche nelle due
  varianti stanno lì e sono incluse **in fondo** a `party_menu.c` e (prima
  dell'`#endif`) a `swsh_party_menu.c`: ogni variante le compila con il proprio
  prefisso, quindi i simboli sono quelli di prima. Regole: **una funzione
  che serve a tutte e due si scrive nel file condiviso, non in uno solo**
  (`python3 tools/party_menu_dup.py --check`, in CI, fallisce se la copi in
  entrambi); i `#define` di dati (`tHP`, `tSlot*`) che le varianti hanno a
  metà file sono ridefiniti in testa al condiviso; una funzione condivisa che
  chiama una cosa dichiarata solo dopo ha bisogno del prototipo in testa alla
  variante. Restano separate le 117 con corpo diverso: un fix su una di
  quelle va cercato anche nell'altra variante (il toggle del follower qui
  sotto è nato così). Censimento delle 92 piccole: §5.2 del piano; i fix
  rimasti a metà (F1-F7) sono stati portati (§5.3). Una funzione resa uguale nei due file si sposta
  con `--apply`, che aggiunge in coda al condiviso (prima dell'08/12 lo
  riscriveva da zero). Il Makefile salta i `*.inc.c`.

- **Toggle del follower nel menu squadra**: esisteva solo in `party_menu.c`
  (`MENU_PKMN_FOLLOWER`, `CursorCb_PkmnFollower`, `followerEnable`). In
  `swsh_party_menu.c` non c'era **niente**: svista, non scelta. Portato. Il
  codice di disegno delle voci è identico fra i due file, quindi il port è una
  copia di cinque pezzi: enum (prima di `MENU_FIELD_MOVES`, che indicizza le
  mosse campo come `MENU_FIELD_MOVES + j`), voce in `sCursorOptions`, colore
  nel loop di disegno, append in `SetPartyMonFieldSelectionActions`, e copie
  `static` di `GetFirstLiveMonIndex` e `CursorCb_PkmnFollower` (static, quindi
  nessuna collisione di link con la variante classica).

- **`swsh_party_menu.c`** si è portato dietro roba di Soulgold mai agganciata
  (`Task_ShinGenome` era già lì). Controlla con
  `nm --defined-only build/hns/src/swsh_party_menu.o` prima di scrivere un doppione:
  un simbolo senza prefisso di variante è una collisione di link che aspetta.
- **Caramelle e vitamine applicate DUE volte dal menu SwSh.** Il bug più
  istruttivo trovato finora, perché **compilava**.
  `ExecuteTableBasedItemEffect` in Soulgold ha **sei** parametri, qui ne aveva
  **quattro**: mancavano `modifyStats` e `itemCount`. Chi ha portato
  `swsh_party_menu.c` ha adattato le chiamate **cancellando i due argomenti in
  più**. Il compilatore è contento e il comportamento cambia in silenzio:
  - `ItemUseCB_Medicine` e `ItemUseCB_RareCandy` chiamano la funzione una prima
    volta per decidere «si può usare?». In SG quella è una prova a vuoto
    (`modifyStats = 0`); qui **applicava l'oggetto davvero**. Poi
    `ItemUse_Apply*` lo applicava una seconda volta, e ne veniva tolto **uno
    solo** dalla borsa;
  - il prompt «quanti?» passa `tItemCount` all'applicazione. Senza quel
    parametro ne applicava 1 e ne toglieva N.
  **Il sintomo segnalato era però un altro**: la finestra dei passaggi di
  livello mostrava **+0 su tutte e sei le statistiche**. Motivo: la prima
  applicazione (la "prova") faceva salire di livello, e le due istantanee
  before/after dentro `ItemUse_ApplyExpCandy` venivano prese **entrambe dopo**.
  Con una Caramella Rara lo stesso bug si vedeva invece come **+2 livelli**.
  **Il menu classico non è mai stato toccato**: `party_menu.c` non ha né la
  prova né il flusso multi-oggetto, chiama una volta sola con le istantanee
  attorno. Solo `swsh_party_menu.c` era rotto.
  Attenzione a cosa `modifyStats` sospende davvero: **non** è un dry run
  generale. HP, PP e status vengono applicati dalla prova e non sono mai
  riapplicati — è per questo che la seconda chiamata nel menu esiste solo per
  EV e caramelle. Rimandati sono solo EXP/livello, EV e affetto.
  Verificato in emulatore sul salvataggio dell'utente: Caramella Rara su
  Larvitar Lv20 → **Lv21** (non 22), differenze reali (+2 HP, +2 ATT, +1 DIF,
  +0 ATT.SP, +1 DIF.SP, +2 VEL); 3 Caramelle Esp. XS → esp. da 11 576 a
  **11 876**, e una quarta singola → **11 976**. Prima ne sarebbero arrivati
  100 in tutti e tre i casi.
  **La regola generale, che vale per ogni prossimo port:** quando porti un file
  da Soulgold, **confronta le firme delle funzioni che chiama**, non solo il
  file. Un argomento in meno compila; una feature in meno no.
- **Livello riscritto dopo il summary** (F1, 08/12): `sFinalLevel` da solo
  non dice se un passaggio di livello sta insegnando mosse; una Caramella
  senza salita lo lasciava pieno e il ritorno dal summary di «dimentica una
  mossa» (MT, tutore) lo scriveva sul Pokémon successivo. Conta
  `sLevelUpMoveLearningInProgress`, alzato solo se il livello sale. Il
  sottomenu Ricorda mosse del menu squadra è spento
  (`P_PARTY_MOVE_RELEARNER` FALSE): `SetPartyMonLearnMoveSelectionActions`
  non si vede in gioco.
