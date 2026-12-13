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
| [`reds-path.md`](reds-path.md) | sessione C: taratura delle otto lotte, **la gioca l'utente** quando ci arriva (non da `/next-phase`) | 25/10 |
| [`test-suite.md`](test-suite.md) | tutto: far girare i test che servono a Hasep (`make check` oggi fallisce) | 23/11 |
| [`elite-four-quests.md`](elite-four-quests.md) | **prossimo**: quattro missioni dei vecchi Superquattro (2-3 NPC e strumenti ciascuna, lotta con la squadra di Rosso/Blu, uovo shiny dell'ace); in fase 1 si inventano l'assenza di Lorelei e Agatha e le spiegazioni delle uova | 12/12 |
| [`ui-theme.md`](ui-theme.md) | fasi 1-8 fatte (opzione COLOR; dialoghi, targhetta, cornice TYPE 1, Sì/No e menu; FRAME TYPE 21; lotta; menu a striscia, borsa, libro delle missioni; squadra e summary; Pokédex, opzioni, ricorda mosse, DexNav; dialoghi del PC, senza Pokégear e Volo); da fare: documenti (9), chiusura (10). Piano: opzione COLOR (Oro/Argento/Cristallo, chiaro e scuro) su tutta l'interfaccia, FRAME TYPE 21 (GBC), shiny rubino con Oro; 10 fasi, la 8 opzionale | 13/12 (fase 8) |
| [`speaker-names.md`](speaker-names.md) | tutto: targhette del nome ovunque (aggancio automatico per i passanti, nomi degli allenatori, `setspeaker` sui personaggi); dopo la fase 2 di `ui-theme` | 13/12 |

La sessione C di `reds-path` (taratura) la fa l'utente quando ci arriva in
gioco: `/next-phase` non la propone da sola.

## Backlog (idee, non piani)

| File | Cosa |
| --- | --- |
| [`new_quests.md`](new_quests.md) | §1 **Il giardino segreto di Bill** (mappa nuova); §2 e §3 sono diventate D e C di `side-quests.md` |
| [`overworld-auto-battle.md`](overworld-auto-battle.md) | lotta automatica nel campo col Pokémon lanciato (idea dell'utente da #170, ispirata alla modalità Vai di Scarlatto e Violetto) |
| [`quest-log.md`](quest-log.md) §7 | contenuto del quest book ancora da valutare con l'utente |

## Chiusi (archivio)

| Piano | Chiuso | Regola dell'area |
| --- | --- | --- |
| [`side-quests.md`](side-quests.md) | 12/12, 11 fasi (missioni secondarie A-M e punti esclamativi); ultime prove di K (borsa piena, Cara, Cody senza Pokégear) in emulatore il 12/12, §5.11 | `quest_book.md` |
| [`open-issues-1.md`](open-issues-1.md) | 12/12, 11 fasi (#150, #159, #149, #170, #169, #146, #165, #177; #175 lasciata com'è); **#163 sospesa** e ancora aperta (§5.5); unito in `master` con #185, review in #186 | `overworld_catch.md`, `alpha.md`, `trainer_catch.md` |
| [`story-quests.md`](story-quests.md) | 11/12, 4 fasi (ordine di storia del quest book; "The Journey" da Elm a Red con le 16 palestre come sottomissioni, Johto/Kanto Badges nascoste; centrale di Kanto obbligatoria); fasi in #167, #168, #171, unito in `master` con #172 | `quest_book.md` |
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
