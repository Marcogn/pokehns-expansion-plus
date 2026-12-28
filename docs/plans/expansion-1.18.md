# Piano: motore fino a pokeemerald-expansion 1.18.0

**Stato (28/12): fase 1 fatta, PR #340 da unire nel branch del piano. Branch: `plan/expansion-1.18`.**

## 1. Cosa si fa

Si porta il motore dalla base di HnS (fra 1.15.1 e 1.15.2) alla **1.18.0**, a
tappe. `master` resta sul motore vecchio e riceve tutto in una volta, quando
il branch è alla 1.18.0. Al giocatore non deve cambiare niente, salvo le
correzioni: le funzioni nuove restano spente finché non hanno un loro piano.

## 2. Decisioni prese (utente, 28/12)

- Una tappa alla volta fino all'ultima versione, su un branch dedicato;
  merge in `master` solo alla fine, alla 1.18.
- **Niente lotte 12 contro 12.** Il codice arriva lo stesso con la 1.16: non
  si usa.
- Volute dopo la migrazione, ognuna col suo piano: **Battle Info**, **Victory
  Catch** (lotte speciali delle missioni), **miniera**, **Bring X Pick Y** per
  le rivincite del Dojo, mass outbreak a Johto e Kanto, icone compresse.
  **Champions**: da valutare regola per regola.

## 3. Fatti verificati

- **Base comune**: il tag 1.15.3 è antenato delle tappe. Ogni PR del piano,
  chiusura compresa, si unisce con un **merge commit**: uno squash
  perde la base e rimette tutti i conflitti.
- **Id stabili**: specie (1574), strumenti (872) e mosse (840) con un numero
  esplicito hanno lo stesso valore da 1.15.3 a 1.18.0; le abilità crescono
  (305 → 314) e nessuna cambia numero.
- **Salvataggi, da controllare a ogni tappa**: `include/global.h` cambia dentro
  SaveBlock1 e 2 (`dailySeed` al posto di 4 byte liberi, `padding` dopo
  `giftRibbons`, campi `u16` che diventano `enum Species`/`enum Item`, blocco
  Safari dietro `OW_ALLOW_SAFARI_SAVING`). Oggi: SaveBlock1 `0x3e10`,
  SaveBlock2 `0xfb4`, SaveBlock3 `0x70` (`nm -S pokehns.elf`).
- **`GEN_LATEST` resta `GEN_9`** anche nella 1.18.0 (`GEN_CHAMPIONS` è
  `GEN_9 + 1`): le regole di Champions non si accendono da sole.
- **`gPlayerParty` / `gEnemyParty`** diventano `gParties[...]` con il commit
  `70340c113`; da noi sono 1606 usi in `src` e `include`. Nella 1.16 i nomi vecchi funzionano
  ancora, deprecati; upstream annuncia che `gEnemyParty` sparisce nella 1.17.
- **Script di migrazione** di upstream: 1.16 `consolidate_decorations.py`,
  `migrate_regional_dexes.py`, `remove_loadspritegfx.py`,
  `trainer_pic_migration`; 1.17 `update_moneybox_and_coinbox_commands.py`.
- Trappole del merge (INCGFX, attese doppie, confronto della grafica):
  `.claude/rules/expansion_sync.md`.

## 4. Spazio misurato

Con la 1.15.3: ROM 32.329.972 B (**96,35%**), EWRAM 255.088 B (97,31%, 7.056
liberi). La CI avvisa al 98% e si ferma al 99,5%. Il costo delle tappe non è
misurato: si scrive qui a ogni fase. Se la ROM supera il 98%, le icone
compresse (circa 700 KB) si anticipano nel branch.

Punti in conflitto con il nostro branch alla 1.15.3 (`git merge-tree`),
**cumulativi**; "codice" è `src/` senza `src/data/`:

| Fino a | Totale | Codice | Codice in più |
| --- | --- | --- | --- |
| `780805f16` (prima del 12v12) | 322 | 184 | 184 |
| `70340c113` (12v12) | 419 | 265 | 81 |
| 1.16.0 | 552 | 385 | 120 |
| 1.16.4 | 646 | 452 | 67 |
| 1.17.3 | 1161 | 575 | 123 |
| 1.18.0 | 1297 | 687 | 112 |

## 5. Fasi

Ogni fase è un merge vero del punto indicato. **Cancello comune** (oltre alla
colonna): build; `make check BUILD=hns` intero; `smoke.py --maps`;
`check_waitstates.py`; confronto della grafica con la fase prima; dimensioni e
offset dei tre SaveBlock confrontati; un salvataggio fatto con la ROM della
fase prima si carica con squadra, borsa e opzioni uguali (emulatore); ogni
correzione nostra con un test che fallisce senza. All'inizio di ogni fase si
unisce `master`. Se una fase non sta in una sessione, si ferma a un commit
intermedio di upstream che compila e si aggiunge una riga alla tabella.

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | 1.15.3 | Opus | fatta: #340 |
| 2 | fino a `780805f16`: enum delle specie, bacche, messaggi di lotta, ricorda mosse | Opus | messaggio unico per più statistiche e FAST WEATHER come prima; ricorda mosse aperto da tutte le sue vie |
| 3 | `70340c113`: `gParties`, e conversione dei nostri usi con uno script | Opus | nessun `gPlayerParty`/`gEnemyParty` nei nostri file; EWRAM misurata; una lotta in doppio contro due allenatori e una con un compagno, in emulatore |
| 4 | 1.16.0: rifacimento dei cambi di statistica, immagini degli allenatori, Pokédex regionali | Opus | Pokédex di Johto con lo stesso ordine; immagini degli allenatori confrontate; ARCEUS FORMULAS verdi |
| 5 | 1.16.4 | Opus | cancello comune |
| 6 | 1.17.3: Champions, Victory Catch, mass outbreak, terreni, porte | Opus | nessuna opzione di `include/config` che cambia valore senza dirlo; Victory Catch e mass outbreak spenti; monete e soldi nei negozi (emulatore) |
| 7 | 1.18.0: Battle Info, miniera, Bring X Pick Y, Safari, summary | Opus | nessuna opzione di `include/config` che cambia valore senza dirlo; Battle Info spenta (L in lotta fa quello di prima); summary nello stile nostro; Zona Safari giocata |
| 8 | revisione dell'intero diff (`/code-review`), giro delle schermate nei due temi, documenti, PR di chiusura in `master` | Opus | CI verde; **serve il `.srm` dell'utente**: si carica e si gioca; ROM consegnata |

## 6. Scartato, e perché

- **Fermarsi alla 1.15.3 e portare le funzioni una a una**: Battle Info e Bring
  X Pick Y andrebbero riscritte sul codice vecchio.
- **Un solo merge alla 1.18.0**: 1297 conflitti insieme, senza un punto in cui
  la build e i test dicano dove si è rotto qualcosa.
- **Unire in `master` a ogni versione**: decisione dell'utente.
