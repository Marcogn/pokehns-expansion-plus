# Cosa è coperto dai test, funzione per funzione

Stato al 24/12. **Chi aggiunge o cambia una funzione di Plus aggiorna la sua riga nello stesso commit** (CLAUDE.md §9; come si scrive un test: `.claude/rules/tests.md`).

Tre livelli:
- **Test**: si prova da solo a ogni PR (`test/*.c`) o nella suite intera (`test/battle/**`).
- **Smoke**: `tools/smoke/smoke.py --maps`, in CI: partita nuova, menu, lotte, una cattura, salva e ricarica, tutte le mappe. Dice che la schermata si apre e non si blocca, **non** che i valori sono giusti.
- **A mano**: solo in emulatore (`docs/claude/emulator.md`). Una regressione qui non la vede nessuno finché non si guarda.

## 1. Con test

| Funzione | File | Resta fuori |
| --- | --- | --- |
| ARCEUS FORMULAS: statistiche, danno, cure | `arceus_formulas.c`, `battle/arceus_formulas.c` | stime dell'IA (`battle_ai_items.c`, `battle_ai_switch.c`) |
| Cattura Arceus, EASY CATCH, Quick Ball, altezze del lancio | `overworld_catch.c`, `battle/plus_features.c` | volo della Ball, mira, palla a terra (§3) |
| Domande dopo una cattura: soprannome mai scritto con NICKNAMES spento, riquadro Sì/No tolto a ogni risposta, soprannome obbligatorio della Nuzlocke che nessun tasto salta, box di chi lascia il posto | `caught_mon_questions.c` | giro completo fino al PC o alla squadra (a mano in mGBA) |
| Cattura critica e Catching Charm | `battle/plus_features.c` | |
| Lotta automatica nel campo | `overworld_auto_battle.c` | movimento dei due (§3) |
| LEVEL SCALING, LEVEL CAP, EXP MULTIPLIER | `level_scaling.c`, `challenges.c`, `battle/plus_features.c` | |
| NUZLOCKE, ONE TYPE CHALLENGE | `nuzlocke.c` | schermate e messaggi |
| PARTY LIMIT, BASE STAT EQUALIZER, IV/EV degli allenatori e del giocatore | `challenges.c`, `plus_features.c` | |
| Modalità spente (Folletto, Vigore, Sincronismo, mosse moderne, abilità leggendarie, Baccacedro) | `game_modes.c`, `battle/game_modes.c` | |
| Randomizer: voci, seme, Gen 1-3, tipi, strumenti, mosse | `challenges.c`, `plus_features.c` | evoluzioni, starter e uova scelti |
| POISON SURVIVE, FAST WEATHER | `plus_features.c`, `battle/plus_features.c` | |
| TcloneR | `tcloner.c`, `quest_log.c` (tappa della Silph Co.) | dialoghi e comparsa dello scienziato nelle mappe (a mano) |
| Missioni secondarie: conteggi, stati, quando si aprono, migrazione | `side_quests.c`, `side_deliveries.c` | script delle mappe, scene, lotte da script; Deadly Buzz, Raging Bull, Tower Shadow e Fog Shadow oltre l'apertura (il resto è nello script) |
| Percorso di Rosso, Superquattro, Rocket infiltrati | `story_quests.c` | scene, posizione degli NPC |
| Libro delle missioni: stati, NEW, preferiti, testi presenti; nomi e luoghi rivelati per regione; Forest Creatures con la Pensione e senza GS Ball; Dojo Leaders un indizio alla volta | `quest_log.c` | schermata; condizioni di The Journey passo per passo |
| Premi di Al, Cody e Cara consegnati insieme: totali, borsa piena, randomizer, testo in riga | `side_quests.c` | script che li racconta (a mano) |
| GS Ball strumento base: tasca, prezzo, non lanciabile, spostata dai salvataggi vecchi (anche dalla Piramide) | `bag.c`, `save.c` | scorrimento con R in lotta, script di Kurt e della Sala d'Onore |
| Nebbia: Pokémon in acqua non schiariti, meno di notte | `fog_palettes.c` | riflessi (a mano) |
| Pokémon alfa: segno, abilità, mossa, livello, stadi in lotta | `plus_features.c`, `battle/plus_features.c` | comparsa e dimensione dello sprite |
| DexNav: catena, livello di ricerca, tiri shiny | `dexnav.c` | schermata e ricerca nel campo |
| Ruota di SELECT: quattro posti, ultimo usato, tocco o tenuto, bici | `item_wheel.c`, `save.c` (dai salvataggi vecchi) | disegno della ruota, icone fuse, uso dello strumento, REGISTER dalla borsa |
| DYNAMIC WEATHER: climi, fasce, quando entra, spegnerla, sprite che non ci stanno | `dynamic_weather.c` | aspetto dei meteo, script delle mappe, lotta sotto il meteo (provata a mano, piano §7.5) |
| Ordinamento delle scatole del PC | `box_sort.c` | menu, SEARCH |
| Mappe collegate con un altro tileset primario: tile e palette caricate, il primario non ricaricato se è lo stesso | `map_connections.c` | vista ridisegnata, animazioni, i 29 confini di HnS (confronto con un warp in mGBA, volo di PokeDaisy) |
| Cartello del luogo: regione dal luogo, nomi sulla linguetta, colori del disegno nella palette, posizioni, un disegno diverso per ogni luogo di Kanto, contrasto negli 8 temi | `map_name_popup.c` | disegno, scorrimento, pannello della cattura (a mano in mGBA) |
| Trainer Card: soldi e risparmi al massimo, tempo di gioco (tetto e due punti che lampeggiano) e nome più largo nella colonna dei valori; in collegamento il retro non propone il fronte; niente mappa del campo sopra la scheda (`tools/smoke/smoke.py`, menus) | `trainer_card.c` | disegno, giro della carta, carta del link (a mano in mGBA; il link no) |
| Pokégear: voci e descrizioni del menu, classi e contatti della rubrica, luoghi, testi delle chiamate, stazioni radio, nomi delle specie nelle liste e testi dei fiocchi nel loro spazio, nomi dei luoghi nell'intestazione delle mappe; uscendo da una mappa restano tile e palette del Pokégear; Ball della squadra fra le due barre; icona delle liste con la palette del suo sesso, spenta finché la pagina è nera; CHECK solo a chi ce l'ha; un ritratto diverso per ogni contatto che non combatte; strutture delle schermate azzerate | `pokenav.c`, `ui_kit.c` | nomi degli allenatori (il runner ha un'altra tabella), disegno, lista riga per riga, chiamata sul campo (a mano in mGBA) |
| Corridore del Parco e Tauros: chi li ferma | `run_loop.c` | percorso, avanzamento fuori schermo (a mano) |
| Box del PC: messaggio "box pieno" detto una volta e mai con lo stesso box, modi nell'intestazione, nomi di ogni strumento e specie e soprannome più largo nel pannello, contrasto nelle otto combinazioni, scelte a strisce | `pokemon_storage.c`, `text_window.c` | disegno di pannello, squadra, segni, conteggio dell'intestazione dopo ogni spostamento (a mano in mGBA) |
| Ricorda mosse, Barattolo di caramelle | `plus_features.c` | schermate |
| Pokémon da cavalcare: chi porta, nuota, vola | `plus_features.c` | movimento, collisioni, medaglie per nuotare e volare |
| Opzioni di Plus: lo zero è il comportamento di prima | `plus_features.c` | |
| Opzione COLOR: tema scelto, mescolanza, voci cambiate | `ui_theme.c` | aspetto delle schermate |
| Kit dei menu: contrasto dei colori nelle otto combinazioni, cursore delle liste, bande oblique, palla, pagina liscia e righe senza fondo in opzioni, libro missioni (schermate vere, anche dopo lo scorrimento) e borsa, zaino dentro il riquadro scuro in ogni tasca, etichette del DexNav sul pannello (schermata vera) | `ui_kit.c` | aspetto delle schermate |
| Pannello di lotta: nomi delle mosse (anche Z e Max), descrizioni, comandi e soprannome più largo nel loro spazio, contrasto nelle otto combinazioni, strisce che si accendono, segno dell'efficacia che non cancella PP e tipo, buffer condiviso liberato una volta, arbitro dell'Arena nella box, cartoncini del VS | `battle_panel.c` | aspetto; box in evoluzione, scambio e schiusa (guardate) |
| Barre della vita: tile di partenza vuote, soprannome più largo e Lv100 che non si toccano, nomi di tutte le specie, riquadri dentro gli sprite e fuori l'uno dall'altro, non più lunghi dei vecchi, contrasto nelle otto combinazioni (anche shiny), shiny di un altro colore, pixel della barra, stati, segni (catturato, shiny, TcloneR), bit di BATTLE UI fermo, abilità e nomi nel popup, popup che si riscrive senza resti, frecce del tab R, ogni Ball al centro del tab, targhette dei tipi contro il bordo, palette viva dopo la fila delle Ball | `battle_healthbox.c`, `battle/healthbox_palette.c` | aspetto, lampo del livello, indicatore e pulsante delle gimmick, popup in lotta (guardati) |
| Squadra SwSh: contrasto e stato di ogni riga nelle otto combinazioni, suggerimenti dei tasti, giro delle liste, undici azioni in uno schermo, PS ridisegnati uguali alla riga intera, ritratto con la Cenere Magica (schermata vera, aperta e chiusa dal test) | `swsh_party_menu.c` | aspetto; tasti (72 sequenze casuali sulla ROM di prima e su quella nuova, piano `ui-restyle` §7.2) |
| Cornici: numero di quelle nei salvataggi, TYPE 22 nelle partite nuove, contrasto e colori nelle otto combinazioni, strisce delle scelte solo sul campo e con la 22, lettere intatte dopo il cursore | `text_window.c` | aspetto, targhetta; tasti delle 170 scelte (confronto con la ROM di prima, piano `ui-restyle` §7.3) |
| Opzioni e sfide: descrizioni in due righe, scelte che non toccano il nome, spazio per la cornice e per Sì/No | `ui_kit.c` | tasti (confronto con la ROM di prima, piano `ui-restyle` §7.1), aspetto |
| Borsa e negozio: cornice, box dei messaggi e menu a strisce obliqui con ogni FRAME TYPE, colonne attaccate, celle vuote senza striscia | `text_window.c` | aspetto delle strisce e dei riquadri (a mano in mGBA) |
| Borsa e negozio: descrizioni di oggetti e decorazioni nelle due righe della barra, parole spezzate riunite, tasti nello schermo, font delle righe ridipinte, numeri delle MT leggibili, segno sullo Strumento Base che si sposta anche dopo lo scorrimento (schermata vera) | `bag.c` | aspetto, icona nella palla, menu; borsa in lotta (heap) e acquisti (a mano in mGBA) |
| Summary: contrasto nelle otto combinazioni, descrizioni di mosse, gare, abilità e uova nel loro spazio, IV con l'Allenamento Speciale, EV e statistiche con R, L e START, barra PS, cambio Pokémon, segni mai fuori da INFO, cursore della mossa da dimenticare fra le due pagine, ANNULLA del cancellamosse senza dati di mosse, memoria liberata e puntatore azzerato alla chiusura (schermata vera, aperta e chiusa dal test) | `summary_screen.c` | aspetto, animazioni; tasti (112 sequenze casuali sulla ROM di prima e su quella nuova, piano `ui-restyle` §7.8) |
| Ricorda mosse: ANNULLA in fondo, SELECT mostra le gare, i messaggi tengono il soprannome, pallini delle categorie (nessuno per un NPC), memoria liberata (schermata vera) | `move_relearner.c` | aspetto, imparare una mossa passando dal summary (a mano in mGBA) |
| Editor IV/EV: colori del kit in DEFAULT e Oro scuro, i tasti modificano ancora gli EV (schermata vera) | `ui_stat_editor.c` | aspetto, colonne bloccate (a mano in mGBA) |
| Menu iniziale: COLOR e DARK UI del salvataggio caricato, B torna al titolo (schermata vera) | `main_menu.c` | aspetto, voci, errori di salvataggio (a mano in mGBA) |
| Scelta delle parole: ogni parola, titolo, messaggio e nome di gruppo entra, colori del kit, lettera al centro del cursore, quinta riga in vista con l'elenco aperto, frase salvata (schermata vera) | `easy_chat.c` | aspetto, scorrimento, Sì/No, giro da squadra, Torre Lotta e Pensione (a mano in mGBA) |
| Tastiera dei nomi: colori del kit, si scrive e si conferma un nome con gli stessi tasti (schermata vera) | `naming_screen.c` | aspetto, cambio pagina, icone (a mano in mGBA) |
| Ricorda mosse: all'apertura niente sullo schermo prima della dissolvenza (palette hardware e sfumata) | `move_relearner.c` | ritorno da "quale mossa dimenticare" (stessa funzione, a mano in mGBA) |
| Descrizioni: una parola spezzata dal trattino a capo si ricongiunge | `summary_screen.c` | |
| Tastiera: la freccina non tocca il cerchio | `STATIC_ASSERT` in `naming_screen.c` | bordo del pannello (a mano) |
| Pokédex: pal 0 e palette della ricerca sono quelle del kit, la entry 0 non si tocca, Ball dei catturati rossa, impronta col colore del testo (schermata vera) | `pokedex.c` | disegni, etichette, verso, area, pagina di cattura (a mano in mGBA) |
| Libro missioni: testi nel loro spazio, contrasto di preferite e completate | `quest_book.c` | schermata |
| Copia per l'app companion: uguale al libro, segreti tenuti, contatori, spazio, cicli per frame (anche con Pokédex, box e borsa pieni), Pichu cercato a pezzi; oggetti con le regole delle sfide; statistiche uguali | `hasep_app.c` | lettura dall'app (nel suo repo, `HasepTest` / `QuestBookTest`) |
| DexNav: nomi stretti, riga dei tasti | `dexnav.c` | schermata, riquadro di ricerca |
| Missioni di Kanto: aperture (medaglie di Kanto, non di Johto), scena armata per una visita, quando è notte, tappe dei ladri, di Marowak e della salita al vulcano negli script e nel libro, testimoni; slot propri nella var, salvati | `kanto_quests.c`, `side_deliveries.c`, `tcloner.c` | scene, lanci, sacco e Meowth, notte che finisce uscendo a piedi, uovo di Slugma, Blu e Daisy (a mano in mGBA) |
| Salvataggi e migrazioni, velocità nel campo | `save.c`, `overworld_speedup.c` | |

## 2. Controllato da un altro strumento

- Percorsi degli Ace Trainer, aree del Census, tabelle dei premi, testi, parlanti, `OPTIONS.md`, simboli `HASEPSYM`: script Python in CI (`tools/check_*.py`).
- Quali modifiche saltano build e test (`ci_needs_build.sh`): `tools/test_ci_needs_build.sh`, in CI.
- Menu principali, lotta, cattura nel campo, salvataggio, caricamento di ogni mappa: smoke.

## 3. Senza test, e perché

| Funzione | Perché | Come si controlla |
| --- | --- | --- |
| Schermate (borsa, squadra, Pokédex, menu a striscia, libro, editor delle statistiche, targhette) e tema scuro | disegnano pixel: il runner non ha un occhio | smoke per l'apertura, screenshot a mano |
| Sfondi di lotta, pannello della palla, titolo, musiche | come sopra | a mano |
| Pokémon visibili nel campo: andature, percezione, comparsa; lancio della Ball; lotta nel campo mentre si gioca | servono mappa, sprite e tempo che scorre: nel runner non c'è una mappa caricata | smoke per una cattura; il resto a mano |
| Script delle mappe (dialoghi, cutscene, lotte da script) | servono mappa e tasti | smoke per il caricamento; il resto a mano |
