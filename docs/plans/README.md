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
| [`what-red-left-behind.md`](what-red-left-behind.md) | tutto: ritagli a Johto, Green, la madre, vetta ed epilogo, Red's Path come ricordo, ritocchi ad altre missioni, la lotta con Petrel, README. Fase 0 in corso: skill `story-check` fatta, pagina dei dialoghi rifatta, **la compila l'utente** | 02/01 |
| [`reds-path.md`](reds-path.md) | sessione C: taratura delle otto lotte, **la gioca l'utente** quando ci arriva (non da `/next-phase`) | 25/10 |

La sessione C di `reds-path` (taratura) la fa l'utente quando ci arriva in
gioco: `/next-phase` non la propone da sola.

## Backlog (idee, non piani)

| File | Cosa |
| --- | --- |
| [`new_quests.md`](new_quests.md) | §1 **Il giardino segreto di Bill** è scartata (31/12, `what-red-left-behind.md` §6); §2 e §3 sono diventate D e C di `side-quests.md`; §4 **Snowveil** (al posto della 23 di `side-quests-2`); §5 **Lettere sul mare** (la 24, in standby) |

## Chiusi (archivio)

| Piano | Chiuso | Regola dell'area |
| --- | --- | --- |
| [`side-quests-3.md`](side-quests-3.md) (cinque missioni di Kanto) | 30/12 | `kanto_quests.md` |
| [`ui-restyle-2.md`](ui-restyle-2.md) | 26/12, 11 fasi: lotta, PC dei box, Pokégear e mappe, scheda allenatore, cartello della zona, Voltorb Flip e orologio nello stile nuovo; GEN 4 tolto; #316, #317, chiusura #319. La schermata per scrivere le lettere è venuta dopo (#323); restano i cartelli di Kanto (#318). Non provato: hardware vero, collegamento | `ui_kit.md`, `battle_ui.md`, `pc_box.md`, `pokegear.md` |
| [`ui-restyle.md`](ui-restyle.md) | 26/12, 12 fasi: un solo stile per tutti i menu (kit, opzioni, squadra, dialoghi con FRAME TYPE 22, libro, DexNav, borsa, negozio, ricorda mosse, editor, Pokédex, menu iniziale, tastiera) e summary Bianco/Nero (#302); #305-#310, #312, chiusura #314. Lotta, PC e Pokégear sono un secondo piano. Non provato: hardware vero, scambio in collegamento | `ui_kit.md`, `summary.md`, `bag.md`, `dark_ui.md` |
| [`item-wheel-weather.md`](item-wheel-weather.md) | 24/12, 5 fasi: quattro strumenti su SELECT e la ruota, DYNAMIC WEATHER con 11 climi in 73 zone di Johto e Kanto; fase 5 #294, test e unione di `master` #296, chiusura #295; uscito in 2.0.6.PLUS.20. Non provato: hardware vero | `item_wheel.md`, `dynamic_weather.md` |
| [`test-suite.md`](test-suite.md) | 24/12, 3 fasi: suite intera verde, test per le funzioni di Plus (ora obbligatori), test di lotta in CI; #284, #287, #290, chiusura #292 (#7) | `tests.md` |
| [`side-quests-2.md`](side-quests-2.md) | 24/12: 21 missioni nuove (consegne, "mostra un Pokémon", lotte, scene, Dragonite nella nebbia), 72 id nel libro, ordine di storia rifatto; #258, #271, #276, #280, #281, chiusura #282. 23 eliminata, 24 in standby (`new_quests.md`) | `side_deliveries.md`, `quest_book.md`, `quest_stories.md` |
| [`overworld-auto-battle.md`](overworld-auto-battle.md) | 23/12, 5 fasi: chi ti segue lotta sulla mappa (L poi R), un terzo dell'Esp., lotta in doppio se un altro selvatico si intromette; #269, #270, #272, #275, #277, chiusura #278. Frazione di Esp. da confermare con l'utente | `overworld_auto_battle.md`, `overworld_catch.md` |
| [`elite-four-quests.md`](elite-four-quests.md) | 23/12: quattro missioni dopo la 16ª medaglia (ricordo da riportare, lotta con la squadra di Rosso/Blu, uovo shiny); #259, chiusura #261. Difficoltà delle lotte non ancora giocata | `elite_four_quests.md`, `quest_book.md` |
| [`polish-1.md`](polish-1.md) | 23/12: testi tagliati, 35 reazioni, missione *Dojo Leaders*, FAST TRANSITION (#230), test non di lotta e smoke test in CI (#7, passi 1-3); #259, chiusura #261 | `quest_book.md`, `docs/claude/emulator.md` |
| [`dexnav-census.md`](dexnav-census.md) | 22/12, 3 fasi: censimento DexNav esteso a tutto Johto e, dal Campione, a Kanto (*Catch'em all*), un premio per area (#223); in `master` con #255 | `quest_book.md` |
| [`ev-editor.md`](ev-editor.md) | 21/12, 2 fasi più D10: editor di IV ed EV (Team Aqua's Hideout + Legacy) dal Tizio di Zafferanopoli, missione J a due rami (PLAYER IVs), 100.000 ₽, rispetta PLAYER EVs = NO; #244, #245, #247, #249, #250, chiusura #248 | `ev_editor.md`, `quest_book.md` |
| [`gen8-ui.md`](gen8-ui.md) | 21/12, 2 fasi: icone dei tipi Gen 8 di missiri (#214), negozio di Mudskip scuro (tutto, D4) e chiaro pesca; PR di chiusura in `master` | `battle_ui.md`, `field.md`, `dark_ui.md` |
| [`open-issues-2.md`](open-issues-2.md) | 20/12, 14 fasi (#198, #191, #215, #226, #212, #222, #219, #197, #216, #225, #192, #224, #220, #221, #213, #218; crash dello stagno di Violapoli, title screen PLUS); revisione finale in fase 14, unito in `master` con la PR di chiusura | `overworld_encounters.md`, `speaker_names.md`, `battle_backgrounds.md`, `trainer_catch.md` |
| [`speaker-names.md`](speaker-names.md) | 18/12, 6 fasi (targhetta del nome su passanti, allenatori e personaggi di Johto, Kanto e post-game; righe di sistema senza nome; residui nel §5.6) | `speaker_names.md` |
| [`ui-theme.md`](ui-theme.md) | 14/12, 10 fasi (opzione COLOR Oro/Argento/Cristallo, chiaro e scuro, su tutta l'interfaccia; FRAME TYPE 21 GBC; shiny rubino con Oro); fase 10 e correzioni dalle prove dell'utente in #201, unito in `master` con #202 | `ui_theme.md`, `dark_ui.md`, `battle_ui.md` |
| [`side-quests.md`](side-quests.md) | 12/12, 11 fasi (missioni secondarie A-M e punti esclamativi); ultime prove di K (borsa piena, Cara, Cody senza Pokégear) in emulatore il 12/12, §5.11 | `quest_book.md` |
| [`open-issues-1.md`](open-issues-1.md) | 12/12, 11 fasi (#150, #159, #149, #170, #169, #146, #165, #177; #175 lasciata com'è); **#163 sospesa** e ancora aperta (§5.5); unito in `master` con #185, review in #186 | `overworld_catch.md`, `alpha.md`, `trainer_catch.md` |
| [`story-quests.md`](story-quests.md) | 11/12, 4 fasi (ordine di storia del quest book; "The Journey" da Elm a Red con le 16 palestre come sottomissioni, Johto/Kanto Badges nascoste; centrale di Kanto obbligatoria); fasi in #167, #168, #171, unito in `master` con #172 | `quest_book.md` |
| [`rocket-infiltrators.md`](rocket-infiltrators.md) | 10/12, 8 fasi (15 reclute Rocket sotto copertura a Kanto, missione di Bellocchio da Lavandonia, premi a 5/10/15, dialoghi dei 50 agenti); review della chiusura e caselle di Bellocchio in #162, unito in `master` con #161 | `rocket_infiltrators.md`, `quest_book.md` |
| [`pokeride.md`](pokeride.md) | 10/12, 8 fasi (Ride Capsule, cavalcatura della squadra, sblocchi con le medaglie di Kanto, volo, sprite di Gold e Kris); correzioni della review e scena di Smeraldopoli rivista in #155, unito in `master` con #154 | `pokeride.md` (regola nuova) |
| [`party-menu-dedup.md`](party-menu-dedup.md) | 08/12, 4 fasi (301 funzioni dei due menu squadra in `src/party_menu_shared.inc.c`, censimento delle 92 divergenze piccole, 7 fix portati); fase 1 entrata in `master` con #128, fasi 2-4 dal branch `plan/party-menu-dedup` | `party_menu.md` |
| [`battle-messages.md`](battle-messages.md) | 07/12, 4 fasi (messaggio unico per più statistiche, FAST WEATHER), unito in `master` con #119; dopo, #123 e #124 (§5.5) | `battle_messages.md` |
| [`overworld-catch.md`](overworld-catch.md) | 07/12, 15 fasi (lancio della Ball, andature e percezione, ARCEUS FORMULAS, ricorda mosse a pagamento, alfa e missione N); fasi 12-15 dal branch `plan/overworld-catch` | `overworld_catch.md`, `alpha.md`, `arceus.md`, `relearner.md` |
| [`move-relearner-sg.md`](move-relearner-sg.md) | 04/12, 3 fasi (liste limitate e uova, categorie nella schermata, revisione con gare su SELECT) | `relearner.md` |
| [`quest-log.md`](quest-log.md) | 25/10, 8 fasi; contenuto del §7 chiuso il 23/12 (esito voce per voce lì); resta la **ricetta** di §6 usata da `/add-quest` | `quest_book.md`, `strip_menu.md` |
| [`small-features-1.md`](small-features-1.md) | 30/11, 4 fasi (descrizione oggetti, Frostbite, AI di Red's Path) | `field.md`, `reds_path.md` |
| [`level-scaling.md`](level-scaling.md) | 22/10 | `level_scaling.md` |
| [`tcloner.md`](tcloner.md) | 23/10, PR #22 | `trainer_catch.md` |
| [`sg-1.2-options.md`](sg-1.2-options.md) | uscito in 2.0.6.PLUS.2 (Fast HMs, tema musica di lotta, musica notturna nei Centri) | `music.md`, `field.md` |
| [`overworld-encounters.md`](overworld-encounters.md) | 21/10, 7 fasi; la cartella omonima tiene la pagina delle indoli e il JSON letto da `tools/owe_temperaments.py` | `overworld_encounters.md` |
