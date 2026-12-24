# Piano: far girare i test che servono a Hasep

**Stato (24/12): fasi 1-3 fatte (la 3 in #290), resta la chiusura in `master`.** Branch: `plan/test-suite`. I test non di lotta sono verdi e in CI dal 22/12 ([`polish-1.md`](polish-1.md) §3). Chiude #7.

## 1. Serve davvero? (domanda dell'utente, 24/12)

Senza questo piano il gioco funziona allo stesso modo: è una rete di sicurezza, non una correzione. Il taglio deciso:

- **Fase 1, serve.** Hasep modifica il codice di lotta e `/upstream-sync` porta quello degli altri: con 1.871 rossi fissi un bug nuovo non si vede.
- **Fase 2, solo in parte.** ARCEUS FORMULAS e le opzioni spente. ~~Level scaling, Nuzlocke, TcloneR e alfa: un test quando si tocca di nuovo quel codice.~~ **Superato lo stesso giorno dall'utente**: tutto ciò che c'è va reso verificabile e i test sono obbligatori (§4.3).
- **Fase 3, ridotta.** A mano e sulle PR che toccano la lotta, non a ogni push.

**Nessun test va disattivato o saltato per far tornare il verde.** Uno che non ha più senso si toglie con il commit che spiega perché.

## 2. Fasi

| # | Fase | Modello | Cancello |
| --- | --- | --- | --- |
| 1 | **Runner e rossi.** Il runner gioca con la modalità consigliata; ogni rosso ha una causa e il test o il gioco si corregge. | Opus 5.6 | `make check BUILD=hns` intero senza FAIL, INVALID né ASSUMPTION_FAIL; `TEST_SCOPE=core` verde; `make hns` e `smoke.py --maps` verdi (si tocca `src/`). |
| 2 | **Test nuovi, pochi.** ARCEUS FORMULAS (danno, statistiche, cura) e le modalità **spente** (tipo Folletto, Vigore, Sincronismo, Baccacedro, mosse moderne, abilità leggendarie). | Opus 5.6 | Ogni test nuovo fallisce se si toglie la riga di gioco che prova; suite intera ancora verde. |
| 3 | **CI ridotta e chiusura.** Job di lotta con `workflow_dispatch` e sulle PR che toccano `src/battle*`, `data/battle*`, `include/config/battle.h`, `src/data/moves_info.h`, `src/data/abilities.h`, `test/**`. Poi PR verso `master`. | Sonnet 5.6 | Il job gira verde una volta a mano e una da PR, con la durata scritta qui; una PR di soli documenti non lo avvia. |

## 3. Scartato, e perché

- **La suite di lotta a ogni push**: porterebbe la CI da circa 5 a circa 20 minuti anche per modifiche che con la lotta non c'entrano.
- **Riscrivere i nomi in maiuscolo in 4.900 test**: conflitti a ogni sync. Il runner ignora le maiuscole (limite: un nome scritto con le maiuscole sbagliate non si nota più).
- **Portare le regole di lotta alla Gen 9 per far passare i test**: le regole Gen 3 di `include/config/battle.h` sono scelte di HnS. Il test dichiara la generazione che prova.

## 4. Com'è andata

### 4.1 Fase 1, com'è stata fatta (24/12)

**Cancello passato** (ROM e suite costruite su `44a30372` più questa fase):

| suite intera | PASS | FAIL | INVALID | ASSUMPTION_FAIL | TO_DO | KNOWN_FAILING |
| --- | --- | --- | --- | --- | --- | --- |
| prima (`15042b6f`) | 2565 | 1871 | 17 | 37 | 628 | 10 |
| dopo | 4486 | 0 | 0 | 0 | 629 | 11 |

- Durata 8 min 40 s su 4 core, con la build della ROM in parallelo. I totali (5.136 e 5.132) non si confrontano: un `ASSUMPTION_FAIL` può essere contato da più processi. Per nome, i test sono gli stessi più 2 del libro delle missioni.
- `TEST_SCOPE=core` verde (159), `make hns` verde (96,34% dei 32 MB), `smoke.py --maps` verde (484 mappe).
- `TO_DO` e `KNOWN_FAILING` sono di expansion: test mai scritti e difetti già noti a loro.

**Perché erano rossi 1.871 test**
- Quasi tutti per due motivi del **runner**, non della lotta: i nomi in maiuscolo di HnS e le modalità tutte a zero (niente Folletto, niente Vigore...), che nessuna partita nuova ha. Ora il runner chiama `SetRecommendedGameMode()`, la stessa funzione della partita nuova (`src/new_game.c`), così i due elenchi non possono divergere.
- 28: i nomi regionali (`PONYTA-G`). 24: il messaggio unico per più statistiche. 17: regole di Gen 3. 18 saltati: sonno Gen 3, e la condizione di Bisharp che in HnS è la seconda evoluzione.

**I 3 rossi senza spiegazione** (`can_use_all_moves` ×2, `trainer_slides`): **non sono bug**. HnS ha cambiato di proposito `ChooseMoveOrAction_Doubles` ("Fix battle factory doubles ai bug", 11/09): una mossa sull'alleato deve valere **più** di 100, non almeno 100. Provato rimettendo `<`: tornano verdi. Nei primi due ora i nemici hanno un'abilità diversa, quindi Skill Swap ed Entrainment servono su di loro: nessuna mossa è stata tolta.

**Codice di gioco toccato, senza effetto in partita**: `B_SLEEP_TURNS` e `B_MULTIPLE_TARGETS_DMG` letti con `GetConfig()`, che nella ROM rende lo stesso valore; la mossa Tossina lascia scegliere la regola ai test.

**Trovato e lasciato com'è**: in doppio un allenatore **senza alcun flag IA** dà 100 a ogni bersaglio, se stesso compreso, e può usare una mossa su di sé (visto con Memento). Con i flag di base non succede. È così anche in expansion 1.15.2.

**Handoff per la fase 2 (Opus 5.6)**
- Come si lanciano e le trappole: `.claude/rules/tests.md`.
- Tre prototipi già provati, da riscrivere: danno Arceus (Lv 50, attacco e difesa 100, potenza 40, HP 300: classico 19, Arceus 50); Dragartigli su Clefable con il Folletto acceso e spento; Megacalcio su Geodude con Vigore acceso e spento. Le opzioni si cambiano in `GIVEN` scrivendo in `gSaveBlock3Ptr->challengeSettings`: il runner le rimette a posto prima di ogni test.

### 4.2 Fase 2, com'è stata fatta (24/12)

**Cancello passato.** 25 test nuovi, solo in `test/` (nessuna riga di gioco toccata). Suite intera: 4.511 PASS (4.486 + 25), 0 FAIL, INVALID e ASSUMPTION_FAIL, 9 min su 4 core.

| file | cosa prova |
| --- | --- |
| `test/arceus_formulas.c` (6) | statistiche, natura, PS in proporzione al cambio (squadra, box, Pensione), prelievo a 0 PS invece di 65.000, pozioni dal menu |
| `test/battle/arceus_formulas.c` (9) | danno base, stadi, STAB, doppia debolezza e resistenza, Divinazione, selvatici ridotti per medaglie (e non il giocatore né gli allenatori), pozioni in lotta |
| `test/game_modes.c` (5) | mosse moderne (livello e uovo), abilità leggendarie, Sincronismo, Baccacedro dal menu |
| `test/battle/game_modes.c` (5) | tipo Folletto (Pokémon e mosse), Vigore, Baccacedro tenuta e usata |

- **Valori attesi indipendenti dal gioco**: le statistiche vengono dalle formule di PKHeX rifatte in Python in `float` a 32 bit; il danno è calcolato a mano dalla formula. Mew ai livelli 58 e 59 distingue i `float` dalla matematica esatta (166 contro 167, 241 contro 242).
- **Prova che falliscono**: 29 modifiche a `src/`, provate a gruppi che non si toccano, almeno una per test. Ogni volta è caduto il test previsto.
- **La prova è servita**: il primo test di Divinazione restava verde anche senza la sua formula. Il calcolo a parte vale solo se chi l'ha usata è uscito dal campo; ora il test fa il cambio.
- Nessun bug trovato nel gioco.

**Non coperto**: la stima delle pozioni dell'IA (`battle_ai_items.c`) e della Baccacedro nei suoi cambi (`battle_ai_switch.c`).

### 4.3 Estensione chiesta dall'utente: tutte le funzioni di Plus (24/12)

"Ogni funzione la vorrei testata e vorrei che ci fosse scritto che devono essere fatti i test."

- **114 test nuovi.** Cosa copre ogni file e cosa resta fuori, con il motivo: [`test-coverage.md`](../claude/test-coverage.md). Restano fuori disegno, script delle mappe e Pokémon nel campo: il runner non ha una mappa né un occhio.
- **L'obbligo è scritto** in CLAUDE.md §9, `tests.md` e nelle skill `next-phase`, `new-plan`, `pr-review` (senza test né motivo: bloccante), `add-quest`, `doc-sync`.
- **Codice di gioco**: solo `SortBoxSlots` non più `static`, per poterla provare. Nessun bug trovato nel gioco.
- **Prova che falliscono**: circa 120 modifiche a `src/`, una alla volta; ogni test nuovo è caduto almeno una volta. In `EvolveSpeciesForLevel` due controlli si coprono a vicenda con i dati di oggi: togliendone uno solo non cambia niente, togliendoli entrambi il test cade.
- **Rosso in CI, corretto**: un test del Nuzlocke contava sulla squadra vuota, e il runner non la svuota. Ripetuti tutti i `test/*.c` con squadra e scatole riempite prima di ogni test: era l'unico.
- **Verifiche**: suite intera 4.623 PASS, 0 FAIL, INVALID e ASSUMPTION_FAIL (prima degli ultimi 2 test, che stanno in `core`); `core` 279 PASS; `make hns` e `smoke.py --maps` verdi (484 mappe).

**Handoff per la fase 3 (Sonnet 5.6)**
- I test nuovi in `test/*.c` girano già in CI con `core-tests`; quelli in `test/battle/` solo col job da fare.
- La lista dei percorsi del §2 non basta: danno, tipi e modalità passano anche da `src/pokemon.c`, `src/item.c`, `src/ow_abilities.c` e `src/new_game.c`. Aggiungerli, o scrivere qui perché no.
- Il job ha bisogno degli stessi pacchetti di `core-tests` (`libelf-dev` compreso) e di `make check BUILD=hns -j$(nproc) -O`.

### 4.4 Fase 3, com'è stata fatta (24/12)

**Fatto**
- `.github/workflows/battle-tests.yml`: suite intera sulle PR che toccano i suoi `paths` e con `workflow_dispatch`. File a parte perché GitHub filtra i percorsi per workflow, non per job. Non è un controllo obbligatorio: con un filtro, le altre PR resterebbero in attesa di un run che non parte.
- `paths`: la lista del §2 più quella dell'handoff, `include/config/**`, costanti e dati di lotta, specie, strumenti e tipi, e i file fuori dal motore che `test/battle` prova o che il motore chiama (`caps.c`, `overworld_catch.c`, `wild_encounter_ow.c`, `move.c`; dalla review: header di lotta, macro degli script, `trainer_pools.c`, `level_scaling.c`, `randomizer.c`, `nuzlocke.c`). La regola per tenerla in pari è in `tests.md`.
- **Trovato**: in questo repo un `ASSUMPTION_FAIL` usciva con 0, perché il `Makefile` imposta `TEST_SKIP_IS_FAIL` solo per l'organizzazione di expansion. Ora lo passano entrambi i job di test.

**Verifiche**
- Test usa-e-getta con `ASSUME(FALSE)`: senza il flag uscita 0, con il flag uscita 2.
- Suite intera in locale col flag: uscita 0, 4.625 PASS, 11 min 13 s build compresa.
- Job dalla PR #290: verde, 13 min 24 s, 4.625 PASS.
- Job a mano (API REST, ref del branch di sessione): verde, 12 min 22 s. La [documentazione](https://docs.github.com/en/actions/how-tos/manage-workflow-runs/manually-run-a-workflow) chiede il file sul branch di default: l'API lo ha accettato lo stesso dopo il primo run da PR. Il pulsante nella pagina Actions non è stato provato.
- **Non verificato**: che una PR di soli documenti non lo avvii. Il filtro guarda l'intero diff della PR ([sintassi, "Git diff comparisons"](https://docs.github.com/en/actions/reference/workflows-and-actions/workflow-syntax)), quindi su #290 parte a ogni push. Si vede alla prima PR di soli documenti dopo il merge.
- Limite della stessa pagina: con oltre 3.000 file nel diff il filtro può non far partire il job (riguarda al più un `/upstream-sync` enorme: lì si lancia a mano).

**Handoff per la chiusura**
- Dopo il merge di #290: PR `plan/test-suite` → `master` (skill `next-phase` §4b), con CI verde, `/pr-review` sull'intero diff e la ROM del branch provata in emulatore (si tocca `src/`, fasi 1 e 2).

## 5. Archivio: la situazione fino al 22/12

I passi 1-3 sono fatti; il 4 è il piano qui sopra.

Misure del 12/10/2026 su `668cfc6d`; i fatti del
paragrafo qui sotto ricontrollati il 23/11 su `8e77fd4a` (la funzione ha
ancora un parametro, `include/overworld.h:44`, e il test su R c'è ancora;
R ora lancia le Ball, non apre più il DexNav).

### Da dove si partiva

`make check` non è mai passato, e non per colpa di Hasep:

- **In HnS upstream i test non compilano.** `test/test_runner.c` include
  `fake_rtc.h` prima di `global.h`, e `fake_rtc.h` (modificato da HnS per
  `tx_Features_RTCType`) usa `gSaveBlock3Ptr` senza includere la struct.
  Entrambi i file sono identici a `PokemonHnS-Development/pokehns-expansion`
  master (`167aa6d`), la cui CI lancia `make check` sul target Emerald, che
  fallisce già prima (CLAUDE.md §8). Gli autori originali non li hanno mai
  fatti passare.
- **In Hasep c'è un errore in più, nostro:** `test/overworld_speedup.c` chiama
  `OverworldSpeedup_AdditionalIterations(speed, overworld)`, ma da `cf6c286b`
  (R al DexNav) la funzione ha un solo parametro, e il test "Holding R drops
  the overworld back to 1x" descrive un comportamento che non esiste più.
- `test/save.c` fissa dimensioni del salvataggio non più vere (§8).

Con le due correzioni di compilazione applicate a mano, la suite completa
(`make check BUILD=hns`) gira: in 30 minuti su 4 core, prima di essere
interrotta, **3 849 risultati, 1 856 PASS, ~1 480 FAIL**, 168 TODO, 12
INVALID, 1 CRASH. Quasi tutti i fallimenti sono test di lotta.

Esempio analizzato: "Will-O-Wisp burns target" fallisce con `Unmatched
MESSAGE` a `test/battle/status1/burn.c:56`. Il testo del messaggio nel codice
è identico all'atteso, quindi la causa è nel flusso della lotta di HnS (o in
una sua configurazione), non nella stringa. **Non ancora trovata.**

### Cosa interessava

| gruppo | file | test (circa) | tocca Hasep? |
| --- | --- | --- | --- |
| non di lotta | `test/*.c` | 145 | **sì**: salvataggi, Pokémon, daycare (uova shiny), borsa, overworld, testo, random |
| lotta | `test/battle/**` | 4 900 | in parte: meccaniche di expansion, che Hasep tocca poco (Court Change, Trainer Catch) |
| compressione | `test/compression/**` | — | no |

### Il piano di allora

1. **Compilare.** `#include "global.h"` in `include/fake_rtc.h`; aggiornare
   `test/overworld_speedup.c` alla firma attuale e togliere il test su R;
   sistemare `test/save.c` alle dimensioni vere, ricavate dagli
   `STATIC_ASSERT` di `src/save.c` (non copiate a mano).
2. **Solo i test non di lotta.** Il Makefile prende i test da
   `TEST_SRCS_IN := $(wildcard test/*.c test/*/*.c test/*/*/*.c)`; una
   variabile (es. `TEST_SCOPE=core`) che lo restringa a `test/*.c`. Da
   verificare che il runner di lotta (`test/test_runner_battle.c`) linki
   senza i test di lotta. Obiettivo: **tutti verdi**, e ogni fallimento
   capito (meccanica cambiata apposta → si aggiorna il test; bug → si
   corregge nel gioco, in una PR a parte).
3. **CI.** Il sottoinsieme non di lotta in `build.yml` a ogni PR, se dura
   pochi minuti (da misurare). La suite di lotta solo a mano
   (`workflow_dispatch`), mai a ogni PR: dura più di 30 minuti.
4. **Lotta, se e quando servirà.** Raggruppare i fallimenti per causa (uno
   per gruppo analizzato a fondo: probabilmente poche cause comuni, non 1 500
   bug). Non prima che serva: per ora nemmeno upstream lo fa.

Regola che vale per tutto il piano: **nessun test va disattivato o saltato
per far tornare il verde.** Un test che non ha più senso (come quello su R)
si toglie con il commit che spiega perché.
