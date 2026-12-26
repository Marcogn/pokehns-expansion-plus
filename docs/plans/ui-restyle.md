# Piano: un solo stile per tutti i menu

**Stato (26/12): fasi 1-12 fatte (§7.1-§7.12); stile approvato dall'utente (25/12). Resta la PR di chiusura `plan/ui-restyle` → `master`, che si apre quando la fase 12 è unita. Decisioni complete (issue #302). Branch: `plan/ui-restyle`.**

## 1. Cosa si fa

Il menu Start, la ruota di SELECT e la palla della cattura diventano il
linguaggio di tutta l'interfaccia: squadra, libro delle missioni, DexNav,
opzioni, borsa, Pokédex e le schermate minori. Il summary diventa quello di
**Bianco e Nero**, port di RavePossum, che ha già diagonali e linguette
oblique. Tutto in chiaro e scuro, con DEFAULT e i tre colori di COLOR.
Cambia l'aspetto, non cosa fanno le schermate.

Mockup, con confronto oggi/proposta nelle otto combinazioni:
<https://claude.ai/artifact/CmyfiyTiSBTAo7PjRYjmkt>. Fogli del DEFAULT:
[`chiaro`](ui-restyle/mockup-default-light.png),
[`scuro`](ui-restyle/mockup-default-dark.png). Si rifanno con
[`ui-restyle/mockup.py`](ui-restyle/mockup.py), che disegna con font, icone,
sprite e palette del gioco: una variante si prova lì, prima del codice.
L'artifact mostra le 18 schermate fatte prese dalla ROM (aggiornato alla fase 12) e i mockup della lotta.

## 2. Decisioni

### 2.1 Prese dall'utente

| # | Decisione |
| --- | --- |
| D1 | Lo stile nuovo vale **anche con COLOR = DEFAULT** (issue #302, scritta per missioni, squadra e DexNav; estesa a tutti i menu il 25/12). |
| D2 | Riferimento: menu Start, ruota di SELECT, cattura e lotta nell'overworld (25/12). |
| D3 | Nell'ambito: ogni menu, DexNav, libro missioni, opzioni (25/12). |
| D4 | Summary nello stile di Bianco e Nero (25/12), layout approvato sui mockup. |
| D5 | **Mockup approvati** (25/12) con due correzioni: niente cerchio attorno allo zaino della borsa; nel DexNav le icone stanno libere, senza cerchio, e solo la scelta poggia su una linguetta. |
| D6 | Il summary BW **sostituisce** quello di oggi, niente opzione (25/12): due summary sono due copie di ogni fix. |
| D7 | Squadra: **solo SwSh**; la classica resta com'è (25/12). |
| D8 | **Pokégear con tutte le schermate collegate**, scheda allenatore, PC e mappa del Volo: fuori da qui, da valutare insieme in un secondo piano, dopo aver provato lo stile in gioco (25/12). |
| D9 | **Sì/No senza riquadro**, in ogni modo e colore (25/12): solo le strisce sulla mappa, del colore del tema quella scelta, chiara o scura secondo il modo l'altra. |
| D10 | **FRAME TYPE 22** (25/12), come il 21 di `ui-theme`: cornice, box, targhetta e cartello nello stile nuovo. **Predefinita nelle partite nuove**; i salvataggi esistenti tengono la loro cornice, le altre 21 restano. |
| D11 | **Entrano** anche menu iniziale, tastiera dei nomi e riquadro di ricerca del DexNav; **la lotta va nel secondo piano** di D8 (25/12). I mockup della lotta sono la base di quel piano, non lavoro di questo. |
| D12 | **Elenco del Pokédex**: colori nuovi, disposizione di prima, non quella del mockup (26/12). |

## 3. Fatti verificati (25/12, `master` acb7f4e4)

### 3.1 Il summary Bianco/Nero

- Fonte: `ravepossum/pokeemerald-expansion`, branch
  `bw_summary_screen_expansion`, commit `83ab2da0` (31/01/2026), su expansion
  **1.14.0**; qui la base è 1.15.2. `src/bw_summary_screen.c`, 5538 righe,
  `graphics/summary_screen/bw/`, `graphics/types_bw/`, un font nuovo
  (`FONT_BW_SUMMARY_SCREEN`) e un ritocco a `pokemon.c` per l'ombra.
- **Condizione d'uso** ([wiki](https://github.com/ravepossum/pokeemerald-expansion/wiki)):
  citare lui e gli autori elencati: Againsts (tile), Sphericalice (voti),
  Vexx (descrizioni), Buffelsaft (IV/EV), DizzyEgg (nature), Zeturic (testo),
  Greenphx9, Skeli (cuore), Zatsu (tipi Teracristal), Lhea (stati). Vanno in
  `CREDITS.md` e nei crediti di gioco (RavePossum c'è già, `credits_hns.h:125`).
- Scartato: `Shiny-Miner/New-BW-summary-screen`, è per la ROM binaria di Rosso Fuoco.
- Il port usa **una palette sola**, 14 colori, per pagine e sfondo: si tematizza
  con una tabella di ruoli (in `mockup.py`, `bw_layer`).
- **Trappola già vista nei mockup**: la entry 1 è la carta **e** il testo delle
  etichette e i pallini delle pagine. Col tema scuro le etichette spariscono.
  Le celle delle etichette vanno su un'altra palette BG; quelle a y 104 (EXP.)
  hanno etichetta e carta **nella stessa tile** e vogliono un indice nuovo.
- **A sulla pagina mosse** (`SwitchToMoveSelection`, `Task_ShowEffectTilemap`):
  si apre un riquadro in basso a destra (BG1, da x 120 e y 84) con potenza,
  precisione, categoria e descrizione, e copre i piedi del Pokémon. Su/giù
  cambiano mossa, A la scambia, B chiude: come oggi. Descrizioni in 119 px per 4
  righe: con `FONT_SMALL`, su 886 lette da `moves_info.h`, solo Disable ne
  vuole 5 e 4 non sono misurate (caratteri speciali). Il testo da misurare
  davvero è col font del port.
- **Funzioni nostre che il port non ha**: icona alfa, `GetAdjustedIvData`
  (modalità IV), ricorda mosse a più liste (START, `TryUpdateRelearnType`),
  apertura del Pokédex da A, DARK UI e COLOR. IV/EV li ha (`BW_IV_EV_PRECISE`)
  ma spenti. È il motivo per cui il lavoro vero è **riportare le nostre
  funzioni**, non copiare il file.
- **Firme diverse**: `ShowSelectMovePokemonSummaryScreen` là ha `maxMonIndex`,
  qui no; `ShowPokemonSummaryScreenHandleDeoxys` qui non c'è (CLAUDE.md §6,
  prima lezione). Chi apre il summary sta in 12 file: squadra (tre), PC,
  scambio, evoluzione, ricorda mosse, lotta, Fabbrica, `chooseboxmon`,
  `field_specials`, `pokemon`.

### 3.2 Le schermate di oggi

- Colori di riferimento: `graphics/strip_start_menu/bg.pal` e `bg_dark.pal`,
  `sStripThemeEntries` (`strip_start_menu.c:342`), `sPanelPal`
  (`catch_panel.c`). La ruota usa già la palette del pannello.
- `GetUiThemeColors()` è **`NULL` con DEFAULT**: lo stile nuovo vuole una sua
  tabella con due colonne DEFAULT (chiaro/scuro), non un tema in più.
- Opzioni e sfide (`option_menu.c`, `challenge_menu.c`), Pokégear, scheda e PC
  oggi **non seguono DARK UI** con DEFAULT: col kit le opzioni lo seguono.
- DexNav: 12 specie a terra, 5 in acqua, 3 nascoste, al massimo: entrano tutte
  nella disposizione del mockup (6 per riga, passo 25 px).
- Righe di testo più strette: la descrizione della missione passa da 200 px
  (`FONT_NARROW`, da x 40) a circa 176. **Ogni testo va misurato** prima di
  fissare la disposizione, non solo quello del mockup.

### 3.3 Dialoghi, cartelli, Sì/No

- **Seguono già DARK UI e COLOR**, nelle otto combinazioni (visti in emulatore
  il 25/12: dialogo, salvataggio, Sì/No): `ApplyUiTheme*Palette` in
  `text_window.c`, che copre anche targhetta e cartello. Cambiano i colori,
  non la forma; con DEFAULT chiaro sono quelli di sempre.
- Precedente per la forma: **FRAME TYPE 21** (`WINDOW_FRAME_GBC`) cambia
  cornice **e** box (`LoadMessageBoxGfx`, per ogni chiamante, lotta compresa).
  Il 22 è lo stesso schema: `WINDOW_FRAMES_COUNT` a 22, `optionsWindowFrameType`
  ha 5 bit, **nessuna migrazione**. `WINDOW_FRAME_GBC` è definito come
  `WINDOW_FRAMES_COUNT - 1`: va fissato a 20, o il 21 diventa il 22.
- Il default sta in `new_game.c:113` (oggi 0 = TYPE 1).
- Le **strisce del Sì/No** (D9) non sono una cornice: oggi il cursore è un
  carattere (▶) e `RedrawMenuCursor` (`menu.c:704`) riempie con l'indice 1, il
  fondo pieno della finestra. Servono un disegno proprio su pixel trasparenti
  (0) e un bordo scuro di 1 px, o la striscia chiara sparisce su neve e sabbia.
  `menu.c` è condiviso da molti menu: le strisce valgono solo per le scelte
  aperte sul campo con la cornice 22. **Da misurare in fase**: colori liberi
  nella palette della finestra, liste lunghe (nel mockup il passo è 18 px, oggi
  è 16) e scelte che scorrono. È il pezzo più rischioso della fase.
- Fuori: i cartelli col nome della zona (`map_name_popup.c`, un disegno per
  tipo di luogo, non seguono COLOR) e la forma dei riquadri di lotta.

### 3.4 Censimento delle schermate (25/12)

Dai file con un proprio `SetVBlankCallback` o `AddWindow` e dagli script `_hns`;
le righe con (E) sono state aperte in emulatore, DEFAULT chiaro e Oro scuro.

| Schermata | Oggi | Dove va |
| --- | --- | --- |
| Menu iniziale, CONTINUE / NEW GAME (E) | sfondo lilla fisso, **ignora** COLOR e DARK UI (`main_menu.c`) | entra (D11), fase 11 |
| Tastiera dei nomi: giocatore, soprannomi, box, codici (E) | grafica GBA, **ignora** i temi (`naming_screen.c`) | entra (D11), fase 11 |
| Riquadro di ricerca del DexNav, sul campo (E) | nero fisso, **ignora** i temi (`AddSearchWindow`, `dexnav.c`) | entra (D11), fase 5 |
| Lotta: barre della vita, comandi, mosse (E) | segue i temi, forma classica | secondo piano (D8, D11) |
| Evoluzione, Sala d'Onore (E), schiusa | scena propria, il riquadro del testo è condiviso | il testo segue D10, la scena resta |
| Soldi, gettoni, PC del giocatore, negozi | finestre standard | seguono D10, da guardare nella fase 3 |
| Nome della zona (E) | un disegno per tipo di luogo | resta |
| Orologio (E), posta, scheda delle bacche, Voltorb Flip, slot, gare, Pokémelle, diploma | grafica propria | resta |
| Parco Lotta, Union Room, Dono Segreto | grafica propria | resta |
| Scelta dello starter di Hoenn (`starter_choose.c`) (E) | non usata: in HnS si sceglie dal laboratorio | niente |

### 3.5 Lotta: appunti per il secondo piano

- Mockup `battle_menu` e `battle_moves` su `ui-restyle/battle_field.png`, una
  cattura della ROM con gli sprite dell'interfaccia nascosti.
- Da risolvere lì: nomi di 12 lettere nella barra, stato, icone dei tipi e
  dell'alfa, lotte in doppio (quattro barre), mega e Tera, INFO della mossa.
  Le barre sono sprite: il taglio obliquo va nel disegno, non nella finestra.

## 4. Spazio misurato

- ROM: 32.334.388 byte su 33.554.432 (**96,36%**). Fino all'avviso (98%)
  restano 536 KB, fino all'errore (99,5%) circa 1 MB.
- Grafica del summary BW non compressa: 39 KB in tutto (25 di tile, 14 di
  tilemap). L'oggetto del summary di oggi è 29 KB: sostituirlo costa poco.
- Salvataggio: niente (D6; la cornice 22 sta nei 5 bit di oggi).
- VRAM e palette: **non misurate**, primo compito di ogni fase. Il rischio è
  dove ci sono già molti sprite (DexNav, squadra, Pokédex): le palle si
  disegnano su BG, mai come sprite.

## 5. Fasi

Modelli: famiglia; per la versione vale il limite scritto in `/new-plan`.
Cancello comune a tutte: build verde, `make check BUILD=hns TEST_SCOPE=core` e
smoke verdi, screenshot delle otto combinazioni guardati uno a uno, ogni tasto
di prima provato, `CHANGELOG.md`, regola dell'area aggiornata.

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Kit** (`src/ui_kit.c`: palette per modo e colore, testata, fascia, linguetta, palla, suggerimenti) e **opzioni + sfide** come prima schermata | Opus | test sulla tabella dei colori: ogni modo ha testo leggibile sul suo fondo (contrasto minimo scritto nel test); tutte le pagine delle opzioni e delle sfide, anche dalla nuova partita; con tutte le descrizioni misurate |
| 2 | **Squadra SwSh**, con scelta, scambio, uso di uno strumento, lotta, doppia | Opus | tutti gli stati della riga (KO, alterato, uovo, compagno, scelto); caramella e MT usate; memoria video misurata |
| 3 | **Dialoghi: FRAME TYPE 22** (D10): box, targhetta, cartello, cornice, Sì/No | Opus | test: TYPE 21 e le altre restano sul loro numero; dialogo, cartello, scelta multipla, salvataggio, negozio, lotta e intro; un salvataggio vecchio tiene la sua cornice |
| 4 | **Libro missioni** | Sonnet | test: ogni testo del libro sta nel nuovo spazio; immagini, preferiti, sottomissioni |
| 5 | **DexNav**, con il riquadro di ricerca sul campo: finestra di 28x3 tile, in alto se la meta è sotto | Sonnet | erba, acqua e nascosti pieni; ricerca avviata e chiusa; una zona vuota |
| 6 | **Borsa**, da campo e in lotta, e **negozio** | Sonnet | tutte le tasche, vendita, ruota di SELECT, cessione a un Pokémon; barattolo |
| 7 | **Summary BW, port**: pagine, animazioni e tutti i 12 ingressi | Opus | ogni ingresso aperto e chiuso; imparare una mossa con quattro già note; uovo; crediti aggiunti |
| 8 | **Summary BW, funzioni nostre**: IV/EV, ricorda mosse, Pokédex, alfa, COLOR e DARK UI; tolto il vecchio | Opus | confronto voce per voce col summary di oggi; test su IV mostrati nelle modalità; etichette leggibili allo scuro |
| 9 | **Ricorda mosse** (si apre con START dal summary: deve avere lo stesso look) ed **editor IV/EV** | Sonnet | le quattro liste, la vista gare, imparare e rinunciare; aperto da summary, PC e NPC (`relearner.md`) |
| 10 | **Pokédex**: elenco, ricerca, scheda e pagine interne; resti dell'ambito | Sonnet | ogni pagina; la 0 della pal 0 non toccata (`ui_theme.md`); nessuna schermata dell'ambito col look vecchio |
| 11 | **Menu iniziale e tastiera dei nomi** | Sonnet | senza salvataggio, con uno valido e con uno rotto; nome, soprannome, box e codice; il menu iniziale legge COLOR e DARK UI dal salvataggio già caricato |
| 12 | **Chiusura**: documenti, immagini del README, `/code-review`, PR in `master` | Opus | revisione sull'intero diff, ROM provata e consegnata |

Il `.srm` dell'utente serve nelle fasi 2, 3, 6, 7 e 10 (squadra, borsa e Pokédex
pieni); per le altre basta la partita di prova.

L'ordine mette prima le schermate della issue #302. **Il punto di giudizio è
dopo la fase 2**: opzioni e squadra provate in gioco dicono se lo stile regge
prima di ridisegnare il resto.

## 6. Scartato, e perché

- **Solo ricolorare** le schermate: seguono già COLOR (piano `ui-theme`); è la
  forma che le fa sembrare di giochi diversi.
- **Un'opzione "stile vecchio/nuovo"** per tutta l'interfaccia: due grafiche e
  due disposizioni per schermata, da provare in 16 combinazioni.
- **Schermate SwSh di Montblanc** (summary, borsa, PC): coerenti fra loro, non
  col menu Start, che è il riferimento scelto.

## 7. Diario delle fasi

### 7.1 Fase 1, com'è stata fatta (25/12)

- **Kit**: `src/ui_kit.c` (palette, pagina a strisce, bande oblique, testata con
  pallini e linguetta chiara, suggerimenti, palla, cursore delle liste). Trappole e
  ruoli in `.claude/rules/ui_kit.md`. La palla c'è ma nessuna schermata la usa ancora.
- **Opzioni e sfide**: erano due copie dello stesso disegno; ora è uno solo,
  `src/settings_screen.c`, e i due file tengono voci, valori e blocchi (1050
  righe in meno nei due file, 492 in quello comune). Con DEFAULT seguono DARK UI.
- **Scelte mie rispetto al mockup**, da confermare in gioco:
  - barra a destra per dire quante righe restano (nel mockup non c'era niente);
  - suggerimenti con quello che i tasti fanno davvero: nelle opzioni B salva ed esce e
    A non fa nulla (il mockup scriveva "A Save, B Back");
  - la cornice scelta con FRAME si vede in un campione accanto alla descrizione: prima
    era la cornice del menu stesso, che non c'è più;
  - Sì/No della conferma già come strisce (D9), disegnate dalla schermata;
  - nomi delle voci in minuscolo come nel mockup; le scelte restano in maiuscolo.
- **Verificato**:
  - otto combinazioni, le 9 pagine in cima e in fondo più FRAME e la conferma, 168
    schermate in otto fogli;
  - tasti: 54 sequenze casuali di 140 tasti sulla ROM di prima e sulla nuova,
    dagli stessi stati (opzioni, sfide da PC, sfide da partita nuova): byte salvati
    uguali in 53; l'altra ha solo un tipo diverso, tirato a sorte da ONE TYPE = RANDOM;
  - lo scorrimento a pixel uguale al ridisegno intero in 306 passi su 306;
  - opzioni aperte dal menu iniziale con un salvataggio valido, e ritorno;
  - `core` verde, smoke `--maps` verde (484 mappe). Ogni test nuovo
    visto cadere rovinando la riga che copre.
- **Non provato**: hardware vero.

**Handoff per la fase 2 (Opus, squadra SwSh)**

- Il kit vuole una palette BG intera, con la 0 come pagina. La squadra SwSh usa
  già molte pal (`dark_ui.md`, `party_menu.md`): **contarle prima**, e decidere se il kit
  sta in pal 0.
- Le finestre delle righe devono restare con i pixel trasparenti a 0 per
  mostrare la pagina; le icone sono sprite sopra le bande.
- Barra dei PS: verde, giallo e rosso non sono nel kit (16 ruoli pieni): servono
  un'altra pal o gli sprite di oggi.
- `UiKit_DrawBall` va guardata per la prima volta in uno screenshot lì.
- Gli stati "compagno" ed "esausto" non hanno un ruolo: vanno decisi sui colori di oggi.
- Per provare i tasti: stesso stato iniziale sulle due ROM (`tools/smoke/rom.py`),
  tasti casuali con lo stesso seme, confronto della RAM all'uscita. Mascherare
  `candyJarExp` (SB3 +52, cifrato con una chiave casuale) e il tempo di gioco.
- Serve il `.srm` dell'utente (squadra piena con stati veri).
- README e FAQ dicono che COLOR su DEFAULT lascia i colori di HnS: dalla fase 1
  non vale più per opzioni e sfide. Da riscrivere insieme agli screenshot, fase 12.

### 7.2 Fase 2, com'è stata fatta (25/12)

- **Sfondo fermo nelle liste** (chiesto dall'utente dopo la fase 1): la riga
  alterna di opzioni e sfide segue il posto sullo schermo e non la voce, che a ogni
  passo scambiava chiaro e scuro. Fermo anche lo sfondo della squadra, che scorreva.
- **Squadra SwSh** ridisegnata col kit: sei righe oblique di 24 px, Pokémon scelto
  nella palla, sotto nome, livello, strumento e tasti; messaggi, azioni, Sì/No e
  quantità come strisce. Circa 2200 righe in meno; tolti i disegni che nessuno usava più.
  Trappole in `.claude/rules/party_menu.md`. La classica non cambia (D7).
- **Scelte mie, da confermare in gioco**:
  - KO rosso scuro in ogni tema (D10 di `ui-theme`); se è scelto, solo la metà destra;
  - il primo dei due in uno scambio è **bianco**: nel DEFAULT di prima aveva lo stesso
    colore del cursore;
  - niente freccia: il cursore è la fascia; lo strumento da usare lo segue a destra;
  - i tasti stanno sotto il Pokémon, non in fondo a tutto lo schermo: sei righe e una
    striscia intera non entrano in 160 px;
  - l'interruttore del Pokémon che segue è una palla accesa o spenta.
- **Tolto codice spento** da sempre qui (`SWSH_PARTY_BATTLE_DETAILS` FALSE): dettagli
  delle mosse in lotta e i loro suggerimenti di tasti.
- **Corretto per strada**: undici azioni uscivano dallo schermo in alto; con Ricarica il
  nome e l'icona dello strumento a destra non seguivano il cursore.
- **Giudizio dell'utente** (25/12): lo stile piace. Provata la squadra senza le strisce
  della pagina; **restano, ma ferme**: non devono muoversi con il cursore, in nessuna schermata.
  Misurato su 99 fotogrammi nella squadra e 169 nelle opzioni: fuori da righe, ritratto e testi
  nessun pixel della pagina cambia.
- **Verificato**:
  - otto combinazioni; righe normale, scelta, KO, KO scelto, alterata, uovo, compagno, prima
    dello scambio, vuota;
  - Pozione, Cura Totale, Caramella Rara (quantità, due pagine di statistiche), MT (non
    compatibile, quattro mosse note, rinuncia), Etere, Ricarica, dare, togliere, spostare,
    scambiare, scelta di tre; lotta singola, doppia, invio obbligato, arrivo del compagno;
  - tasti: 72 sequenze casuali (2568 tasti) sulla ROM di prima e sulla nuova dagli stessi stati
    (squadra, Pozione, Cura Totale, Etere, Caramella, MT): dopo ogni tasto schermata, cursore
    e 600 byte della squadra uguali;
  - classica: 28 fotografie uguali pixel per pixel alla ROM di prima;
  - memoria video: gli `STATIC_ASSERT` in testa a `swsh_party_menu.h`; heap libero con la
    squadra aperta 65.600 byte sul campo (era 68.696) e 16.864 in lotta (era 19.960);
  - `core` 323 verdi, smoke `--maps` 484 mappe; ogni test nuovo visto cadere annullando la
    riga che copre.
- **Revisione della PR** (#306): la barra dei PS si riempiva più piano di prima, perché ogni
  punto ridisegnava la riga; ora solo i numeri, un fotogramma a punto. Aperti anche posta, catalogo di
  Rotom, Cubo Zygarde, pietra, menta, capsula, vitamina, Ball e Cenere Magica: squadra uguale alla ROM
  di prima. Le fusioni sono spente nel gioco (`P_FUSION_FORMS` FALSE).
- **Cenere Magica** (chiesto dall'utente): ritratto, nome, oggetto e icona dello strumento seguono il
  Pokémon che guarisce (`ShowSelectedMon`, la stessa del cursore); prima restavano sul primo, anche
  nel menu vecchio.
- **Non provato**: hardware vero; Parco Lotta.

**Handoff per la fase 3 (Opus, dialoghi: FRAME TYPE 22)**

- Le liste oblique (`DrawPopupRow`, `OpenPopup`, `Popup_ProcessInput`) e la striscia dei
  messaggi (`DrawMessageStrip`) stanno in `swsh_party_menu.c`, non nel kit: se la fase 3 le
  vuole uguali, si spostano in `ui_kit.c` adesso, con due schermate che le usano.
- La freccia "continua" dei messaggi usa i pixel 1 e 2 (`gTextFlags.useAlternateDownArrow`):
  sulla palette del kit sono bianco e grigio; quella normale prenderebbe colori a caso.
- Una pagina nuova di testo (`\p`) svuota tutta la finestra, bordo obliquo compreso: va
  ridisegnato (`Task_PrintAndWaitForText`).
- Serve il `.srm` dell'utente (tiene la sua cornice).
- README, FAQ e `docs/plus/`: gli screenshot della squadra sono quelli vecchi, fase 12.

### 7.3 Fase 3, com'è stata fatta (25/12)

- **FRAME TYPE 22** (`WINDOW_FRAME_SLANT` = 21 nel salvataggio): cornice, box, targhetta e
  cartello obliqui, coi colori del kit nelle otto combinazioni. La grafica la genera
  [`ui-restyle/frame22.py`](ui-restyle/frame22.py). Predefinita nelle partite nuove
  (`new_game.c`); nessuna migrazione (5 bit, valore 21). `WINDOW_FRAME_GBC` fissato a 20.
- **Strisce al posto dei riquadri** per le scelte aperte sul campo (`menu.c`, `TryStartStrips`):
  Sì/No, scelte multiple, griglie, PC, negozio, salvataggio. Chi apre il menu non sa niente: i
  pixel già stampati cambiano colore sul posto. Trappole in `.claude/rules/dark_ui.md`.
- **Scelte mie, da confermare in gioco**:
  - il passo resta 16 px (18 nel mockup): cambiarlo sposterebbe tutte le liste;
  - la destra di una striscia è obliqua solo se nessuna lettera ci finisce sopra, se no è dritta
    (menu del PC di Bill e del proprio PC);
  - il cartello ha i due lati grigi: non parla nessuno;
  - la targhetta tiene il colore della classe degli allenatori;
  - **restano nel riquadro**, con la cornice 22: le liste che scorrono (`dynmultichoice`,
    `ShowScrollableMultichoice`, elenchi del PC), perché il loro cursore è di `list_menu.c`, e i
    Sì/No fuori dal campo (introduzione, negozio in acquisto, borsa, scambio, §3.3).
- Le liste oblique della squadra (`DrawPopupRow`) **non** sono andate nel kit: là si disegna la
  striscia e poi il testo, qui si ricolora un testo già stampato. Non c'era codice in comune.
- **Verificato** (salvataggio dell'utente, ROM di prima contro nuova):
  - il salvataggio tiene la sua TYPE 1; dopo salva, reset e Continua la 22 resta 22; una partita
    nuova parte dalla 22;
  - TYPE 1 e TYPE 21: 21 fotografie (dialogo, griglia, salvataggio, PC, scatole, negozio, borsa,
    squadra, opzioni, lotta, menu Start), **zero pixel di differenza** con la ROM di prima;
  - le 170 scelte multiple degli script, nella loro posizione: 5 sequenze di tasti ciascuna, stesso
    risultato della ROM di prima; guardate tutte con la 22;
  - otto combinazioni: dialogo con targhetta, cartello, Sì/No con immagine, negozio. In quattro
    anche la targhetta di classe; in tre negozio in acquisto, lotta e telefonata;
  - opzioni: FRAME gira 20, 21, 22, 1 col campione giusto e salva il valore;
  - `core` 331 verdi, smoke `--maps` 484 mappe; ogni test di `test/text_window.c` visto cadere
    annullando la riga che copre.
- **Non è un difetto della 22**: con il cartello del nome della zona ancora aperto, un'immagine
  (`showmonpic`) perde l'angolo in alto a sinistra quando quello si chiude. Succede uguale nella ROM di
  prima, e solo se lo script parte subito dopo l'arrivo.
- **Revisione della PR** (#307), due difetti corretti:
  - uscendo da una scatola, o dalla borsa aperta dal PC, il menu del PC tornava nel riquadro: si riapre mentre il
    campo sta ancora tornando (`CB2_ReturnToFieldLocal`);
  - l'arbitro dell'Arena (e la voce fuori campo di `battle_controller_oak_old_man.c`) disegna la box a mano,
    coi tile nell'ordine vecchio: ora `DrawSlantMessageBox`. Visto disegnando la box in una lotta qualunque, non in Arena.
- **Non provato**: hardware vero; collegamento; Parco Lotta; Sala d'Onore e tastiera dei nomi con la 22.

**Handoff per la fase 4 (Sonnet, libro missioni)**

- `quest_book.c` ha una palette sua (`sQuestThemeEntries`): col kit diventa `UiKit_GetPalette`, e
  DEFAULT + DARK UI diventa scuro (D1). Leggere `.claude/rules/ui_kit.md` e `quest_book.md`.
- Le strisce di questa fase valgono solo sul campo (`Menu_CanUseStrips`): nel libro non partono, un Sì/No lì
  va disegnato col kit, come in `settings_screen.c`.
- Lo sfondo sta fermo quando si scorre (§7.2); le righe alterne sono state tolte dopo (§7.8).
- Per confrontare due ROM pixel per pixel: stesso salvataggio, stessi tasti, stessa cornice, con
  `tools/smoke/rom.py`. Un confronto a zero va provato anche fra due cornici diverse, o non prova niente.
- `.srm` dell'utente utile per missioni a metà, preferiti e sottomissioni.
- README, FAQ: gli screenshot dei dialoghi sono quelli vecchi, fase 12.

### 7.4 Fase 4, com'è stata fatta (25/12)

- `quest_book.c` non usa più `list_menu`: lista propria, testata col conteggio, stato a destra,
  immagine in una palla in basso, palette del kit (`QuestBook_GetRowPalette` aggiunge i verdi).
  DEFAULT + DARK UI è scuro (D1). "Return to" è diventato "Go to": il piede è più stretto.
- Trappole in `.claude/rules/quest_book.md`. VRAM e OAM si azzerano all'apertura.
- **Verificato** col salvataggio dell'utente: lista, dettagli, preferiti, sottomissioni, filtri,
  A-Z, immagini, otto palette; `test/quest_book.c` (testi nel loro spazio, contrasto) visto cadere.

### 7.5 Fase 5, com'è stata fatta (25/12)

- DexNav e riquadro di ricerca (28x3, in alto se la meta è sotto) col kit; via la grafica
  `graphics/dexnav/gui*`, le altre immagini non più usate e `dexnav_pal.pal`.
- **Verificato**: erba e acqua piene (Percorso 32), specie registrata, zona vuota (S.S. Aqua),
  riquadro in alto e in basso, otto palette; due test in `test/dexnav.c` visti cadere.
- **Non provato**: la riga Hidden è sempre vuota (in `wild_encounters.json` di HnS non ci sono
  incontri nascosti), quindi la ricerca di un nascosto non è raggiungibile. La palla "presi tutti"
  sulla riga Hidden vuota c'era già (`CapturedAllHiddenMons`), lasciata.

### 7.6 Fase 6, com'è stata fatta (25/12)

- Disegno comune in `bag_screen.c`, usato da borsa e negozio; trappole in `.claude/rules/bag.md`.
  Il mockup non aveva il negozio: lista e barra della borsa, finestre di soldi, quantità,
  messaggio e Sì/No come prima.
- **In lotta** la finestra a schermo intero non stava nell'heap (schermata blu, 8296 byte): il
  pannello si disegna a strisce.
- Via la palla che gira al cambio tasca, le frecce, i puntini di tasca e i fondi che scorrevano
  (borsa e negozio). I file grafici di upstream restano, senza `INCBIN`.
- Icona dell'oggetto centrata nella palla dopo una segnalazione dell'utente (era 3 px a
  sinistra e 1 in alto).
- **Verificato** col salvataggio dell'utente: tasche, menu, sposta, ordina, butta, vendi,
  deposita, dai, REGISTER su SELECT, MT, borsa in lotta, Candy Jar; negozi Mart, BP, Kurt,
  decorazioni; otto palette su borsa e Mart. Quattro test in `test/bag.c` visti cadere; `core`
  340 + 6 attesi falliti, smoke `--maps` 484 mappe.
- **Dopo la prova dell'utente**: via il contatore `presi/posti` in testata (sulle MT non
  dice quante ce ne sono); in borsa e negozio menu a strisce, cornice 22 e box dei messaggi
  obliqua con ogni FRAME TYPE (`Menu_HasSlantLook`); il negozio ora segue anche COLOR (via
  `ApplyDarkUiBoxPalettes`); le strisce su due colonne si toccano. Test in
  `test/text_window.c` visti cadere. Restano com'erano BUY/SELL/QUIT e il dialogo del
  commesso sul campo, che seguono FRAME.
- **Review**: riga toccata del negozio in un font diverso, numeri delle MT scuri sulla barra (e
  PP tagliato), striscia vuota accanto a CANCEL sulle MT, ultima striscia di una griglia
  dispari senza bordo. Corretti, con tre test visti cadere.
- **Non provato**: hardware vero; borsa dalle schermate della Fiera e dalle signore del Quiz e
  del Favore; scambio in collegamento.

**Handoff per la fase 7 (Opus, summary BW)**

- Il kit copre ora opzioni, squadra, dialoghi, libro, DexNav, borsa e negozio: restano summary,
  ricorda mosse, editor IV/EV, Pokédex, menu iniziale e tastiera.
- La borsa si apre anche dal summary (mosse, strumenti): provare gli ingressi del summary con
  la borsa nuova, e **misurare l'heap** prima di una finestra grande (§7.6).
- Un'icona 24x24 in uno sprite 32x32 si centra con `+4, +4` (`bag.md`).
- Si confrontano le schermate con `tools/smoke/rom.py`; il `.srm` dell'utente serve.

### 7.7 Fase 7, com'è stata fatta (25/12)

Con la 8, nella stessa PR (richiesta dell'utente). Fatti e trappole: `.claude/rules/summary.md`.

- **Strada diversa dal §3.1**: non il file di RavePossum con le nostre funzioni sopra, ma il
  **nostro file con la sua grafica**. Cambia solo il disegno: niente font nuovo (tutto in
  `FONT_SMALL`, come nei mockup) e niente ritocco a `pokemon.c`, perché l'ombra copia lo
  sprite del ritratto.
- `ui-restyle/summary.py` converte tile e tilemap dell'originale: una palette, 265 tile, con
  `LABEL` staccata dalla carta (la trappola del §3.1).
- Sfondo fermo; cambio pagina e riquadro della mossa in mosaico (8 e 6 fotogrammi); il
  ritratto si rianima ogni 5 secondi, senza verso.
- **Crediti**: README con tutti gli autori chiesti, pagina "Menus" dei crediti di gioco con
  RavePossum e Againsts. `CREDITS.md` resta quello di upstream, come dice il README.
- **Verificato** col salvataggio dell'utente: squadra, PC, lotta (squadra SwSh), mossa imparata
  salendo di livello in lotta, evoluzione, ricorda mosse, Pokédex e ritorno, uovo, Pokémon di
  sola lettura. Mosse imparate uguali alla ROM di prima. Heap minimo in lotta da 8,8 a 18 KB.
- **Non provato**: scambio in collegamento e in gioco, Fabbrica, lotta multipla (aprono la
  stessa funzione, coi modi provati sopra); hardware vero.

### 7.8 Fase 8, com'è stata fatta (25/12)

- IV/EV, voti, natura della menta, alfa, shiny, segni, Pokérus guarito, nastri, stato, ricorda
  mosse e Pokédex sono rimasti nel codice: hanno un posto nuovo. Strumento sulla prima
  pagina, abilità su SKILLS, barra PS in più; il titolo dice `SKILLS: IVs` o `EVs`.
- La testata mostra **un** tasto che lì funziona davvero (mosse: START RELEARN solo se c'è
  qualcosa da ricordare); A sulle mosse è scritto sotto la lista.
- **Trovati provando**: icona di stato dietro la pagina; cursore sparito passando fra le due
  pagine mosse nella scelta della mossa da dimenticare; righe più larghe di uno spazio per un
  difetto di `BreakStringNaive`. Le descrizioni lunghe delle gare prima uscivano dal riquadro.
- **Verificato**: 112 sequenze casuali di 28 tasti sulle due ROM (squadra, sola lettura, scelta
  della mossa con e senza mossa nuova): stessa schermata, stessa squadra, stesso esito a
  ogni tasto. Otto combinazioni guardate. Sei test in `test/summary_screen.c`, visti cadere;
  `core` 353 + 6 attesi falliti, smoke `--maps` 484 mappe.
- **Pagina liscia** in opzioni, sfide, libro missioni, borsa, negozio, DexNav e squadra SWSH
  (chiesto dall'utente guardando la PR): via le righe grigie alterne, che con le strisce
  oblique facevano una scacchiera, poi anche le strisce, che stancavano la vista. Tolti
  `UiKit_SetStripe`, `UiKit_LoadPage` e il loro BG (2 KB di heap in meno per schermata).
  I mockup hanno ancora le strisce. Il summary tiene righe e griglia sottili di RavePossum.
- **Borsa**: lo zaino usciva dal riquadro scuro; ora è all'80% (con la matrice affine, la grafica
  non cambia) e a metà altezza del riquadro, con almeno 8 px di margine in ogni tasca. **DexNav**: pannello a bordo dritto e fino alla
  barra, le punte delle etichette restano dentro.

**Handoff per la fase 9 (Sonnet, ricorda mosse ed editor IV/EV)**

- Fondo liscio: niente strisce dietro al testo né righe alterne.

- Il ricorda mosse si apre dal summary con START e ci torna: è la schermata accanto, deve
  avere testata, piastre e riquadro della mossa uguali. Colori: `SummaryScreen_GetPalettes`.
- Le piastre e il riquadro sono tile in `graphics/summary_screen/bw/tiles.png`; il cursore è
  lo sprite `move_select.png`. Riusarli costa meno che ridisegnarli col kit.
- `SummaryScreen_BreakText` spezza le descrizioni; `relearner.md` ha le trappole su categorie
  e uscite (PC, NPC).
- Un test può aprire la schermata vera: come in `test/summary_screen.c` (`VBlankIntrWait` a
  ogni fotogramma, e **un nome al giocatore**, o `DoesMonOTMatchOwner` scrive a caso in EWRAM).
- Confronto con la ROM di prima: `tools/smoke/rom.py`, stesse sequenze di tasti.

### 7.9 Fase 9, com'è stata fatta (26/12)

- **Ricorda mosse** in `src/move_relearner_screen.c`: la grafica della pagina mosse del summary
  della fase 8, non il mockup del kit (lo chiedeva l'handoff). Categoria in testata, pallini
  per le categorie con mosse, SELECT per le gare. Il vecchio disegno è tolto da
  `menu_specialized.c`. **Editor IV/EV** ridisegnato col kit (`ui_stat_editor.c`).
- La cella scelta dell'editor è spostata di 4 px: con la pendenza le ultime cifre uscivano
  (segnalato dall'utente).
- **Verificato**: scorrimento, giro fino ad ANNULLA, rinuncia, imparare passando dal summary,
  NPC senza pallini, otto combinazioni; test `move_relearner.c` e `ui_stat_editor.c` visti
  cadere. **Provati dopo** (26/12, sotto).

### 7.10 Fase 10, com'è stata fatta (26/12)

- **Sfondi generati**: `tools/gen_dex_ui.py` legge quelli HGSS (intatti) e scrive
  `graphics/pokedex/kit/`. Via griglia e ombre, barre dei titoli inclinate, testata del kit
  con la pagina scelta su un blocco obliquo, ricerca ridisegnata al suo posto.
- **Pal 0 = kit** per ogni COLOR e DARK UI (`GetDexKitPalette`); la entry 0 non si scrive.
- **Scelta da giudicare**: finestre, testi e tasti sono dove stavano. L'elenco **non** ha la
  disposizione del mockup (testata "Visti/Presi", tipo e altezza a destra, fascia dei tasti):
  sarebbe stato riscrivere lo scorrimento della lista.
- Invariati: misuratore VU e onda del verso, mappa dell'AREA, variante DECA (spenta),
  Pokédex non HGSS (spento).
- **Verificato** in mGBA: elenco, menu START, ricerca, scheda, statistiche, evoluzioni e
  verso nelle otto combinazioni; area, forme, misure, risultati di ricerca e pagina di
  cattura (anche dopo una cattura vera) in alcune.
  Test `pokedex.c` visto cadere.

### 7.11 Fase 11, com'è stata fatta (26/12)

- **Menu iniziale** (`main_menu.c`) e **tastiera dei nomi** (`naming_screen.c`) col kit;
  stati e tasti invariati. Tolti gli asset non più usati e il messaggio "mandato al PC",
  che nessun percorso raggiungeva.
- Il blocco CONTINUE segue la pendenza anche nel testo (segnalato dall'utente).
- **Verificato**: senza salvataggio, valido, uno slot rotto, file cancellato; OPTION e
  ritorno, titolo e ritorno; soprannome, box, rivale, giocatore; otto combinazioni.
  Test `main_menu.c` e `naming_screen.c` visti cadere.

**Secondo giro sulle fasi 9-11 (26/12, coi tasti veri, ROM nuova e di prima a confronto)**

- **Il ricorda mosse sembrava aprirsi due volte** (segnalato dall'utente): fotogrammi 27-38 a
  piena luce, nero al 39, poi la dissolvenza. Ora resta nero dal 17 al 34 e si apre una
  volta; vale anche tornando da "quale mossa dimenticare". Test visto cadere.
- Trovati e corretti: freccina della tastiera sul cerchio (soprannomi e Walda), bordo destro
  del pannello dei tasti spezzato, angoli bianchi e freccia a metà sul tasto del verso,
  "full- body" nelle descrizioni.
- **Provati**: ricorda mosse da squadra, PC e NPC (script di Fallarbor e quello generico, lanciati
  dal campo: nessuna mappa di HnS li usa), liste livello/tutor/uovo/MT, gare nelle otto
  combinazioni, imparare e rinunciare; tastiera dopo cattura e schiusa, shiny, femmina, Walda,
  codice; Pokédex dopo una cattura vera, statistiche, verso, modalità Johto. Nessun lampo su
  più di 30 passaggi fra schermate.
- **Revisione (26/12)**: la Ball dei catturati aveva perso il rosso e l'impronta era scura su
  scuro (il Pokédex non ricolora più la pal 15): corrette, con test.
- Restano com'erano: circa 40 fotogrammi di pagina vuota prima del menu iniziale, e le lettere
  che scorrono sopra il nome al cambio di pagina della tastiera.

**Handoff per la fase 12 (Opus, chiusura)**

- Le immagini del README e l'artifact dei mockup mostrano ancora le schermate vecchie di
  menu iniziale, tastiera, Pokédex, ricorda mosse ed editor.
- Da decidere con l'utente: la disposizione dell'elenco del Pokédex (§7.10). Decisa: D12.

### 7.12 Fase 12, com'è stata fatta (26/12)

- **Revisione sull'intero diff** (`/code-review` medium su `master...plan/ui-restyle`, più i
  controlli di `/pr-review`): un difetto. Spostando uno **Strumento Base**, il segno sull'oggetto
  spariva quando la sua riga usciva dallo schermo e rientrava, perché la riscrive `list_menu`
  (`bag.md`). Corretto; test in `test/bag.c`, visto cadere (0 pixel segnati).
- **Controlli del repo**: `#if`/`#endif` pari nei file toccati, nessun `assertf` aggiunto,
  nessun campo nuovo nei salvataggi, nessun test tolto o allentato, `master` fermo alla base.
- **Immagini del README rifatte dalla ROM**: squadra, borsa, opzioni, libro, summary, negozio,
  editor IV/EV; nuove DexNav, Pokédex e finestra di salvataggio con TYPE 22. Riscritte le righe
  di README, FAQ, `AT_A_GLANCE` e port report che descrivevano le schermate sostituite.
- **ROM provata**: undici schermate in DEFAULT chiaro e scuro, Oro scuro, Argento chiaro,
  Cristallo scuro; BUY/SELL/QUIT e salvataggio in sei combinazioni; summary da squadra e
  dal cancellamosse; scheda del Pokédex, ricorda mosse, menu iniziale, tastiera ed editor nelle
  otto (anche nell'artifact). Partita nuova, nessun `.srm` dell'utente in questa fase.
- **Trappola di chi prova**: una schermata aperta con `rom.call` appena arrivati su una mappa
  ha ancora `Task_MapNamePopUpWindow` vivo, che le chiude la finestra 1 (nel summary: nome
  tagliato e niente suggerimento). In gioco non succede. Aspettare 400 fotogrammi; e dopo
  aver scritto COLOR o DARK UI in RAM, ricaricare il campo passando dalle opzioni.
- **Suite intera**: 4713 passati, 6 falliti attesi, 11 falliti noti, nessun altro; smoke `--maps` 484 mappe.
  La correzione della borsa provata anche coi tasti sulla ROM.
- **Non provato**: hardware vero; scambio in collegamento.

**Deciso dall'utente (26/12)**: l'elenco del Pokédex resta con la disposizione di prima (§7.10).
Lotta, Pokégear, scheda, PC e Volo sono il secondo piano (D8, D11).
