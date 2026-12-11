# Piani: indice e stato

Un piano è la memoria fra le sessioni (il codice di un piano passa dal suo
branch `plan/<nome>`, CLAUDE.md §10): decisioni dell'utente, fatti
verificati, fasi con modello e cancello (`/new-plan` per scriverne uno,
`/next-phase` per eseguirlo). Questo indice dice **quali sono ancora aperti**:
`/next-phase` parte da qui, `/doc-sync` e `/new-plan` lo tengono in pari.

I piani chiusi restano dove sono: codice e strumenti ne citano il percorso
(`src/tcloner.c`, `include/config/level_scaling.h`,
`tools/owe_temperaments.py` legge `overworld-encounters/temperaments.json`).
Valgono come archivio delle decisioni: le trappole vive stanno nelle regole
di `.claude/rules/`, i diari lunghi in `docs/claude/*-history.md`.

## Aperti

| Piano | Cosa resta | Fermo dal |
| --- | --- | --- |
| [`side-quests.md`](side-quests.md) | punti aperti di §5.11 (prove di K: borsa piena, Cara, Cody senza Pokégear) | 30/11 |
| [`reds-path.md`](reds-path.md) | sessione C: taratura delle otto lotte, **la gioca l'utente** quando ci arriva (non da `/next-phase`) | 25/10 |
| [`test-suite.md`](test-suite.md) | tutto: far girare i test che servono a Hasep (`make check` oggi fallisce) | 23/11 |
| [`story-quests.md`](story-quests.md) | **primo in coda** (utente 11/12): ordine di storia del quest book (ordine dell'utente arrivato) e missione principale "The Journey" (fino a Red, con le 16 palestre: Johto/Kanto Badges spariscono); **fasi 1-3 fatte** (The Journey da Johto a Red), resta la 4 (documenti e revisione) | 11/12 |
| [`open-issues-1.md`](open-issues-1.md) | **secondo**: issue #150, #159, #149, #163, #146 (escluse #160 e #7) | 11/12 |
| [`elite-four-quests.md`](elite-four-quests.md) | **terzo**: quattro missioni dei vecchi Superquattro (Lorelei, Bruno, Agatha, Lance) | 11/12 |

La sessione C di `reds-path` (taratura) la fa l'utente quando ci arriva in
gioco: `/next-phase` non la propone da sola.

## Backlog (idee, non piani)

| File | Cosa |
| --- | --- |
| [`new_quests.md`](new_quests.md) | §1 **Il giardino segreto di Bill** (mappa nuova); §2 e §3 sono diventate D e C di `side-quests.md` |
| [`quest-log.md`](quest-log.md) §7 | contenuto del quest book ancora da valutare con l'utente |

## Chiusi (archivio)

| Piano | Chiuso | Regola dell'area |
| --- | --- | --- |
| [`rocket-infiltrators.md`](rocket-infiltrators.md) | 10/12, 8 fasi (15 reclute Rocket sotto copertura a Kanto, missione di Bellocchio da Lavandonia, premi a 5/10/15, dialoghi dei 50 agenti); review della chiusura e caselle di Bellocchio in #162, unito in `master` con #161 | `rocket_infiltrators.md`, `quest_book.md` |
| [`pokeride.md`](pokeride.md) | 10/12, 8 fasi (Ride Capsule, cavalcatura della squadra, sblocchi con le medaglie di Kanto, volo, sprite di Gold e Kris); correzioni della review e scena di Smeraldopoli rivista in #155, unito in `master` con #154 | `pokeride.md` (regola nuova) |
| [`party-menu-dedup.md`](party-menu-dedup.md) | 08/12, 4 fasi (301 funzioni dei due menu squadra in `src/party_menu_shared.inc.c`, censimento delle 92 divergenze piccole, 7 fix portati); fase 1 entrata in `master` con #128, fasi 2-4 dal branch `plan/party-menu-dedup` | `party_menu.md` |
| [`battle-messages.md`](battle-messages.md) | 07/12, 4 fasi (messaggio unico per più statistiche, FAST WEATHER), unito in `master` con #119; dopo, #123 e #124 (§5.5) | `battle_messages.md` |
| [`overworld-catch.md`](overworld-catch.md) | 07/12, 15 fasi (lancio della Ball, andature e percezione, ARCEUS FORMULAS, ricorda mosse a pagamento, alfa e missione N); fasi 12-15 dal branch `plan/overworld-catch` | `overworld_catch.md`, `alpha.md`, `arceus.md`, `relearner.md` |
| [`move-relearner-sg.md`](move-relearner-sg.md) | 04/12, 3 fasi (liste limitate e uova, categorie nella schermata, revisione con gare su SELECT) | `relearner.md` |
| [`quest-log.md`](quest-log.md) | 25/10, 8 fasi; resta la **ricetta** di §6 usata da `/add-quest` | `quest_book.md`, `strip_menu.md` |
| [`small-features-1.md`](small-features-1.md) | 30/11, 4 fasi (descrizione oggetti, Frostbite, AI di Red's Path) | `field.md`, `reds_path.md` |
| [`level-scaling.md`](level-scaling.md) | 22/10 | `level_scaling.md` |
| [`tcloner.md`](tcloner.md) | 23/10, PR #22 | `trainer_catch.md` |
| [`sg-1.2-options.md`](sg-1.2-options.md) | uscito in 2.0.6.PLUS.2 (Fast HMs, tema musica di lotta, musica notturna nei Centri) | `music.md`, `field.md` |
| [`overworld-encounters.md`](overworld-encounters.md) | 21/10, 7 fasi; la cartella omonima tiene la pagina delle indoli e il JSON letto da `tools/owe_temperaments.py` | `overworld_encounters.md` |
