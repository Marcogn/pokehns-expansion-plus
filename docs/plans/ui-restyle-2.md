# Piano: lo stile nuovo in lotta, PC e Pokégear (ui-restyle-2)

**Stato (26/12): chiuso, tutte le 11 fasi fatte; in `master` con la #319.**

## 1. Cosa si fa

Le schermate che `ui-restyle` ha lasciato fuori (sue D8 e D11) prendono lo
stesso linguaggio: **lotta**, PC dei box, Pokégear con le sue pagine, mappe,
scheda allenatore, cartello della zona e le schermate piccole. In chiaro e
scuro, con DEFAULT e i tre COLOR. Cambia l'aspetto, non i comandi.

Mockup accanto alle schermate di oggi, otto combinazioni:
<https://claude.ai/artifact/DbDjhLnRPsRzG6xCNwUXK8>. Fogli del DEFAULT chiaro:
[schermate](ui-restyle-2/mockup-default-light.png),
[cartelli](ui-restyle-2/signs-default-light.png). Si rifanno con
[`ui-restyle-2/mockup.py`](ui-restyle-2/mockup.py). `battle_menu` e
`battle_moves` sono quelli del primo piano, invariati.

## 2. Decisioni

Dell'utente (26/12), definitive:

| # | Decisione |
| --- | --- |
| D1 | Barre della vita: **solo lo stile nuovo**. L'opzione BATTLE UI sparisce, con GEN 3 e GEN 4. |
| D2 | Gli **sfondi dei box restano**; cambia ciò che sta intorno. |
| D3 | Entrano anche cartello della zona, Voltorb Flip e slot, orologio e posta (per slot e diploma: §3.6). |
| D4 | Cartello della zona **personalizzato un po' per regione e per luogo**; l'utente li vuole **vedere uno per uno**. |
| D5 | Mockup buoni come direzione, **da ritoccare in fase**: ogni fase mostra all'utente le schermate vere prima di chiudersi. |

L'elenco del Pokédex con la disposizione del mockup (rimasto aperto in
`ui-restyle` §7.10) è stato proposto e **non scelto**: resta com'è.

Scelte tecniche proposte qui (l'utente può cambiarle):

| # | Proposta |
| --- | --- |
| T1 | Il pannello di lotta usa lo stile nuovo **con ogni FRAME TYPE**, come borsa e negozio: con D1 non esiste più una lotta "vecchia" a cui la cornice possa intonarsi. |
| T2 | Il cartello: disegno del luogo a sinistra, **un taglio per Johto e due per Kanto**, nome della regione sotto. |

## 3. Fatti verificati (26/12, `plan/ui-restyle` a fd542127)

Schermate aperte in emulatore con una partita di prova, salvo dove è scritto "dal codice".

### 3.1 Lotta: pannello in basso

- BG0, char block 0, 1024 tile in due; `textbox.4bpp` ne occupa 256. Tre serie
  di finestre: normale, Arena, lezione di Kanto (`battle_bg.c:310,540,779`,
  scelte a `:1000`), con i colori del testo in `battle_message.c:2437`.
- La box è disegnata nella tilemap, e le finestre stanno sopra: il messaggio è
  26x4 tile, le mosse 8x2 l'una (la 1 e la 3 sono 16x2 per i nomi delle mosse Z).
- Con la cornice 22 oggi cambia solo il riquadro dei comandi; la box dei
  messaggi resta quella grigia, e il risultato è a metà fra due stili.
- **`gBattleTextboxTiles` lo usano anche evoluzione, scambio e schiusa**
  (`evolution_scene.c:249,357`, `trade.c:2951`, `egg_hatch.c:543`); si ricarica
  da `reshow_battle_screen.c` e `battle_script_commands.c:11838`.
- Nomi delle mosse in `FONT_SMALL`: 40 su 935 superano i 74 px di una striscia,
  quasi tutte mosse Z; in `FONT_SMALL_NARROW` ne restano 12.

### 3.2 Lotta: barre della vita

- Sono sprite: 128x64 il giocatore in singola, 128x32 le altre
  (`CreateBattlerHealthboxSprites`, `battle_interface.c:670`), con posizioni in
  `sBattlerHealthboxCoords` (`:893`). Testi e barre si scrivono **dentro
  le tile**, con offset fissi per ogni forma: il taglio obliquo va nel disegno
  e non deve toccare le celle dove si scrive.
- `UseGen4BattleUI()` è chiamata in 30 punti: 11 righe in
  `battle_gfx_sfx_util.c`, 19 in `battle_interface.c` (più un commento in
  `party_menu_dispatch.c`). La grafica GEN 4 è in `graphics/battle_interface/gen4/`.
- **Togliere l'opzione** tocca `option_menu.c:82,658,1107,1218`,
  `oak_speech_hns.c:634`, `new_game.c:159`, `docs/plus/OPTIONS.md` (generato).
  Il bit `newBattleUI` (`global.h:272`) **non è zero nei salvataggi di chi
  usava GEN 4**: va tenuto come bit morto, con un commento; per riusarlo serve
  un passo di migrazione che lo azzeri.
- Nome di specie più largo: 59 px (`FONT_SMALL`, 1080 nomi). Con livello 100 e
  sesso entra nella barra avversaria del mockup. I soprannomi scritti dal
  giocatore **non sono misurati**.
- Attaccate alla barra: stato, Ball dei catturati e retino del TcloneR, alfa,
  shiny (rubino con Oro), indicatori mega e Tera, icone dei tipi (posizioni
  legate ai bordi di oggi, `battle_ui.md`), Safari e gara di cattura.

### 3.3 Il resto della lotta

Popup dell'abilità, Ball con R, linguetta MOVE INFO e il suo riquadro
(finestra 18x6), pulsanti di mega/Tera/Dynamax, fila delle Ball della squadra,
aumento di livello, Sì/No, "VS". **Popup, linguetta R e MOVE INFO dividono una
palette** (`battle_ui.md`): si cambiano insieme.

### 3.4 PC dei box

- `pokemon_storage_system.c`, 11.159 righe. BG0 finestre, BG1 pannello del
  Pokémon e menu, BG2 box con sfondo, BG3 fondo che scorre.
- I tasti PARTY POKéMON e CLOSE BOX sono caselle raggiunte dal cursore: il
  mockup li mette nella barra dei tasti, quindi **il percorso del cursore va
  tenuto** o cambiato solo d'accordo con l'utente.
- Ricerca, ordinamento, segno alfa e misure degli spazi: `pc_box.md`. Il PC
  ignora DARK UI: col kit lo segue, anche con DEFAULT.
- Dal codice: si apre in cinque modi (sposta, deposita, ritira, strumenti,
  scegli un Pokémon).

### 3.5 Pokégear, mappe, scheda

- Pokégear (`pokenav*.c`, 15 file): menu, mappa, condizione (squadra, ricerca,
  grafico), chiamate, radio, fiocchi. Voci secondo i flag
  (`GetPokenavMainMenuType`): mappa sola, poi chiamate, radio, condizione,
  fiocchi. La testata in basso "POKéMON GEAR" e il dispositivo sullo sfondo sono condivisi.
- La **telefonata sul campo** (`match_call.c`) ha finestra e icona sue
  (pal 14 e 15, trappola in `dark_ui.md`).
- `region_map.c` è uno solo per Pokégear, Volo, mappa a muro
  (`field_region_map.c`) e AREA del Pokédex. **La mappa è a 8 bit**: usa
  la palette BG quasi intera, quindi i colori del kit vanno contati prima.
- Scheda (`trainer_card.c`): fronte e retro, cinque colori secondo le stelle
  (verde, bronzo, rame, argento, oro), medaglie di due regioni. Si apre
  anche dal Frontier Pass e in collegamento.

### 3.6 Cartello della zona e schermate piccole

- `map_name_popup.c`: 12 disegni di HnS da 80x24 px (`graphics/map_popup/*_hns.png`)
  e una tabella zona → disegno. Finestra 10x3 più 32 tile di cornice
  (0x107 e 0x21D), **una palette sola (14)**. I disegni usano da 6 a 13 colori:
  con quelli del kit due (`historic`, `johto`, 13) non entrano e vanno ridotti.
- Lo stesso disegno serve tutte e due le regioni (`city`, `town`, `ocean`,
  `woods`, `historic`, `cave_brown`): la regione va presa dalla **zona**, non dal disegno.
  Hanno un disegno HnS anche zone che non sono né Johto né Kanto (Alola,
  Sinjoh, Parco Lotta): lì niente tagli in più e niente nome sbagliato.
- Il cartello scorre con tutto il BG0 e si chiude col pannello della cattura (`overworld_catch.md`).
- **Slot e diploma non sono raggiungibili in HnS**: gli script che li aprono
  stanno solo in mappe di Hoenn e di Rosso Fuoco (`MauvilleCity_GameCorner`,
  `CeladonCity_GameCorner_Frlg`, `LilycoveCity_CoveLilyMotel_2F`,
  `CeladonCity_Condominiums_3F_Frlg`). **Fuori dal piano**, finché una mappa non li usa.
- Voltorb Flip c'è (Casinò di Fiordoropoli), l'orologio anche (casa del
  giocatore), la posta dalla borsa, dalla squadra e dal PC del giocatore.

## 4. Spazio misurato (26/12)

- ROM: 32.315.588 byte su 33.554.432 (**96,31%**); fino all'avviso (98%) 567 KB.
  La fase 2 ne libera (grafica GEN 3 e GEN 4).
- Salvataggio: niente di nuovo.
- Lotta, in emulatore:

| Momento | Tile OBJ libere (blocco più lungo) | Palette OBJ libere, su 12 non riservate |
| --- | --- | --- |
| Singola, comandi | 555 (539) | 4 |
| Singola, mosse | 511 (463) | 3 |
| Doppia, comandi | 454 (390) | 6 |
| Doppia, mosse | 362 (354) | 3 |

  Mancano mega/Tera, meteo e animazioni: **la doppia con un gimmick è il caso
  peggiore**, da misurare nella fase 2.
- BG0 in lotta, tile vuote a comandi aperti: 152 da 0xF8 e 520 da 0x1F8; a mosse
  aperte 152 da 0x1F8, 80 da 0x2B0, 176 da 0x350. Sono blocchi vuoti **in quel
  momento**: Sì/No e aumento di livello usano 0x100-0x192, la descrizione della
  mossa 0x350-0x3BB. Palette BG vuote in doppia: 6, 7, 12-15 (la 6 serve all'aumento
  di livello, la 13 al cursore coi temi, 14 e 15 a MOVE INFO).
- PC con un box pieno: 853 tile OBJ libere, 5 palette OBJ libere (una sola con MOVE ITEMS e il menu dei segni, `pc_box.md`);
  in BG0/BG1 solo **47 tile vuote di fila** (0x391) e nessuna palette BG vuota.

## 5. Fasi

Modelli: famiglia; per la versione vale il limite scritto in `/new-plan`.
Cancello comune: build verde, `make check BUILD=hns TEST_SCOPE=core` e smoke
`--maps` verdi, otto combinazioni guardate una a una, ogni tasto di prima
provato, **schermate vere mostrate all'utente (D5)**, test nuovi visti cadere,
`CHANGELOG.md` e regola dell'area aggiornati. Fasi 1-3: anche
`make check BUILD=hns` intero.

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Lotta, pannello in basso**: messaggi, comandi, mosse con PP e tipo, Sì/No, aumento di livello, riquadro MOVE INFO | Opus | test: ogni nome di mossa sta nella sua striscia, contrasto di ogni coppia testo/fondo; normale, lezione e Arena; evoluzione, scambio e schiusa guardate; ritorno da borsa e squadra |
| 2 | **Lotta, barre della vita**: singola, doppia, Safari; via BATTLE UI e le due grafiche vecchie | Opus | test: nome e livello non si toccano, nemmeno col soprannome più largo; un salvataggio con GEN 4 si carica e la lotta è nuova; stati, shiny, alfa, catturato, TcloneR; tile e palette misurate in doppia con un gimmick; barre che scendono e salgono, livello guadagnato |
| 3 | **Lotta, il resto**: popup dell'abilità, Ball con R, linguetta MOVE INFO, icone dei tipi, pulsanti dei gimmick, fila delle Ball, VS | Opus | doppia con due abilità insieme; R tenuto per cambiare Ball; icone dei tipi in singola e doppia; mega dal debug; allenatore con sei Pokémon |
| 4 | **PC dei box**: pannello, testata, menu, strumenti, ricerca | Opus | tile e palette contate prima; tutti e cinque i modi; ogni sfondo; sposta, scambia, selezione multipla, ricerca, ordina, segni; box pieno e vuoto; test sui testi del pannello |
| 5 | **Pokégear**: menu, chiamate e telefonata sul campo | Sonnet | ogni combinazione di voci dai flag; rubrica lunga; chiamata dal menu e ricevuta sul campo; test: nomi e testi della rubrica nel loro spazio |
| 6 | **Pokégear**: radio, condizione, fiocchi | Sonnet | ogni stazione; grafico di un Pokémon e ricerca con risultati; elenco dei fiocchi pieno e vuoto; test sui nomi delle stazioni |
| 7 | **Mappe**: Pokégear, Volo, a muro | Sonnet | palette della mappa contate prima; Johto e Kanto, cambio di regione; volo riuscito e annullato; AREA del Pokédex non cambiata; test sui nomi dei luoghi |
| 8 | **Scheda allenatore**, fronte e retro | Sonnet | da zero a sedici medaglie, ogni numero di stelle, i due sessi; dal menu Start e dal Frontier Pass; test sui valori massimi (soldi, tempo) |
| 9 | **Cartello della zona**, per luogo e regione | Sonnet | **i 12 disegni approvati dall'utente uno per uno**, nel foglio, prima del codice; test: ogni zona di Johto e Kanto dà la sua regione e le altre nessuna, ogni nome entra; cartello col pannello della cattura |
| 10 | **Schermate piccole**: Voltorb Flip (cornice, testi, tasti: non il tabellone), orologio, posta | Sonnet | una partita vinta e una persa; orologio da impostare e da guardare; una lettera con e senza testo; nessuna schermata raggiungibile col look vecchio, o elencata qui col motivo |
| 11 | **Chiusura**: documenti, immagini del README, `/code-review`, PR in `master` | Opus | revisione sull'intero diff, ROM provata e consegnata |

**Punto di giudizio dopo la fase 3**: l'utente gioca qualche lotta con le barre
nuove prima di passare al PC. Le fasi 4-10 non dipendono l'una dall'altra, tranne
la 6 dalla 5: l'ordine si può cambiare.

Il `.srm` dell'utente serve nelle fasi 2 (se ha GEN 4; se no il bit si scrive a
mano), 4 (box veri), 5, 6 e 8 (rubrica, fiocchi, medaglie). Per le altre basta
la partita di prova.

**Fotografie**: le schermate senza menu si aprono con `tools/smoke/rom.py`,
`SetMainCallback2` su `CB2_InitPokeNav`, `CB2_OpenFlyMap`, `CB2_ViewWallClock`,
`CB2_ShowVoltorbFlip`, `ShowPlayerTrainerCard(CB2_ReturnToField)`, e il PC con lo
script `EventScript_PC`. Flag del Pokégear: `FLAG_SYS_POKENAV_GET`,
`FLAG_ADDED_MATCH_CALL_TO_POKENAV`, `FLAG_ENABLE_RADIO`, `FLAG_ENABLE_CONDITION`,
`FLAG_SYS_RIBBON_GET`.

### 5.1 Fase 1, com'è stata fatta (26/12)

- Pannello nuovo in `src/battle_panel.c`; box rigenerata da
  [`battle_textbox.py`](ui-restyle-2/battle_textbox.py). Trappole: `battle_ui.md`.
- Cambi di aspetto oltre al mockup: icona del tipo al posto di "TYPE/…", segno
  dell'efficacia accanto all'icona; il livello guadagnato è una scheda sola, senza la
  fascetta con l'icona; l'arbitro dell'Arena parla nella box dei messaggi (prima aveva
  un riquadro bianco, e in scuro il cartellone del giudizio era illeggibile).
- **Tolte le tre serie di colori** della box (chiaro, scuro, temi): ne resta una, dal kit.
- Trovato: 8 KB di icone decompresse bastavano a far ripartire il gioco (heap finito).
  Le icone ora sono non compresse in ROM (+8 KB) e le finestre dividono un buffer.
- Guardato in emulatore: messaggio, comandi, mosse, MOVE INFO, scambio di mosse,
  livello e Sì/No nelle otto combinazioni; col tema dell'utente lezione di cattura, Safari,
  Arena con giudizio, doppia con scelta del bersaglio, vista delle mosse Z, evoluzione,
  scambio, schiusa, cattura, ritorno da borsa e squadra.
- Test: `test/battle_panel.c` (8), ognuno visto cadere.
- **La suite intera ha trovato un blocco** che le schermate non avevano mostrato: il livello
  guadagnato dal Pokémon **in campo** fermava la lotta (`Cmd_drawlvlupbox` partiva da uno stato
  tolto con la fascetta); guardato solo con uno in panchina. Corretto, ora l'inizio è uno solo.
- **Fatto trovato, non di questa fase**: START apre MOVE INFO e viene prima del ramo che
  attiva il gimmick (`battle_controller_player.c`): **il giocatore non può accendere mega o
  mosse Z**. Era così anche prima; le mega in Plus sono spente (`megas.md`).

**Handoff per la fase 2 (Opus)**: la palette OBJ delle barre può venire da
`BattlePanel_GetPalette` (pagina sulla 9, non sulla 0). `B_WIN_LEVEL_UP_BANNER` non è più
usata. Il salvataggio dell'utente ha `newBattleUI` = 1: è il caso di prova di GEN 4.

### 5.2 Fase 2, com'è stata fatta (26/12)

- Barre in `src/battle_healthbox.c` (disegno) e `battle_interface.c` (quando). Il
  riquadro è **dipinto via software** sui suoi due sprite: via lo sprite della barra, la sua
  palette, i fogli di GEN 3 e GEN 4 e 4 KB di heap. Trappole: `battle_ui.md`.
- Opzione BATTLE UI tolta; il bit resta (`unusedBattleUI`). `OPTIONS.md` rigenerato.
- Icone dei tipi a destra anche in singola: a sinistra il riquadro tocca lo schermo.
- Il lampo del livello guadagnato colorava una entry che ora è la strisciolina sul bordo:
  passato alla pagina, si vede su tutto il riquadro.
- `battle_sprites.py`, `healthbox_icons.py`: ombre, barra delle Ball, segni e stati.
- **Misurato in doppia con un indicatore Tera** (prima → dopo): comandi 570 → 536 tile e
  6 → 5 palette; scelta della mossa 662 → 628 e 9 → 8; bersaglio 646 → 612 e 8 → 7.
- Guardato: otto combinazioni in singola e doppia, normale e shiny; soprannome di dieci W
  a Lv100; i sei stati; 1 PS; START in doppia (numeri/barre); Ball tenue del TcloneR;
  indicatore a 1, 2 e 3 cifre; barra che scende e sale; livello guadagnato; Wally; Safari.
  Il salvataggio dell'utente (GEN 4) si carica e la lotta è quella nuova.
- **In lotta non c'è un segno per gli alfa**: non c'era nemmeno prima, il cancello lo nominava.
- Test: `test/battle_healthbox.c` (9), visti cadere.

**Handoff per la fase 3 (Opus)**: popup, tab R e MOVE INFO hanno ancora la palette GEN 4
(`GetAbilityPopUpPal`): va sostituita con quella del kit. La barra delle Ball della squadra è già rifatta.

### 5.3 Fase 3, com'è stata fatta (26/12)

- **Popup, tab R, MOVE INFO, barra e Ball della squadra usano la palette dei riquadri**
  (`TAG_HEALTHBOX_PAL`): via la palette GEN 4 e le ricolorazioni dei tab. Il popup è dipinto
  via software come i riquadri. In doppia stanno due per lato senza coprirsi.
- **Tipi**: targhette attaccate al bordo obliquo, con la sua pendenza (richiesta dell'utente
  durante la fase), coi simboli e i colori delle icone del pannello. Una palette invece di
  due; ognuna carica solo le sue 8 tile. Disegno: `type_tags.py`.
- **Pulsante delle gimmick** contro il bordo obliquo del riquadro, posizione calcolata da
  `gHealthboxLayouts`; la targhetta dietro prende il colore del riquadro.
- **VS** (solo lotte col cavo): cartoncini con la pagina del pannello.
- Guardato: otto combinazioni in singola e doppia con due e quattro popup, R tenuto, mega;
  i 18 tipi; Red con sei Pokémon contro una squadra con posto vuoto, esausto e stato. Il VS
  è stato **forzato** in una lotta normale: una lotta col cavo vera non è stata provata.
- Test: 4 in `battle_healthbox.c`, 1 in `battle_panel.c`, 1 in `test/battle/healthbox_palette.c`,
  visti cadere. Il runner senza schermo non crea i popup.
- **Trovato, già così prima**: START apre MOVE INFO prima di arrivare al ramo delle gimmick,
  quindi il giocatore non può accendere mega e mosse Z dal pulsante.

**Handoff per la fase 4 (Opus)**: la lotta è chiusa. L'utente voleva provare qualche lotta
prima del PC: eventuali ritocchi vanno su questi file.

### 5.4 Fase 4, com'è stata fatta (26/12)

- **Tessere e mappe generate** da `pc_tiles.py` (tasti, squadra, scomparti, "Which box?",
  cornice della descrizione): ogni cosa sta dov'era, quindi `GetCursorCoordsByPos` non è
  cambiata. 116 tessere su 166 (il resto del blocco è delle due finestre di BG1).
- **Pannello** in palette del kit: intestazione con modo e `n/30`, disco dietro il Pokémon,
  prima riga sulla banda (il soprannome; in MOVE ITEMS lo strumento). Largo 78 px invece di 72:
  i nomi più lunghi (`FIGHTING TERA SHARD`, 74 px) prima erano tagliati.
- **Finestre**: cornice obliqua e scelte a strisce con ogni FRAME TYPE, come nella Borsa
  (`Menu_HasSlantLook`). Il menu dei segni, che è anche del Pokégear, uguale.
- Il PC **segue DARK UI anche con DEFAULT**; prima no. Sfondi e titolo dei box intatti (D2).
- Guardato, col salvataggio dell'utente: otto combinazioni di pannello, menu, segni, squadra
  e salto; cinque modi; 16 sfondi e box vuoto; ricerca, ordinamento, spostamento, scambio,
  selezione multipla, deposito, presa e consegna di uno strumento, descrizione, riassunto e
  ritorno, uscita da B e da CLOSE BOX.
- Trovati guardando: cornice alla tile 1 = righe su tutto lo schermo in selezione multipla;
  sfondo nero dopo l'effetto di apertura. Tutti e due in `pc_box.md`.
- Test: `test/pokemon_storage.c` (3) e un caso in `text_window.c`, visti cadere.

**Handoff per la fase 5 (Sonnet)**: il Pokégear ha un `InitMonMarkingsMenu` suo
(`pokenav_conditions_gfx.c`): il menu dei segni lì è già obliquo, va guardato in fase 6.

### 5.5 Fase 5, com'è stata fatta (26/12)

- **Barre comuni** (`pokenav_main_menu.c`): intestazione del kit con l'ora e tasti in basso, su BG0
  come prima. Le pagine delle fasi 6-7 hanno già i tasti e la dissolvenza nuovi.
- **Menu**: Pokégear nel disco (ingrandito due volte), pannello obliquo, descrizione in basso. Tolti
  puntini, contorno del dispositivo, luce blu e bagliore; restano entrata, uscita e zoom delle voci.
- **Rubrica**: otto contatti per volta, ritratto subito (prima solo in CHECK), luogo, rivincita, barra
  di scorrimento nel bordo. La striscia della descrizione del mockup non c'è: in HnS i testi di
  quella pagina sono vuoti, lo spazio è andato alle righe.
- **Chiamata** dal menu e sul campo: riquadro obliquo con ogni FRAME TYPE, targhetta compresa.
- Guardato, col salvataggio dell'utente (33 contatti): le otto combinazioni di voci dai flag, Condition
  e Search; rubrica scorsa riga per riga avanti e indietro, a pagine, ai due estremi, e con tutti i
  numeri di Johto e Kanto; chiamata da un interno, da una strada, ricevuta da un allenatore e da
  uno script; un messaggio prima e dopo la chiamata con FRAME 1, 6 e 21 (identico); otto temi.
- Trovati guardando: le caselle vuote di BG2 mostravano la riga 13 della lista (un contatto su
  sedici); il testo della chiamata coperto dal riquadro. Trovati leggendo, vecchi: CHECK offerto a
  certi allenatori senza niente dentro; il ritratto di chi non ne ha letto fuori tabella. In `pokegear.md`.
- **Ritratti** di Elm, mamma e Baoba, chiesti dall'utente dopo aver visto la rubrica (Elm rifatto
  su sua indicazione); Al, Cody e Cara hanno quello della loro classe. Fonti in `pokegear.md`.
- **Review della PR**: il conteggio dei box restava quello di prima dopo Jump, scorrimento con
  un Pokémon in mano, presa e posa (rifatto in mGBA prima e dopo); l'orologio del Pokégear
  leggeva la sua struttura non azzerata nei primi frame (`AllocSubstruct` ora azzera).
- Test: `test/pokenav.c` (9) e una coppia di colori in `ui_kit.c`; i nove visti
  cadere. I nomi degli allenatori sono guardati nella ROM: il runner ha un'altra tabella.

**Handoff per la fase 6 (Sonnet)**: leggere `pokegear.md`. Fiocchi e ricerca usano `pokenav_list.c`: basta
un `drawRowFunc` (vedi `DrawCallRow`). I titoli a sprite (`LoadLeftHeaderGfxForIndex`) servono ancora a
radio, condizione, fiocchi e mappa: quando l'ultimo se ne va si tolgono con le loro grafiche.
`gPokenavOptions_Tilemap` è usata da `pokenav_conditions_gfx.c`. Il menu dei segni è già obliquo.

### 5.6 Fase 6, com'è stata fatta (26/12)

- **Radio**: finestre del kit, ago sulla scala e nome della stazione su una linguetta; tolti
  quadrante a sprite e cornice. Nuovo tasto in basso: `HELPBAR_RADIO`.
- **Condizione**: disco dietro il Pokémon, pentagono e nomi disegnati dal kit; grafico e testo
  nei colori del tema. Tolti fondo e titolo a sprite (che per Cool diceva "BEAUTY").
- **Liste** (risultati della ricerca e fiocchi): pagina comune in `pokenav_mon_page.c`, icona del
  Pokémon scelto nel pannello; nei fiocchi la riga porta anche quanti ne ha.
- **Riepilogo fiocchi**: nome e livello sopra il disco del ritratto, descrizione sotto la griglia.
- Guardato: radio con le stazioni di Johto, frequenze vuote, uscita e rientro; grafico della
  squadra e da ricerca, segni; liste con 15 Pokémon; riepilogo con 1, 7 e 32 fiocchi, zoom,
  cambio di Pokémon; nessun fiocco; le quattro pagine nelle otto combinazioni di tema.
- **Non guardato**: le stazioni di Kanto, Unown alle Rovine ed Evolution.
- Test: `test/pokenav.c` (stazioni, specie nelle liste, testi dei fiocchi), tutti e tre visti
  cadere restringendo lo spazio. Core 403 verdi e 6 attesi; `smoke.py --maps` verde.

**Handoff per la fase 7 (Sonnet)**: restano i titoli a sprite solo per la mappa
(`pokenav_region_map.c`): tolta quella, via `LoadLeftHeaderGfxForIndex` e le sue grafiche.

### 5.7 Fase 7, com'è stata fatta (26/12)

- **Mappe**: intestazione del kit con il luogo sotto il cursore, tasti in basso. Mappa del Volo
  senza cornice né "FLY to where?"; a muro senza riquadro.
- **Diverso dal mockup**: il nome sta nell'intestazione, non in una striscia in basso (coprirebbe
  le caselle selezionabili), e non c'è "R Kanto": in HnS Johto e Kanto sono una mappa sola.
- Tolti i titoli a sprite del Pokégear con le loro grafiche (in `graphics/` restano i file).
- **Bug trovato guardando** (dalla fase 5, mai rilasciato): uscendo dalla mappa l'icona del menu
  diventava bianca o a pezzi. `CreateRegionMapPlayerIcon` non salvava i tag; la struct ora
  azzerata liberava il tag 0. Corretto, con un test visto cadere.
- Guardato: Johto e Johto+Kanto, cursore ai bordi, volo riuscito (Violet City) e annullato,
  mappa a muro, menu dopo mappa e condizione; mappa a muro in quattro temi.
- AREA del Pokédex: codice non toccato, non riguardata.
- Test: `test/pokenav.c` (nomi dei luoghi, icona), visti cadere. Core 405 verdi e 6 attesi;
  `smoke.py --maps` verde.

**Handoff per la fase 8 (Sonnet)**: la Trainer Card si apre dal menu Start e dal Frontier Pass;
carica da sé una palette chiara (`dark_ui.md`). Il kit prende la palette con `UiKit_LoadPalette`.

### 5.8 Fase 8, com'è stata fatta (26/12)

- Le due facce sono disegnate con il kit in una finestra a tutto schermo su BG0 (che
  il giro schiaccia); ritratto e medaglie restano tile di BG3 (`ui_kit.md`).
  Tolti il codice FRLG/RS, mai raggiungibile in HnS, e lo sfondo di BG2.
- Il grado della carta (0-4 stelle) colora il bordo del ritratto e le stelle, con il
  colore delle vecchie palette. Il retro elenca solo le voci non nulle, in alto.
- Visto in mGBA: 1, 8 e 16 medaglie, 0, 1 e 3 stelle, i due sessi, gli 8 temi, valori
  massimi (¥9999999/999999, 999:59, sette W), giro della carta, tasti, ingresso e uscita
  dal Frontier Pass. **Non visti**: 4 stelle (serve il Pokédex di Hoenn completo) e la
  carta del link.
- Test: `test/trainer_card.c`, visti cadere. Core verde, `smoke.py --maps` verde.

**Handoff per la fase 9 (Sonnet)**: prima di scrivere codice, un foglio con i 12
disegni del cartello, da approvare uno per uno (D4); partire da `sign()` e `SIGNS`
in `docs/plans/ui-restyle-2/mockup.py`.

### 5.9 Fase 9, com'è stata fatta (26/12)

- **D4 cambiata dall'utente**: invece di approvare 12 disegni ha sistemato lui i 109
  cartelli, uno per luogo, in un editor (`ui-restyle-2/sign_editor/`; valori in
  `places.json`): sotto il cartello vecchio, sopra la maschera nuova.
- Il cartello vecchio intero è 96x40: 80x24 più la cornice, dove il disegno continua. I
  primi fogli usavano solo l'interno e i Pokémon sembravano tagliati.
- `map_name_popup.c`: `sMapSectionToThemeId` dà il disegno, `sThemeSignArt` la posizione,
  `sPlaceSignArt` i 16 luoghi che ne hanno una propria. I file dei disegni sono invariati.
- Trappole (tile, palette, nome a y -1): `ui_kit.md`.
- **Scostamenti dall'editor**: in `historic` 11 pixel (due colori rari non entrano
  nella palette); il nome della regione ha lo stesso grigio in tutti i temi, perché con
  DARK UI, SILVER e CRYSTAL il colore del mockup non si leggeva.
- Verificato: i 109 cartelli fotografati nella ROM e confrontati pixel per pixel con
  l'editor in quattro temi; gli 8 temi guardati; entrata, uscita, cambio di luogo a
  cartello alzato, pannello della cattura (il cartello torna), menu Start.
- Test: `test/map_name_popup.c`, visti cadere. Core (413) e `smoke.py --maps` verdi.
- I cartelli di Kanto sono ripetitivi (22 su 41 con lo stesso disegno): issue #318.

**Handoff per la fase 11 (Opus)**: revisione unica sull'intero diff da `master`, chiesta
dall'utente al posto di quelle per fase; poi immagini del README e PR di chiusura.

### 5.10 Fase 10, com'è stata fatta (26/12)

- Fatta prima della 9, che aspetta l'approvazione dei cartelli.
- Voltorb Flip: pannello del kit al posto di quello del tabellone, margine sinistro
  dello stesso colore; tabellone, riquadro di uscita (è il FRAME TYPE) e comandi invariati.
- Orologio: titolo e barra dei tasti del kit; il quadrante resta. In visione c'è
  ora scritto anche R = imposta, che esisteva senza etichetta.
- **Posta: lasciata com'è.** La schermata è solo il disegno della lettera, senza
  menu né testi di interfaccia. **La schermata per scrivere la lettera (easy chat)
  non è in questo piano e ha ancora lo stile di prima.**
- Visto in mGBA: partita vinta e persa, note, uscita annullata; orologio impostato,
  guardato, da guardato a imposta, conferma e No, in due temi; lettere con e senza testo.
- Niente test nuovi: cambia solo il disegno, che il runner non raggiunge. Core e
  `smoke.py --maps` verdi.

### 5.11 Fase 11, com'è stata fatta (26/12)

- **Revisione unica** delle fasi 6-10 (le 1-5 erano già riviste nella #316):
  `/code-review` sull'intero diff da `master`, senza rilievi, poi rilettura a mano.
- **Trovato e corretto: il cartello fermava la camminata.** Disegnarlo costava quattro
  frame (quello vecchio due). Ora si disegna a pezzi: nessun frame perso, uno in
  qualche grotta. Misurato contando i frame fra due passi del task.
- **Trovato e corretto: un test della lotta passava per caso**
  (`test/battle_panel.c`): teneva dei `COMPOUND_STRING` creati dentro un ciclo, che
  finiscono a ogni giro. Il pannello era giusto. Trappola: con `TESTS` diversi il
  difetto appariva e spariva; l'ha chiuso un watch sulla memoria in mGBA.
- **Seconda revisione, sulla #317** (`/pr-review`): quattro difetti che la prima non aveva
  visto, corretti con un test ciascuno. Pagina Condition: la Ball del primo Pokémon stava
  dietro l'intestazione. Liste: icona di Frillish e Jellicent femmina coi colori sbagliati,
  e icona accesa per un frame a schermo nero. Scheda in collegamento: il retro diceva
  "Front side", ma B chiude (visto nel codice, non provato in collegamento).
- **Terza revisione, sulla #319** (intero piano, Opus, due revisori): tre difetti nuovi, corretti.
  Scheda allenatore: BG1, che sta sopra, teneva la mappa del campo, e a Ecruteak si vedevano
  pezzi di tetto sul testo. Radio: la mappa dei tile a un indirizzo dispari, e il minuto
  finiva nella prima tessera dell'intestazione. Barre della vita: 2 KB letti oltre un buffer,
  senza effetto a schermo. In più, una scheda in collegamento con 5 stelle leggeva oltre la
  tabella dei colori (difetto di prima).
- Erano sfuggiti perché le foto venivano sempre dalla stessa mappa e alle 12:01. Controprova:
  VRAM riempita di spazzatura prima di aprire 17 schermate e pixel confrontati (resta solo la
  tile 0 di Volo e mappa a muro, vuota in tutte le 187 mappe provate, come in `master`).
- README: rifatte le due immagini di lotta, aggiunte cartello, PC e mappa. FAQ corretta.
- Verificato dopo le correzioni: core (416), `smoke.py --maps`, i 109 cartelli.
- **Non provato**: hardware vero, scambio e lotta in collegamento.
- **Resta fuori**: la schermata per scrivere le lettere (easy chat) e i cartelli di
  Kanto ripetitivi (#318).

## 6. Scartato, e perché

- **GEN 4 accanto allo stile nuovo**, o tutti e tre: scartato dall'utente (D1).
  Ogni correzione alle barre andrebbe provata su più grafiche.
- **Box a tinta unita** nel PC: si perderebbe la personalizzazione (D2).
- **Slot e diploma**: irraggiungibili (§3.6).
- **Evoluzione, Sala d'Onore, schiusa**: resta la scena, il testo segue la
  fase 1 o la cornice 22 (`ui-restyle` §3.4).
- **Parco Lotta, Union Room, Dono Segreto, gare**: grafica propria, come nel primo piano.
