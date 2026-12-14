# Piano: tema dell'interfaccia Oro / Argento / Cristallo

**Stato (13/12): fasi 1-10 fatte (opzione COLOR; dialoghi, targhetta, cornice TYPE 1, Sì/No e menu; FRAME TYPE 21; lotta; menu a striscia, borsa, libro delle missioni; squadra e summary; Pokédex, opzioni, ricorda mosse, DexNav; dialoghi del PC; documenti; chiusura). Resta il merge di `plan/ui-theme` in `master` (merge commit). Branch: `plan/ui-theme`.**

## 1. Cosa si fa

Un'opzione nuova, **COLOR: DEFAULT / GOLD / SILVER / CRYSTAL**, che dà a
tutta l'interfaccia i colori di Oro, Argento e Cristallo in stile
HeartGold/SoulSilver. Si combina con DARK UI (chiaro/scuro) e con BATTLE UI
(Gen 3/Gen 4): 4 × 2 combinazioni di colore, ognuna con le due skin della
lotta. DEFAULT è l'aspetto di oggi, schermata per schermata.

Copre: box dei dialoghi e targhetta del nome, cornice FRAME TYPE 1, Sì/No e
menu, lotta (box, comandi, healthbox, shiny, popup abilità), menu a striscia,
borsa, libro delle missioni, squadra (SwSh e classica), summary, Pokédex,
opzioni, ricorda mosse, DexNav, barattolo. In più una cornice nuova,
**FRAME TYPE 21**, omaggio a Oro/Argento su Game Boy Color, che cambia anche
la box dei dialoghi.

Mockup e varianti scartate: canvas
<https://claude.ai/artifact/PP646wypBcbjaAexPnMvYG> (palette, dialoghi,
lotta, menu, borsa e missioni, squadra, shiny, inventario delle schermate).

## 2. Decisioni prese (utente, 13/12)

| # | Decisione |
| --- | --- |
| D1 | Tre colori, Oro / Argento / Cristallo, ognuno chiaro e scuro (DARK UI resta l'opzione che sceglie fra i due). Più DEFAULT = com'è oggi. |
| D2 | **Il tema sostituisce il colore per genere della borsa** (blu/rosa). Con DEFAULT il genere resta. |
| D3 | Il tema ricolora la **box dei dialoghi sempre** e, fra le 20 cornici della FRAME, **solo il TYPE 1**. TYPE 2-20 restano come oggi. |
| D4 | **FRAME TYPE 21**: doppio filo squadrato (omaggio GBC), colori dal tema; quando è scelto cambia **anche la box dei dialoghi** (eccezione voluta alla D3). |
| D5 | **Shiny**: con Oro la healthbox shiny è **rubino** (le normali sono già dorate); con Argento e Cristallo resta l'oro di oggi. Stellina accanto al nome in tutti i temi. |
| D6 | Comandi di lotta: **classici tematizzati** (riquadro e cursore ▶). I pulsanti colorati stile touch screen sono scartati. |
| D7 | Pokédex HGSS: **segue DARK UI** a runtime (oggi lo decide `HGSS_DARK_MODE` in compilazione) e prende il tema. |
| D8 | PC (cornici e menu, non gli sfondi dei box), Pokégear/Pokénav e mappa del Volo: **ultima fase, opzionale**, si salta se manca spazio in ROM. **Trainer Card esclusa** (il colore dice le stelle). |
| D9 | Targhette del nome **ovunque**: piano separato, [`speaker-names.md`](speaker-names.md). Qui si tematizza solo la grafica della targhetta. |
| D10 | Restano fissi i colori che portano informazione: barre HP ed EXP, tipi, genere, icone, sprite, sfondi dei box. |

## 3. Fatti verificati

### 3.1 Opzione e salvataggio

- `struct ExtraOptions` (`include/global.h:368`, SB3 +96): 3 bit usati, **5
  liberi già azzerati** dal passo 15 (`.claude/rules/save.md`). COLOR prende
  **2 bit**: nessun passo di migrazione. Polarità (CLAUDE.md §4): 0 =
  DEFAULT, prima nella lista.
- `IsDarkUiEnabled()` è in `src/item_menu.c:936` (legge
  `challengeSettings.darkUi`), dichiarata in `include/option_menu.h:9`.
  L'accessore nuovo (`GetUiTheme()`) va accanto; nessuna schermata legge il
  bit da sé.
- DARK UI è `ITEM_GENERAL_DARK_UI` in `src/option_menu.c:584`; salvataggio a
  `:1458`. `docs/plus/OPTIONS.md` è generato (`tools/gen_options_doc.py`, la
  CI lo controlla).
- Un'opzione del titolo va anche in `oak_speech_hns.c` **e** in
  `NewGameInitData` (CLAUDE.md §4): da verificare se le voci GENERAL ci
  passano.
- FRAME: `optionsWindowFrameType:5` (`include/global.h:789`) tiene fino a 32
  valori; `WINDOW_FRAMES_COUNT 20` in `include/text_window.h:4`. TYPE 21 entra
  **senza migrazione**.

### 3.2 Dove si carica oggi il colore (dove s'aggancia il tema)

| Schermata | Punto | Note |
| --- | --- | --- |
| Box dei messaggi, cornici, Sì/No, cartello | `ApplyDarkUi{Text,MessageBox,Signpost,WindowFrame}Palette` (`src/text_window.c:168-192`) | entry e trappole in `.claude/rules/dark_ui.md` |
| Grafica della box dei dialoghi | `gMessageBox_Gfx` (`src/graphics.c:2219`, `graphics/text_window/hns/message_box`), `LoadMessageBoxGfx` (`text_window.c:198`) | **non** è una delle 20 FRAME |
| Targhetta del nome | `sNameBoxDefaultGfx` (`src/field_name_box.c:23`, `graphics/text_window/name_box`) | colori testo `OW_NAME_BOX_FOREGROUND/SHADOW_COLOR` (`include/config/name_box.h`) |
| Lotta: box e comandi | `ApplyDarkBattleUiPalettes` (`src/battle_bg.c:96`, chiamata a `:1117`) | mappa in `.claude/rules/battle_ui.md` |
| Healthbox, barra HP | `sShinyHealthboxPalGen3/Gen4`, `sDark*` (`src/battle_gfx_sfx_util.c:139-331`) | oggi 4 palette per skin; shiny = corpo oro (entry 2-4) |
| Menu a striscia | `sStripBgPal` / `sStripBgPalDark` (`src/strip_start_menu.c:114-115`, caricate a `:340`) | |
| Borsa | `gBagScreen{Male,Female}{,Dark}_Pal` (`src/graphics.c:1828-1831`, caricate in `src/item_menu.c:1001-1015`) | BG pal 0, 2 palette |
| Libro delle missioni | `sQuestBookPalette{,Dark}` (`src/quest_book.c:126-127`, `:390-396`; riquadro immagine `:863-870`) | |
| Squadra SwSh | `ApplyDarkPartyMenuColors` (`src/swsh_party_menu.c:365`, `:1266`) | |
| Squadra classica | `gPartyMenuBg_Pal` (`src/graphics.c:1784`, `graphics/party_menu/hns/bg`) | oggi non scurita |
| Summary | `LoadDarkSummaryPalettes` (`src/pokemon_summary_screen.c:1657`) | |
| Pokédex HGSS | `sPokedexPlusHGSS_*_dark_Pal` (`src/pokedex_plus_hgss.c:241-244`), scelte da `HGSS_DARK_MODE` (`include/config/pokedex_plus_hgss.h:6`, FALSE) | ignora DARK UI |
| Opzioni e sfide | `option_menu_text_custom.gbapal` (`option_menu.c:205`, `challenge_menu.c:310`) | |
| Ricorda mosse, DexNav | `ui_learn_move.gbapal` (`move_relearner.c:213`), `dexnav/gui.gbapal` (`dexnav.c:187`) | |

### 3.3 Entry misurate sulle grafiche (render offline, 13/12)

Ridisegnate fuori dal gioco tile + tilemap + palette vere; con le palette di
oggi il render coincide con `docs/screenshots/bag.png` e `quest_book.png`.

- **Borsa** (`graphics/bag/soulgold/menu.png`, solo BG pal 0): `menu.bin` usa
  le entry 1 (pannelli, 27130 px), 2, 4, 7, 9; `scrolling_bg.bin` usa 10
  (cielo, 37903 px), 3, 6, 8, 2, 1. **La entry 2 è sia la striscia in alto
  sia alcune stelle.** Le entry 13-15 della pal 0 e la pal 1 (lista, testo)
  non sono dello sfondo: vedi `.claude/rules/bag.md`.
- **Libro delle missioni** (`graphics/quest_book/menu.png`): entry 2 carta
  (13753 px), 10 pannello blu (12764), 4 bordo esterno, 5 filo della cornice,
  3 righe, 7/8 margine, 9/11/12 pannello, 1 e 6 riquadro immagine (cambiano a
  runtime). In scuro la 4 è una grande area: va scura, non chiara.
- I colori di partenza di ogni tema (8 ruoli × 3 × 2, già a 15 bit) sono
  nella tavola "Palette" del canvas; le mappe entry → ruolo per borsa e
  missioni sono nello script di render (da rifare nella fase, non copiare
  valori da altri giochi: CLAUDE.md §2).

### 3.4 Trappole già note che il tema eredita

- Entry a due significati: barra HP entry 2 (binario e ball), Gen 4 entry 1
  (contorno e ombra del testo), popup abilità (tre disegni), summary pal 6
  entry 8 (testo e ombra del ♂): `.claude/rules/battle_ui.md`, `dark_ui.md`.
- Una box è la cornice di una palette attorno a una finestra di un'altra:
  il tema va applicato da chi carica **entrambe** le metà (`dark_ui.md`).
- Schermate che usano la pal 15 senza caricarla (negozio, schiusa, mappe):
  devono ricaricare quella del tema.
- `LoadPalette` a schermo nero lo riaccende (`strip_menu.md`).
- Level-up: `RestoreHealthboxPalette(battler)` deve ridare la palette del
  tema, non quella di base (`battle_ui.md`, issue #80).

## 4. Spazio misurato

Da `make hns` su `master` @ `a271c6b4` (13/12), misura di `build.yml`:
**32.034.500 byte su 33.554.432 (95,47 %), 1.519.932 liberi**; prima
dell'avviso del 98 % restano **~849 KB**.

Stima del costo: una palette da 16 colori sono 32 byte. Circa 15 schermate ×
6 varianti (3 temi × 2) × 1-4 palette ≈ 3-12 KB; tile della cornice TYPE 21 e
della box GBC < 2 KB. Margine ampio: anche le fasi opzionali (PC, Pokégear,
mappa: decine di palette ciascuna) stanno nell'ordine delle decine di KB.

Salvataggio: **zero byte** in più (2 bit liberi di `ExtraOptions`; TYPE 21 sta
nei 5 bit della FRAME).

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Fondamenta**: 2 bit `uiTheme` in `ExtraOptions`, accessore `GetUiTheme()` accanto a `IsDarkUiEnabled()`, voce COLOR in GENERAL subito dopo DARK UI (DEFAULT prima), titolo/`oak_speech_hns.c`/`NewGameInitData` se le voci GENERAL ci passano, `OPTIONS.md` rigenerato. Tabella dei colori dei temi (8 ruoli × 3 × 2) in un header nuovo, ancora senza utenti | **Opus 5.5** | `make hns` verde; `.srm` dell'utente: COLOR legge DEFAULT e il gioco è identico a prima (screenshot di dialogo, borsa, lotta confrontati pixel per pixel con `master`); la voce cicla e resta dopo salvataggio e ricarica. **Serve il `.srm`** |
| 2 | **Dialoghi, cornici, menu**: box dei dialoghi, targhetta del nome, cartello, cornice TYPE 1, Sì/No, menu di pausa e debug; generalizzare `ApplyDarkUi*Palette` in funzioni del tema; schermate che ricaricano la pal 15 (negozio, schiusa, mappe) | **Opus 5.5** | `make hns` verde; screenshot dei 6 temi + DEFAULT chiaro/scuro di: dialogo con targhetta (`setspeaker` esistente, es. Violet City), Sì/No, menu START, negozio; TYPE 2-20 identici a DEFAULT con ogni tema (pixel misurati). Non serve il `.srm` (nuova partita + debug) |
| 3 | **FRAME TYPE 21 (GBC)**: tile della cornice a doppio filo e seconda grafica della box dei dialoghi, colori dal tema (con DEFAULT: grigio neutro da derivare); `WINDOW_FRAMES_COUNT` 21; con TYPE 21 `LoadMessageBoxGfx` carica la box GBC | **Sonnet 5.5** | `make hns` verde; FRAME cicla 20 → 21 → 1; dialogo, Sì/No e menu con TYPE 21 in 4 colori × 2; salva con 21, ricarica e lo trova. Non serve il `.srm` |
| 4 | **Lotta**: box messaggio e comandi (`battle_bg.c`), healthbox e barra HP Gen 3/Gen 4 per tema (normale, shiny, scura, shiny scura; shiny **rubino** con Oro), popup abilità e tab R/MOVE INFO, ripristino al level-up | **Opus 5.5** | `make hns` verde; in lotta (debug) screenshot di Gen 3 e Gen 4 × 3 temi × chiaro/scuro, singola e doppia; uno shiny (debug) in ogni tema si distingue dal normale; level-up senza palette sbagliata (8 campioni fra Lv 9 e 10, come #80); render della palette dal dump di VRAM coincide con lo screenshot. Non serve il `.srm` |
| 5 | **Menu a striscia, borsa, libro delle missioni**: palette nuove derivate dalle entry di §3.3 (render offline prima, poi in gioco); con un tema la borsa ignora il genere | **Sonnet 5.5** | `make hns` verde; screenshot dei tre in 3 temi × 2 + DEFAULT maschio e femmina invariati; badge `SEL` e `HM` della borsa leggibili in tutti (`bag.md`); riquadro immagine delle missioni con e senza immagine. Non serve il `.srm` |
| 6 | **Squadra e summary**: SwSh (riquadri, pannello, `palBuffer`), classica (oggi senza scuro: entra anche lo scuro), summary (pal 0-4, 6-8), messaggi della squadra | **Opus 5.5** | `make hns` verde; screenshot delle due squadre e delle pagine del summary in 3 temi × 2; riquadro selezionato e scelto per Switch distinguibili; ♂/♀ e PP leggibili. Non serve il `.srm` |
| 7 | **Pokédex, opzioni, schermate piccole**: Pokédex segue DARK UI a runtime e prende il tema; opzioni e sfide, ricorda mosse, DexNav, barattolo | **Sonnet 5.5** | `make hns` verde; Pokédex (lista, pagina, ricerca) in DEFAULT chiaro e scuro e nei 3 temi; le altre in 3 temi × 2. Non serve il `.srm` |
| 8 | **Opzionale: PC, Pokégear, mappa del Volo** (cornici e menu; non gli sfondi dei box né la Trainer Card). Si salta se dopo la fase 7 la ROM supera il 98 % (oggi 95,47 %, §4) | **Sonnet 5.5** | `make hns` verde e sotto il 98 %; screenshot in 3 temi × 2; gli sfondi dei box identici a DEFAULT |
| 9 | **Documenti**: regola nuova `.claude/rules/ui_theme.md` (mappa del tema, trappole) e rimando da `dark_ui.md`/`battle_ui.md`, CHANGELOG, FAQ, `OPTIONS.md`, screenshot del README, riga in CLAUDE.md §7 | **Haiku 5.5** | testo ricontrollato sul codice (ogni file:riga esiste); CI verde |
| 10 | **Chiusura** (CLAUDE.md §10): `/code-review` medium e `/pr-review` sull'intero diff `plan/ui-theme` → `master`, giro completo in emulatore con il salvataggio dell'utente in tutte le 8 combinazioni, ROM consegnata, merge con merge commit | **Opus 5.5** | CI verde; `.srm` dell'utente carica, ogni schermata del §1 aperta in almeno un tema chiaro e uno scuro; punti aperti chiusi o motivati. **Serve il `.srm`** |

### 5.1 Fase 1, com'è stata fatta (13/12)

- **Salvataggio**: `uiTheme:2` in `struct ExtraOptions` (`include/global.h`,
  bit 3-4 di SB3 +96), `unused` scende a 3 bit. Nessun passo: i bit erano già
  azzerati dal passo 15. Nel `.srm` dell'utente (PLUS.15 dopo Kingdra,
  `saveVersion` 18, tutti e due gli slot) il byte vale `0x03`: COLOR legge 0.
- **Accessori** in un file nuovo, `src/ui_theme.c` + `include/ui_theme.h`,
  non in `item_menu.c` accanto a `IsDarkUiEnabled()` come diceva la tabella:
  stanno con la tabella dei colori che leggono. `GetUiTheme()` restituisce
  l'`enum UiTheme`; `GetUiThemeColors()` restituisce gli 8 colori del tema
  nel modo chiaro/scuro corrente, o **`NULL` con DEFAULT** (la schermata
  tiene la palette di oggi).
- **Tabella** `sUiThemeColors[tema][scuro][ruolo]`: 8 ruoli
  (`UI_COLOR_FRAME_DARK`, `FRAME`, `FRAME_LIGHT`, `BG`, `TEXT`, `SHADOW`,
  `ACCENT`, `SELECT`) × 3 temi × 2, dai valori della tavola "Palette" del
  canvas (hex nel commento accanto a ogni `RGB`). Un ruolo è un significato,
  non una entry: la mappa ruolo → entry si conta sulle grafiche di ogni
  schermata. Senza utenti il linker la scarta: oggi costa 0 byte.
- **Menu**: `ITEM_GENERAL_UI_THEME` subito dopo DARK UI, nome COLOR, scelte
  DEFAULT / GOLD / SILVER / CRYSTAL (DEFAULT prima, è lo zero). Le tre
  scelte affiancate non stanno nei 94 px della colonna (DEFAULT GOLD SILVER
  si sovrapponevano in emulatore): la riga usa `DrawChoices_Many`, solo la
  scelta corrente fra `<` e `>`, come BATTLE MUSIC. Le stringhe sono senza
  designatori perché `tools/gen_options_doc.py` legge liste semplici; due
  `STATIC_ASSERT` sulla lunghezza. `OPTIONS.md` rigenerato.
- **Titolo e nuova partita**: niente da aggiungere. `NewGameInitData`
  ricopia `extraOptions` per intero; `oak_speech_hns.c` azzera e ricopia
  solo `challengeSettings`.
- Spazio: 32.034.964 byte (95,47 %), +464 su `master`.

**Verifica** (ROM della fase e di `master` @ `a271c6b4`, che a
`34f4247b` differisce solo nei documenti; stesso `.srm`, stessi tasti, mGBA
sotto `faketime`):

- borsa, menu dei comandi e menu delle mosse in lotta (debug, Try Battle):
  **0 pixel diversi** su 240×160; dialogo di salvataggio con Sì/No: 107 pixel
  diversi, tutti nell'overworld fra le finestre (fotogramma del Dragonite in
  Surf), nessuno dentro una finestra;
- COLOR cicla avanti (DEFAULT → GOLD → SILVER → CRYSTAL → DEFAULT) e
  indietro, con la descrizione giusta;
- salvato con SILVER: slot nuovo `ExtraOptions` = `0x13` (ARCEUS FORMULAS e
  FAST WEATHER intatti, `uiTheme` 2, bit liberi 0); riavvio e ricarica:
  la riga mostra SILVER.

**Handoff per la fase 2 (Opus 5.5)**

- Il tema si legge **solo** con `GetUiThemeColors()` (o `GetUiTheme()` dove
  serve sapere quale): `NULL` = DEFAULT, nessun ramo nuovo per chi non usa
  il tema. Il modo chiaro/scuro è già dentro: non ri-testare
  `IsDarkUiEnabled()` per scegliere la riga.
- I valori della tabella sono il **punto di partenza** del canvas: se sulla
  box dei dialoghi un ruolo esce male (contrasto testo/ombra, cornice), si
  corregge nella tabella, con il perché nel commento.
- La descrizione dell'opzione dice già "DARK UI picks light or dark": se una
  fase scopre che non è vero per una schermata, va corretta.
- CHANGELOG non toccato: l'opzione oggi non cambia nulla; la voce la scrive
  la fase 9 (o la 2, appena si vede qualcosa).

### 5.2 Fase 2, com'è stata fatta (13/12)

- **Funzioni del tema**: le quattro `ApplyDarkUi*Palette` di `text_window.c`
  sono ora `ApplyUiTheme{Text,MessageBox,Signpost,WindowFrame}Palette`, con
  gli stessi chiamanti (`menu.c`, borsa, squadra, banner della cattura).
  Con un tema mettono i suoi ruoli sulle entry; con DEFAULT fanno quello che
  faceva il tema scuro, riga per riga. Mappa delle entry in
  `.claude/rules/dark_ui.md` §COLOR.
- **Entry contate** sui `.4bpp` (render offline con le `.gbapal` vere):
  - box `hns/message_box`: 13 bordo, 14 corpo, 11 rilievo, 12 fondo;
  - targhetta `name_box`: 15 corpo (non la usa nessun'altra grafica di
    finestra), 13 bordo; il nome è stampato con 1/2 (fondo/testo);
  - cartello: 1 interno, 11 rilievo, 15 contorno;
  - TYPE 1: 1 contorno, 2 linea d'ombra, 3 corpo, 4/5/6 tratti chiari,
    7/8 bordo interno, 14 interno.

  I ruoli sono 8 e le sfumature di TYPE 1 sono di più: 2 e 4-7 sono mescolate
  fra due ruoli (`MixThemeColor`, in ottavi).
- **Scelte fatte qui**:
  - il corpo della targhetta è `ACCENT` (ruggine, blu, viola; chiaro in
    scuro), così il nome stampato con fondo e testo si legge in tutti e 8 i
    casi;
  - il rilievo della box è `FRAME_LIGHT`, come nel mockup;
  - testo 1/2/3 = `BG`/`TEXT`/`SHADOW`; le coppie colorate 4-9 restano
    quelle di oggi in chiaro e quelle dello scuro in scuro.
- **TYPE 2-20**: cambia solo l'interno (entry 14), come col tema scuro. La
  entry 14 compare anche nelle tile del bordo, sul loro lato interno.
- **Negozio, mappe, schiusa**: niente da fare. Ricaricano la pal 15 neutra e
  non chiamano le funzioni del tema, quindi restano DEFAULT come restavano
  chiare. Il menu COMPRA/VENDI, in campo, prende il tema.
- **Review della #189**: i due commenti di `ui_theme.c` corretti; la riga a
  quattro scelte ora decide misurando (`FourChoicesFit`), non dal puntatore.
  TEXT SPEED e RUN TYPE restano affiancate.
- Spazio: 32.035.940 byte (95,47 %), +976 sulla fase 1.

**Verifica** (mGBA, `.srm` dell'utente con COLOR, DARK UI e FRAME scritti nel
file e checksum ricalcolati: `mksav`, modello del checksum provato sul file
originale):

- 8 combinazioni (DEFAULT, Oro, Argento, Cristallo × chiaro/scuro) con
  TYPE 1, ROM strumentata usa-e-getta (`Script 2` del debug =
  `setspeaker` + `msgbox` Sì/No, perché oggi nel gioco la targhetta su pal 15
  non compare mai: i `setspeaker` esistenti sono tutti chiamate del
  Pokégear): targhetta, box, Sì/No, finestra del salvataggio, menu debug.
  Tutto guardato; la targhetta si legge in tutti e 8.
- **DEFAULT invariato**: stessi tasti su questa ROM e su quella della fase 1,
  chiaro e scuro: **0 pixel diversi dentro le finestre** (dialogo del
  salvataggio, `msgbox` dello `Script 4`); le differenze sono nell'overworld.
- **TYPE 2, 11, 20** × 3 temi × chiaro/scuro: **0 pixel cambiati** fra quelli
  coi colori delle entry di cornice (tutte tranne 14), contro DEFAULT nello
  stesso modo.
- Negozio di Blackthorn in Oro chiaro e Cristallo scuro: COMPRA/VENDI
  tematizzato, schermata acquisti identica nei due (DEFAULT).
- Borsa (menu USA/DAI) e squadra SwSh in Oro chiaro e Cristallo scuro: menu
  col tema, nessun anello di colore sbagliato.
- **Non visto in emulatore**: il cartello (codice uguale agli altri, entry
  contate). E il menu START, che è il menu a striscia: non cambia, è della
  fase 5.

**Handoff per la fase 3 (Sonnet 5.5)**

- Per TYPE 21 servono una voce in `sWindowFrames` e una grafica della box
  "GBC". I colori vengono da `ApplyUiThemeWindowFramePalette`: oggi tratta
  solo `optionsWindowFrameType == 0`. TYPE 21 va aggiunto lì, con le sue
  entry contate sulla grafica nuova. Con DEFAULT serve un grigio neutro, ma
  oggi DEFAULT non passa da quella funzione: va deciso dove caricarlo.
- La box GBC: `LoadMessageBoxGfx` carica `gMessageBox_Gfx`. Con TYPE 21
  carica l'altra grafica, che deve usare **le stesse entry** (11-14, 1-3)
  perché `ApplyUiThemeMessageBoxPalette` la colori senza rami nuovi. Se usa
  la 15, ricorda che è il corpo della targhetta.
- Per provare: `mksav` (offset nella sezione 5.2: FRAME = SB2 byte 20, bit
  3-7; DARK UI = SB3 byte 47 bit 2; COLOR = SB3 byte 96 bit 3-4) e lo
  `Script 2` strumentato come sopra (da togliere prima del commit).
- Dopo una chiamata del Pokégear, aprendo subito il menu (mentre la chiamata
  finiva) le cornici del salvataggio avevano tile e palette della finestra
  della chiamata, uguale nella ROM della fase 1: effetto della mia sequenza
  di tasti, non provato come difetto del gioco.
- CHANGELOG: sezione `2.0.6.PLUS.17` aperta (la PLUS.16 è già taggata). Alla
  chiusura del piano ricontrollare il numero.

### 5.3 Fase 3, com'è stata fatta (13/12)

- **Cornice** `graphics/text_window/21.png` (24x24, generata da script, non
  ritoccata a mano): a distanza 0 dal bordo esterno entry 1 (filo), 1 entry 3
  (spazio fra i fili), 2 entry 1, poi 14 (interno, bianco come in tutte le
  altre). Angoli squadrati, nessun pixel trasparente (quindi
  `LoadPileJoinTiles` del cattura-foglietti non ha righe trasparenti da
  riempire). `WINDOW_FRAMES_COUNT` 21, `WINDOW_FRAME_GBC` = indice 20.
- **Box dei dialoghi** `hns/message_box_gbc.png`, stessi 14 tile e stesse
  posizioni di `message_box` (usati 1, 3-7, 9, 10): filo 13, spazio 14,
  filo 13, interno 12. Le entry sono le stesse della box normale, quindi
  `ApplyUiThemeMessageBoxPalette` non ha rami nuovi. `LoadMessageBoxGfx`
  carica questa grafica con TYPE 21 (vale per **tutti** i chiamanti: oak
  speech, borsa, squadra, lotta Arena).
- **Colori**: con un tema `ApplyUiThemeWindowFramePalette` mette `FRAME_DARK`
  sulla 1 e `FRAME` sulla 3; la box prende gli stessi ruoli da 13/14. Con
  DEFAULT, filo `RGB(5, 6, 6)` (contorno di TYPE 1, entry 1) e spazio
  `RGB(16, 16, 16)` (punto medio fra quel contorno e il bordo interno di
  TYPE 1, `RGB(27, 26, 27)`: grigio neutro); stesso valore in `21.gbapal` e,
  per la box, scritto da `LoadMessageBoxGfx` (il `.gbapal` della box è uno
  solo, condiviso). Nei temi scuri `FRAME_DARK` è quasi il fondo: il filo
  esterno si perde e il doppio filo si legge come linea colorata con ombra.
- **Non cambiato**: targhetta del nome (resta arrotondata, entry 13/15), lotta
  (la box della lotta non passa da `LoadMessageBoxGfx` salvo l'arbitro
  dell'Arena).
- Spazio: la ROM resta 32 MB; i dati nuovi sono 288 + 448 byte più due
  palette (`21.gbapal` 32 byte).

**Verifica** (mGBA, nuova partita, ROM `make hns` pulita, niente `.srm` dell'utente):

- Opzioni: FRAME cicla 1 → 21 (Sinistra dal 1); la cornice dell'anteprima è a
  doppio filo; salvato con 21, Continue la ritrova (menu del titolo con la
  cornice nuova).
- TYPE 21 × (DEFAULT chiaro e scuro, Oro, Argento, Cristallo × chiaro/scuro):
  finestra del salvataggio, Sì/No e box dei dialoghi (salvataggio, `Script 4`
  del debug) guardati; DEFAULT chiaro anche con il dialogo dell'intro.
- Misurato sullo schermo (Sì/No, Cristallo scuro): filo quasi nero, spazio
  azzurro, filo quasi nero, interno scuro.
- **Non visto**: TYPE 2-20 non ricontrollati in questa fase (il solo ramo che
  li tocca è `optionsWindowFrameType == 20`); box GBC in lotta Arena e nella
  borsa/squadra; targhetta del nome sopra la box GBC.

**Handoff per la fase 4 (Opus 5.5)**

- La lotta non usa la box GBC (carica `gBattleTextboxPalette` suo). Con TYPE
  21 la finestra di menu della lotta usa la cornice 21 (palette 1 della
  lotta, `LoadBattleMenuWindowGfx`): da guardare con la lotta tematizzata.
- Il frame 21 ha solo le entry 1, 3 e 14: nessun'altra va caricata.
- La targhetta arrotondata sopra una box squadrata non è stata provata: se
  stona, serve una `name_box_gbc` e la scelta in `GetNameboxGraphics`
  (`field_name_box.c:119`).
- Per provare senza `.srm`: opzioni del titolo → FRAME/COLOR/DARK UI, poi
  nuova partita (le scelte restano), `R+START` → `Scripts` → `Script 4`
  per la box, `START` nel menu a striscia per salvataggio e Sì/No.

### 5.4 Fase 4, com'è stata fatta (13/12)

- **Aiuto comune** in `ui_theme.c`: `struct UiThemeEntry` (entry, ruolo, ruolo
  di mescola, ottavi), `ApplyUiThemeEntries` e `MixUiThemeColor` (era
  `MixThemeColor`, statica in `text_window.c`). Ogni schermata elenca le sue
  entry → ruoli; il tema si applica **sopra la palette del modo** (chiaro o
  scuro di oggi), quindi nessuna finestra cambia le entry che usa.
- **Sfondo della lotta** (`battle_bg.c`, `ApplyUiThemeBattlePalettes`, da
  `LoadBattleMenuWindowGfx`): box dei messaggi pal 0 (15 fondo, 13 bordo, 9
  contorno, 10 anello interno, 11/12/14 angoli, testo 1 e ombra 6, contati su
  `hns/textbox.4bpp` + `textbox_map.bin`); cornice pal 1 con
  `ApplyUiThemeWindowFramePalette`; testo dei comandi pal 5, solo le tre
  entry del modo (14/13/15 in chiaro, 8/14/13 in scuro). Il cursore ▶ con un
  tema viene dalla pal 13 anche in chiaro (`UseBattleCommandCursorPal`, nei
  tre punti che lo disegnano): la entry 1 della pal 0 ora è il testo.
- **Healthbox** (`battle_gfx_sfx_util.c`): buffer EWRAM ricostruiti in
  `GetHealthBoxHealthBarPalettes`, quindi validi anche per
  `RestoreHealthboxPalette` (level-up). Entry contate sui `.4bpp`: Gen 3 1
  testo, 2 corpo, 3 anello/ombra, 4 dettagli, 5/8 angoli, 6 bordo spesso e
  coda, 7 contorno; Gen 4 1 contorno (e testo in chiaro), 2/3 corpo, 4 linea,
  6 riflesso (e testo in scuro). Corpo chiaro = metà fra `BG` e `SELECT`
  (la "tinta" del mockup). La barra HP non cambia (D10).
- **Shiny**: con Oro rubino (`sRubyShinyColors`, valori del mockup "Shiny",
  scuro con un corpo vinaccia saturo, non quasi nero: #146); Argento e
  Cristallo tengono lo shiny di oggi. La stellina c'era già in entrambe le
  skin.
- **Popup abilità e tab** (`GetAbilityPopUpPal`, `battle_interface.c`):
  popup 1/2/4/5/6/7/9; tab Gen 3 12-15, Gen 4 8/12/13/14 (contati su
  `ability_pop_up.4bpp`, `move_info_window_*`, `last_used_ball_*`). In scuro
  la 4 resta scura: è il fondo della R del tab.
- **Trovato in emulatore**: la entry 6 della Gen 3 è anche **tutta l'ombra
  sotto l'avversario**; con `FRAME` pieno l'ombra diventava chiara (azzurra in
  Cristallo). Ora è `FRAME_DARK`→`FRAME` 3/8, scura come il verde-grigio di
  oggi.
- **`SuspendUiTheme` tolta**: la descrizione della mossa ora ha cornice e
  fondo dal tema (pal 5 tematizzata).
- Spazio: 32.038.212 byte (95,48 %), +832 sulla fase 3. Mappa e trappole in
  `.claude/rules/battle_ui.md` §COLOR.

**Verifica** (mGBA, nuova partita salvata una volta; COLOR, DARK UI e BATTLE
UI scritti in RAM via GDB dopo il caricamento, SB3 byte 96 bit 3-4, 47 bit 2,
**17 bit 5**; debug → Trainers → MITCH (id 3) → Try Battle):

- 12 combinazioni (Gen 3/Gen 4 × Oro, Argento, Cristallo × chiaro/scuro),
  menu azione e menu mosse, guardate tutte; in ognuna la box shiny (Bulbasaur
  del debug) si distingue da quella normale dell'avversario. Doppia (2 contro
  1) in Argento chiaro Gen 3, Cristallo scuro Gen 4, Oro chiaro Gen 4: box
  shiny e normale affiancate, distinguibili.
- **DEFAULT invariato**: ROM di base (`plan/ui-theme` @ `b0b8321f`, ricompilata
  identica) e ROM della fase, stessi tasti: **0 pixel diversi** su 8
  schermate intere (Gen 3/Gen 4 × chiaro/scuro × menu azione/mosse).
- **Level-up** (Oro chiaro Gen 3, Bulbasaur shiny Lv 9 → 13, PS e Velocità di
  Electrode messi a 1 via GDB): 50 fotogrammi fra il KO e la finestra delle
  statistiche, **0** col corpo normale del tema o con lo shiny di DEFAULT,
  tutti rubino. La finestra delle statistiche prende il tema.
- **Palette in memoria**: dump della palette OBJ (GDB): le entry 1-8 della box
  shiny sono esattamente i valori calcolati dal rubino chiaro; i colori della
  box sullo schermo sono quelli.
- Descrizione della mossa (START) e popup di Prepotenza (Gyarados del debug
  che entra in campo) in Cristallo scuro Gen 3 e Oro chiaro Gen 4: leggibili,
  cornice e fondo uguali.

**Handoff per la fase 5 (Sonnet 5.5)**

- Per una schermata nuova: una lista `UiThemeEntry` per le entry contate e
  `ApplyUiThemeEntries` sulla palette del modo (esempi: `battle_bg.c`,
  `GetAbilityPopUpPal`). Se la palette è `const` e passa da una
  `SpritePalette`, un buffer EWRAM come in `battle_gfx_sfx_util.c`.
- Il corpo chiaro "tinta" del mockup non è un ruolo: `UI_THEME_MIX(i, BG,
  SELECT, 4)`.
- Prima di tematizzare una entry, cerca **ogni sprite** che usa la stessa
  palette (l'ombra dell'avversario stava sulla palette della healthbox):
  guardare la schermata intera, non solo la finestra.
- Per provare in fretta senza menu: `setopt.py` della sezione (GDB, byte di
  SB3 sopra) dopo il caricamento della partita; l'indirizzo di `gSaveblock3`
  cambia a ogni build (`nm`).

### 5.5 Fase 5, com'è stata fatta (13/12)

- **Menu a striscia** (`strip_start_menu.c`, `StripMenu_LoadBg`): palette del
  modo copiata in un buffer locale, poi `ApplyUiThemeEntries`. Entry contate
  su `tiles.png` + `map.bin` (30x20 visibili): 10 barra e base (3972 px) =
  `FRAME_DARK`; 11 linguetta del nome = `FRAME_DARK`→`FRAME` 2/8; 12/13 fascia
  (4537/2128) = `FRAME` verso `FRAME_DARK` 4/8 e 2/8; 14 bordo della linguetta
  dell'orologio (210) = `FRAME`; 15 linguetta dell'orologio (1480) = `SELECT`
  (il testo dell'orologio già si inverte con DARK UI, come `SELECT`). 1-9
  restano (testo/stati). La fascia tira verso `FRAME_DARK` perché nei temi
  scuri è quasi nero: così la fascia è più scura anche lì.
- **Borsa** (`item_menu.c`, `LoadBagThemePalette`): con un tema la pal 0 parte
  dalla palette **maschile** del modo (il genere non conta, D2) e riceve le
  entry di sfondo contate su `menu.png` + `menu.bin`/`scrolling_bg.bin`: 1
  pannelli (27311 px) = `BG`; 2 linee della striscia e stelle chiare =
  `FRAME_LIGHT`; 4 bordi dei pannelli = `FRAME`; 7 bordo interno del riquadro
  tondo e 9 contorni (1305) = `FRAME_DARK` (7 mescolata 2/8); 10 cielo (37901)
  = `FRAME_DARK`; 3/6/8 stelle spente = `FRAME_DARK` verso `FRAME` 5/8, 3/8,
  2/8. Pal 1 (lista, testo, badge) **non si tocca**: 11-15 restano. Gli
  indicatori di tasca del tema scuro (pal 10/11) restano come sono: usano le
  entry 1 e 9, la 0 è trasparente (review della #195: una prima versione
  scriveva la entry 0, senza effetto).
- **Libro delle missioni** (`quest_book.c`): la palette caricata sta ora in
  `sBookPalette` (EWRAM), che usa anche `SetPictureBoxVisible`, altrimenti
  senza immagine il riquadro riprendeva il colore del tema sbagliato. Entry
  contate su `menu.png`: 2 carta (13753 px) = `SELECT`; 3 righe = `SHADOW`; 4
  fascia attorno (3918) = `SELECT`→`FRAME` 3/8; 5 filo e 6 bordo del riquadro =
  `FRAME`; 7/8 margine = `FRAME_DARK`→`FRAME` 3/8 e `FRAME_DARK`; 9-12
  pannello del piè di pagina da `FRAME_DARK`→`FRAME` 5/8 a 1/8 (10 è il
  pannello, 12764 px; il testo è bianco, quindi resta scuro). **La entry 1
  (fondo dell'immagine) non si tema**: le immagini sono disegnate su fondo
  chiaro (anche `menu_dark.pal` la tiene chiara).
- Spazio: 32.038.468 byte (95,48 %), +256 sulla fase 4.

**Verifica** (mGBA, nuova partita con COLOR da titolo, poi COLOR e DARK UI
scritti in RAM via GDB, SB3 byte 96 bit 3-4 e 47 bit 2; `.srm` non usato):

- 3 temi × chiaro/scuro: strip, borsa e libro guardati uno per uno (6 fogli
  di 3). Letti: testo bianco del piè di pagina, testo di lista, carta,
  "ITEMS", orologio, freccia arancione; nulla di illeggibile.
- **DEFAULT invariato**: ROM di base (stessa fase senza le modifiche,
  ricompilata dal `git stash`) e ROM della fase, stessi tasti, chiaro e
  scuro: **0 pixel diversi** nella fascia (strip, sotto l'orologio), nella
  borsa e nel libro; l'unica differenza (52 px a (221-235, 72-82)) è la
  freccia arancione animata del libro. **Non provata** la borsa DEFAULT
  femminile: il suo ramo di codice è invariato (`else if` identico a prima).
- Con un tema: TM e HM nella borsa (Crystal scuro, Oro chiaro, Argento
  chiaro, Oro scuro): il badge `HM` (viola, entry fisse) e il testo si
  leggono; il badge `SEL` non è stato aperto (pal 1, non toccata).
- Libro: con un'immagine (riquadro chiaro, Oro) e senza (riquadro che si
  fonde col piè di pagina, Oro chiaro e Crystal scuro).

**Handoff per la fase 6 (Opus 5.5)**

- Aiuti pronti: `UiThemeEntry`/`ApplyUiThemeEntries` (`ui_theme.c`), buffer
  locale se la palette è `const`. Per la squadra classica la palette è
  `gPartyMenuBg_Pal` (nessuna versione scura oggi: per lo scuro serve prima
  una base, come il libro).
- **Una opzione cambiata in RAM dopo l'apertura non cambia lo schermo**: il
  menu a striscia aperto prima di `setopt` teneva i colori di prima (non è un
  difetto: carica a ogni apertura). Chiudi e riapri.
- Per provare in fretta: `start.sh` (restart con `mgba -g` + demone GDB
  `gdbd.py` + `ram.py`/`setopt.sh` per i byte di SB3, indirizzo da `nm`
  `gSaveblock3`; sono nella scratchpad della sessione, non nel repo). Item
  da debug: R+START → Give X → Give item, id decimale (TM01 582, HM01 682);
  nel campo id Destra/Sinistra cambia il passo, e il passo successivo chiede
  la quantità.
- Non visti, aggiunti sotto in "Da provare alla chiusura".

### 5.6 Fase 6, com'è stata fatta (13/12)

- **Aiuto nuovo** in `ui_theme.c`: `ApplyUiThemeToLoadedBgPalette(pal, ...)`
  rilegge una palette BG già caricata da `gPlttBufferUnfaded`, applica la
  lista e la ricarica: per le schermate che correggono la palette caricata
  (squadra, summary) invece di caricarne una intera.
- **Regola delle superfici con testo**: il tema non tocca le entry del testo,
  che seguono il modo; quindi dove c'è testo la superficie resta chiara in
  chiaro e scura in scuro (`BG`, `SELECT`, mescolati verso `FRAME`). Dove i due
  modi vogliono ruoli diversi la lista è doppia `[dark]` (riquadro
  selezionato della SwSh, pagine e barra del summary).
- **Squadra SwSh** (`ApplyUiThemePartyMenuColors`, dopo lo scuro). Contate su
  `tiles.png` + `tiles.bin` e `slot.bin` (rimappato da
  `RemapPartyMenuTile_SwSh`, tile 10-22 → 0x40-0x4C), render a falsi colori:
  pal 0 entry 4/5 strisce, 6/8/10 bordo, 9 orlo esterno, 1 pannello destro, 2
  emblema, 3/7 fasce sotto specie e "Held Item" (testo bianco: restano
  medio-scure), 11 contorno di quei due riquadri. Il riquadro usa solo 1
  fondo, 3 fascia bassa (**anche ombra** del glifo 2) e 12 contorno (pal 3,
  copiata poi sulle 4-8 da `PartyPaletteBufferCopy`). Non selezionato: fondo
  `FRAME_DARK`→`FRAME` 2/8, fascia `FRAME_DARK` (che è anche il glifo del
  selezionato in chiaro); selezionato: `BG` con fascia `SELECT` in chiaro,
  `SELECT`→`FRAME` 3/8 in scuro. Pal 10 (Fusione, Soft-Boiled) tinta di
  `ACCENT`. Esausto e compagno di lotta multipla restano.
- **Squadra classica** (`ApplyPartyMenuBgColors`, `party_menu.c`, solo
  `IS_HNS`). Lo **scuro non c'era**: ora la pal 1 dello sfondo (3 cornice, 4/5
  strisce) va scura, i riquadri azzurri restano come in chiaro. Col tema:
  sfondo come la SwSh, riquadri (contati su `slot_main.bin`,
  `slot_wide.bin`, `slot_wide_empty.bin`: 1 contorno, 7/8 filo interno, 5
  fondo, 4 fascia, 6 fascia scura; 2/3 testo e barra) in `FRAME` medio-scuro
  sotto il glifo bianco, selezionato più chiaro col bordo `ACCENT` (era
  arancione). Scelto per Switch (verde), compagno (giallo) ed esausto restano.
- **Summary** (`LoadUiThemeSummaryPalettes`): le entry dello scuro, pal 0-3 5
  pannello, 12 pannello colorato, 13 bordo, 14/15 cornice e fondo; ritratto
  3/4; barra pal 4 3/6/7/8/9. Le testate (1, 2, 6-11) tengono il colore della
  pagina. Testo (pal 6/7) e PP (pal 8) non si toccano.
- **Nella SwSh lo Switch non ha un colore**: `GetPartyBoxPaletteFlags` dà al
  Pokémon scelto `PARTY_PAL_SELECTED`, come al cursore, anche in DEFAULT
  (palette della finestra letta in RAM: identica a quella del selezionato).
  Si distinguono per la freccia, come prima: non è del tema.
- Spazio: 32.039.348 byte (95,48 %), +880 sulla fase 5.

**Verifica** (mGBA, nuova partita con 5 Pokémon dal debug, salvata; COLOR,
DARK UI e PARTY MENU scritti in RAM via GDB: SB3 byte 96 bit 3-4, byte 47 bit
2 e bit 0-1; uno script fa squadra, Switch e le 4 pagine del summary):

- 3 temi × chiaro/scuro × SwSh/classica: 12 fogli guardati; testo dei
  riquadri, del pannello e del summary leggibile in tutti (nome nel summary
  di Cristallo chiaro misurato: sta su `SELECT` #CEF7FF). Selezionato e non
  selezionato distinguibili in tutti, anche in Oro scuro.
- **DEFAULT invariato**: ROM di base (`plan/ui-theme` @ `72beb855`) e ROM
  della fase, stessi tasti: summary **0 pixel diversi** in chiaro e scuro con
  tutte e due le squadre; SwSh scura 0; SwSh chiara e classica chiara ~800
  pixel, tutti sulle icone animate dei Pokémon (maschera guardata). Classica
  scura diversa per intero: è la base scura nuova, voluta.

**Review della #196** (code-review medium + `/pr-review`), corretto:
ritratto dello **shiny** nel summary (pal 5, entry 3/4 contate su
`page_info.bin`) restava chiaro in scuro (anche in DEFAULT, preesistente) e
fuori dal tema; **esausto selezionato** nella SwSh scura con un tema: glifo
`FRAME_DARK` su fascia `SELECT` scura, illeggibile (ora l'id 115 si tema
solo in chiaro). Visti in Cristallo scuro, DEFAULT scuro, Oro chiaro con
`shinyModifier` acceso via GDB e PS a 0. Scartate: riquadro vuoto della
SwSh (tile 0 trasparente, nulla da tematizzare), entry 15 della classica
scura (contorno voluto).

**Handoff per la fase 7 (Sonnet 5.5)**

- `ApplyUiThemeToLoadedBgPalette` per le schermate che caricano la palette e
  poi la correggono (opzioni, ricorda mosse, DexNav): niente buffer da
  dichiarare.
- Se una superficie porta testo, conta prima chi la stampa e con che coppia:
  il ruolo segue il modo solo per `BG`, `SELECT`, `TEXT`, `SHADOW`; `FRAME*`
  non cambiano di luminosità fra chiaro e scuro.
- Messaggi della squadra SwSh in chiaro (sprite `sSpritePal_MessageWindow`)
  non toccati: vedi sotto.

### 5.7 Fase 7, com'è stata fatta (13/12)

- **Pokédex HGSS** (`pokedex_plus_hgss.c`). `HGSS_DARK_MODE` non è più una
  costante di compilazione: `#define HGSS_DARK_MODE IsDarkUiEnabled()` nel `.c`
  (la riga è stata tolta da `config/pokedex_plus_hgss.h`), così gli indici
  `[HGSS_DARK_MODE]` restano validi. Con DEFAULT lo scuro è quello che il
  codice già aveva (testata e tasti da rosso a grigio, **corpo chiaro**):
  non è un vero scuro, è la palette di upstream. Col tema (`ApplyDexTheme…`):
  entry contate dipingendo una entry alla volta di magenta (pal 0; gli sprite
  dell'interfaccia usano lo stesso schema): 1 fondo di finestre/pagina e
  lettere bianche dei badge, 3 riga selezionata **e ombra del testo**, 2-5
  rampa del pannello del ritratto (4 anche reticolo), 7/8/9 badge, tasti e
  contorno, 6/10 rilievo, **15 testo** (`TEXT_DYNAMIC_COLOR_6`, 0xF: non 14),
  11/12/13 restano (icone Ball). Le pagine INFO/STATS/EVO prendono il tema
  dalla stessa pal 0 senza altro. Barre delle statistiche
  (`sStatBarPalette`): solo traccia (1), etichetta (14) e ombra (15) col tema,
  i riempimenti no (D10). Menu di ricerca (`palette_search_menu`, 4 pal
  proprie): 1 testo **e** contorno dei riquadri, 2 reticolo, 3/4 fondo, 10/11
  linguette, 15 testo; le righe grigie (pal 2/3) mescolate verso `SELECT`.
- **Opzioni e sfide** (`ApplyUiThemeOptionMenuPalettes`, `ui_theme.c`, chiamata
  dopo il caricamento della pal 1): sfondo = entry 0 di `sBgPal`, testo pal 1
  (1 fondo, 2/3 testo e ombra, 4 spento, 5/6 nomi, 7/8 valore scelto, 13/14
  valore scelto spento, 15 barra), cornice utente pal 7. **La barra in alto
  stampa con le entry 9/10 (verdi, non usate da nessuna riga) quando c'è un
  tema**: l'entry 1 non può essere insieme il fondo delle finestre e il
  testo della barra se il fondo è scuro. Le righe grigie sono il fondo
  scurito da `BLDCNT` della schermata: seguono `BG`. **I glifi dei tasti L/R/B
  sono pallini pieni di entry 1** (fondo finestra): in scuro la barra non può
  essere buia quanto il fondo, o i tasti spariscono (visto e corretto dopo
  la prima consegna: barra `FRAME`→`FRAME_DARK` 3/8).
- **Ricorda mosse** (`InitMoveRelearnerWindows`, `menu_specialized.c`): solo
  cornice (pal 14) e testo (pal 15) dal tema; sfondo nero e sprite (cuori,
  frecce) restano. Con DEFAULT, anche scuro, com'era.
- **DexNav** (`ApplyDexNavGuiTheme`, `dexnav.c`): solo sfondo a strisce (4/5),
  barre rosse (2) e riquadro HIDDEN (9/15); acqua, erba, SEARCH e pannelli
  bianchi restano (portano informazione, il testo vi è stampato in nero).
- **Review della #199**: l'anteprima delle cornici nelle opzioni ricaricava la
  pal 7 grezza (cornice TYPE 1 senza tema dopo un ciclo: provato prima/dopo,
  `ApplyUiThemeWindowFramePaletteForType`); la pagina della cattura ricaricava
  ogni fotogramma la palette di upstream in pal 3 (ora dalla pal 0 col tema);
  le frecce del verso (CRY) col tema scuro usano ruoli del tema (non viste).
- **Barattolo**: nessuna schermata sua (finestre e messaggi standard, già
  tematizzati), niente da fare.
- Spazio: 32.041.028 byte (95,49 %), +1.680 sulla fase 6.

**Verifica** (mGBA, banco di prova usa-e-getta `src/zz_harness.c` non
committato: dal `.gba` salta alla schermata voluta con tema, DARK UI e FRAME
scritti nei byte di una tabella in ROM, **senza ricompilare** per ogni caso):

- Pokédex: lista in Oro/Argento/Cristallo × chiaro/scuro (6 fogli), pagine
  INFO e STATS in Cristallo chiaro, Oro scuro e DEFAULT, ricerca in Oro e
  Cristallo × 2; testo e ombra leggibili in tutti, riga selezionata distinta.
- **DEFAULT invariato**: ROM di base e ROM della fase, stessi tasti: Pokédex
  info, stats, ricerca, opzioni, sfide **0 pixel diversi**; lista 368, tutti
  nella freccia animata in basso a sinistra.
- Opzioni (3 temi × 2) e sfide (Oro chiaro, Cristallo scuro) guardate.
- Ricorda mosse: finestre e cornice col tema in 4 casi (DEFAULT, Oro chiaro e
  scuro, Cristallo scuro); la scena era a pezzi (VRAM non pulita dal banco di
  prova): il colore è verificato, **la schermata intera no**.
- DexNav: **solo render offline** (`gui_tiles.4bpp` + `gui_tilemap.bin` +
  la lista del tema, 4 combinazioni). Non aperta in emulatore.

**Trappola del banco di prova**: `make … | grep " error "` non vede
`error:`: un errore di compilazione lasciava la ROM vecchia e le schermate
nuove sembravano "nere". Filtrare con `grep -E "error|ROM:"`.

**Handoff per la fase 8 (Sonnet 5.5, opzionale)**

- La ROM sta al 95,49 %: c'è spazio per la fase 8 (soglia 98 %).
- Pokédex: DEFAULT scuro = palette di upstream (corpo chiaro). Se si vuole un
  vero scuro anche per DEFAULT servono i ruoli del tema neutri: non fatto.
- Non visti (vedi "Da provare"): pagina EVO/FORMS/CRY/SIZE e AREA del
  Pokédex, risultati di ricerca, pagina "nuova voce" (`LoadPokedexBgPalette`
  fa girare la stessa lista), DexNav, ricorda mosse completo.

### 5.8 Fase 8, com'è stata fatta (13/12)

**Ridotta dall'utente**: niente Pokégear né mappa del Volo, del PC solo i
dialoghi. Gli sfondi dei box non si toccano (D8/D10).

- **PC da campo** (`player_pc.c`, menu, deposito oggetti, messaggi): già
  tematizzato dalla fase 2, passa da `LoadMessageBoxAndBorderGfx`. Niente da fare.
- **Schermata dei box** (`pokemon_storage_system.c`): `ApplyStorageUiThemeText`
  (pal 15, dopo `sTextWindows_Pal`) e `ApplyStorageUiThemeFrame` (pal 13 e 14,
  dopo i due `LoadUserWindowBorderGfx`). **Con DEFAULT non fanno nulla**, anche
  con DARK UI. Il pannello del nome stampa sulla pal 15: segue il tema, non si
  può separare senza spostare palette. Dettagli in `pc_box.md`.
- Spazio: 32.041.284 byte (95,49 %), +256 sulla fase 7.

**Verifica** (mGBA, banco di prova usa-e-getta non committato: dal `.gba` apre
la schermata dei box con tema, DARK UI e FRAME scritti in byte della ROM,
senza ricompilare). Trappola: `const u8` letto dal codice viene ripiegato dal
compilatore al suo valore di partenza, la patch dei byte non arriva; serve
`const volatile`.
- Menu contestuale e messaggio in Oro chiaro, Cristallo scuro; RELEASE con
  Sì/No in Argento chiaro, Oro scuro; Cristallo chiaro con **FRAME TYPE 2**
  (cornice sua, solo l'interno col tema, D3). Tutto leggibile, cursore ▶ visibile.
- **DEFAULT**: chiaro e con DARK UI, menu e messaggio, **0 pixel diversi**.
- Non visti: tema con TYPE 21 nel PC, MOVE ITEMS, ricerca/ordina (la scintilla
  usa le entry 4-5 di pal 15), Argento scuro, Cristallo chiaro con TYPE 1.

**Handoff per la fase 9 (Haiku 5.5)**: documenti. La regola nuova
`ui_theme.md` deve riassumere le sezioni 5.1-5.8 (mappa schermata → funzione →
ruoli, trappole già scritte nelle regole di area: rimandare, non copiare).

### 5.9 Fase 9, com'è stata fatta (13/12)

- Regola nuova `.claude/rules/ui_theme.md` (3,7 KB): accessori, tabella dei
  ruoli, mappa schermata → funzione → regola d'area, trappole. Ogni
  `file:riga` è stato riletto sul codice. Rimandi da `dark_ui.md` e
  `battle_ui.md`; riga in CLAUDE.md §7 e nota in §5; `dark_ui.md` corretto
  (il PC non resta più "tutto chiaro": i suoi dialoghi seguono COLOR).
- FAQ: sezione "Interface colors" (3 domande). `OPTIONS.md`: già in pari col
  generatore (nessuna differenza). CHANGELOG: voce COLOR aggiornata con il PC
  e con Pokégear/Volo esclusi.
- **Non fatto**: gli screenshot del README (servono le 8 combinazioni dal
  gioco; li prende la fase 10 con il giro in emulatore).

**Handoff per la fase 10 (Opus 5.5)**: serve il `.srm`. Spuntare "Da provare
alla chiusura" qui sotto; `/code-review` medium e `/pr-review` su
`plan/ui-theme` → `master`; controllare il numero della sezione CHANGELOG
(`2.0.6.PLUS.17`, ultimo tag `v2.0.6.PLUS.16` al 13/12).

### 5.10 Fase 10, com'è stata fatta (13/12)

**Review** (`/code-review` medium sull'intero diff `master...plan/ui-theme`, più
i controlli di `/pr-review`): `#if`/`#endif` bilanciati, niente `assertf`,
`volatile` o interruttori di prova, `uiTheme` nei bit liberi con zero =
DEFAULT, CHANGELOG `2.0.6.PLUS.17` giusto. Quattro rilievi, tutti tenuti:
- **Anteprima di FRAME nelle opzioni** (`option_menu.c:1395`): con DEFAULT +
  DARK UI scuriva l'interno della cornice, che all'apertura resta chiaro.
  Ora chiama il tema solo se `GetUiThemeColors() != NULL`, come
  `ApplyUiThemeOptionMenuPalettes`. Caso che fallisce senza la modifica:
  ROM usa-e-getta con `if (TRUE)`, salvataggio dell'utente (DEFAULT scuro),
  TYPE 2 → banda scura dentro la cornice; con la modifica resta chiara e il
  ritorno a TYPE 1 dà 0 pixel diversi.
- **Freccia del Pokédex** (`TryLoadDarkModeArrowPalette`): `u32` passati a
  `LoadPalette` con `sizeof` scrivevano anche la entry dopo. Era codice
  morto finché `HGSS_DARK_MODE` era FALSE; ora è vivo, quindi `u16`.
- `ui_theme.md`: eccezioni volute a "DEFAULT = gioco di prima" (Pokédex D7,
  squadra CLASSIC) e targhetta con TYPE 21 (grigi GBC anche in DEFAULT).

**Trovato in emulatore**, fuori dalla review: con un tema le lettere "VU"
della pagina CRY del Pokédex erano **magenta** (255,0,255) invece che nere.
Misura: sono pixel trasparenti che mostrano lo sfondo (pal 0 entry 0);
`LoadPokedexBgPalette` carica da 1, e `ApplyUiThemeToLoadedBgPalette`
riscriveva tutta la palette dal buffer, dove la 0 è il magenta del file.
Ora scrive 1-15 (nessuna tabella tematizza la 0). Verificato: Oro chiaro,
"VU" nero come in DEFAULT; squadra SwSh e summary in Oro chiaro uguali a
prima (summary 0 pixel, squadra solo i fotogrammi delle icone animate).

**Giro in emulatore** col `.srm` dell'utente (2.0.6.PLUS.15, Dragon's Den, 7
medaglie): carica, COLOR legge DEFAULT. In tutte le 8 combinazioni: menu a
striscia, salvataggio con Sì/No, borsa, squadra SwSh e suo menu, summary
(3 pagine), ricorda mosse, Pokédex (lista, info, ricerca), libro delle
missioni, opzioni. In più: lotta Gen 4 in Oro scuro (comandi, mosse,
descrizione, MOVE INFO, shiny **rubino**, squadra e borsa dalla lotta,
esausto), lotta Gen 3 in Argento chiaro (shiny **oro**, D5), squadra CLASSIC
in Argento chiaro, DexNav in Oro scuro e Cristallo chiaro, barattolo in
Cristallo chiaro, menu di debug, PC in Argento scuro con TYPE 21, opzioni dal
titolo. **DEFAULT contro `master`** sul salvataggio dell'utente, stessi
tasti: titolo, striscia, salvataggio, borsa, squadra, menu della squadra,
comandi e mosse in lotta **0 pixel diversi**; il resto era già stato
confrontato fase per fase (5.1-5.8).

**README**: riga sulle opzioni COLOR e FRAME TYPE 21, voce nella tabella, tre
screenshot (`docs/screenshots/color_*.png`: Oro scuro in lotta, Argento
chiaro nel summary, Cristallo scuro nella squadra), senza il nome del
giocatore.

Punti della lista qui sotto ancora aperti: non visti, nessuno con un difetto
noto; restano come verifiche per chi tocca quelle schermate.

**Prove dell'utente sulla ROM di `c9b279f6`** (13/12), cinque difetti,
tutti corretti e rivisti in emulatore col suo `.srm`:

- **Pokédex CRY**: tasto A poco visibile in ogni tema e modo. Le sue entry
  (7 lettera, 9 disco, 11 riquadro play) sono anche delle fasce della
  testata: col tema le celle del tasto vanno sulla pal 6, copia della 0
  (lettera `BG`, disco `ACCENT`/mescolato, in scuro contorno `FRAME_DARK`).
  Visto: Oro scuro (disco arancio, A scura, play più chiaro mentre suona),
  Argento chiaro (disco blu, A bianca).
- **Pokédex AREA**: la croce del D-pad accanto a DAY/NIGHT era nera. La
  finestra passa alla pal 11 col tema (corpo = testo, frecce `FRAME_DARK`).
  Visto in Oro scuro e Argento chiaro: croce chiara, frecce scure.
- **Shiny in Oro scuro**: rubino `#581828` indistinguibile dal box Oro
  scuro `#302818` (stessa luminanza). Ora `#882040`/`#701830`, testo 7,6:1.
  Visto in lotta Gen 4 (Electivire contro il box normale).
- **Tag START RELEARN**: nero; ora grigio con lettere bianche come i badge
  della pagina statistiche, in ogni modo (anche DEFAULT, su richiesta).
  E dopo A/B sulle mosse gara compariva senza che START facesse niente
  (`CloseMoveSelectMode` non guardava la pagina): visto che non compare più,
  e che sulle mosse di lotta resta.
- **Popup del nome mappa ricolorato dal pannello della Ball**: non dipende
  dal tema (riprodotto con DEFAULT sulla ROM senza correzione, uscendo dal
  Centro di Azalea e premendo R); pal 14 condivisa. Corretto e rivisto con
  la stessa sequenza. Poi (14/12, utente) il nome si perdeva: chiuso per il
  pannello e mai più mostrato, anche attraversando un confine lanciando. Ora
  è rimandato e compare quando il pannello si chiude; visto uscendo dal
  Centro di Azalea e sul confine Azalea → Route 33 lanciando di continuo.

### Da provare alla chiusura (fase 10)

Quello che le fasi hanno lasciato non visto in emulatore, o visto solo in
parte. La fase 10 lo spunta qui, invece di ricercarlo nelle sezioni. Ogni
fase aggiunge le sue righe.

- [ ] **Cartello** (`ApplyUiThemeSignpostPalette`) in 4 colori × 2: codice
  uguale alle altre finestre, mai visto (fase 2).
- [ ] **Targhetta del nome su una mappa vera**: provata solo con lo
  `Script 2` strumentato. Oggi nessuno script la mostra su pal 15; la
  porterà il piano `speaker-names` (fase 2). **Su un cartello** la
  targhetta prende la entry 15 del cartello (`FRAME_DARK`), non `ACCENT`:
  con un tema scuro il nome (glifo `BG`) sparisce. Oggi nessuno dei 1071
  script dei cartelli usa `setspeaker` (review della #190); se
  `speaker-names` ne mette uno, va sistemato.
  **Fase 10:** resta al piano `speaker-names`. Con TYPE 21 la targhetta prende i grigi GBC anche in DEFAULT (entry 13-14 condivise), scritto in `ui_theme.md`.
- [x] **Descrizione della mossa in lotta**: tematizzata nella fase 4
  (`SuspendUiTheme` tolta), vista in Cristallo scuro e Oro chiaro.
- [ ] **Sì/No in lotta** (`BattleCreateYesNoCursorAt`, cursore dalla pal 13
  col tema) e lotta dell'Arena (arbitro, pal 7): non visti (fase 4).
- [ ] **Healthbox del Safari** e popup abilità in Argento: stesse liste, non
  visti (fase 4).
- [ ] **Lotta con FRAME TYPE 2-21** e un tema: provata solo TYPE 1 (fase 4).
- [ ] **Esito della lotta in link** (WIN/LOSE/DRAW, `B_WIN_VS_OUTCOME_*`):
  stampa con la pal 0, fg 1 e ombra 6, senza fondo. Col tema chiaro diventa
  `TEXT` scuro con ombra chiara sopra la scena; non visto (review della #194).
- [ ] **Icone di stato in Gen 4** col tema: lettere sulla 2 (corpo), angoli
  4, fondo 12 (colore dello stato); seguono la box come in DEFAULT, non
  viste. Contorno di MOVE INFO in Gen 4 (entry 15) visto solo nel render
  offline (review della #194).
- [ ] **Banner e pannello della cattura nell'overworld**
  (`LoadCatchFrameGfx`): tema sull'interno della cornice ma non sulla pal
  del testo; c'era già con lo scuro DEFAULT (review della #190), non visto.
- [x] **COLOR scelto dal titolo**, prima di una nuova partita: deve
  sopravvivere a `NewGameInitData`. Visto solo sul codice: `extraOptions` è
  ricopiato per intero (fase 1).
  **Fase 10:** scelto dal titolo con un salvataggio esistente e poi CONTINUE: il tema c'è (Oro chiaro, Cristallo chiaro). Nuova partita non provata; il codice copia `extraOptions` per intero.
- [ ] **FRAME TYPE 3-10 e 12-19** con un tema: provati solo TYPE 2, 11 e 20.
  Per gli altri c'è solo il controllo sui file (fase 2).
- [ ] **Negozio** in Argento chiaro e scuro, Oro scuro, Cristallo chiaro:
  provati Oro chiaro e Cristallo scuro (fase 2).
- [x] **Squadra classica** (PARTY MENU = CLASSIC): i suoi menu chiamano le
  funzioni del tema, provata solo la SwSh (fase 2).
  **Fase 10:** vista in Argento chiaro: fondo, riquadri, menu e slot esausto (rosso) giusti.
- [ ] **Chiamata del Pokégear e menu aperto subito dopo**: cornici del
  salvataggio con la grafica della chiamata, uguale nella ROM della fase 1.
  Rifarlo con calma, a chiamata finita, per capire se è un difetto del gioco
  o della sequenza di tasti (fase 2).
- [ ] **FRAME TYPE 21**: box GBC in lotta Arena, borsa e squadra; targhetta
  del nome sopra la box GBC; TYPE 2-20 con un tema dopo la fase 3 (fase 3).
  **Fase 10:** TYPE 21 visto in Argento chiaro (anteprima delle opzioni) e Argento scuro (menu di debug, dialogo, PC); lotta Arena, borsa e squadra no.
- [ ] **Borsa**: badge `SEL` in un tema; borsa **femminile** in DEFAULT
  (ramo invariato, non provato); borsa di Wally e Vendita/Deposito con un
  tema; libro con quest in stato REWARD/COMPLETED con un'immagine (fase 5).
  **Fase 10:** `SEL` leggibile in Cristallo chiaro (Strumenti chiave); borsa femminile, Wally, Vendita/Deposito e libro REWARD con immagine non visti (REWARD senza immagine visto in Oro chiaro).
- [ ] **Menu a striscia in Flash/Pokégear**: icone non provate con un tema
  (solo fascia e tab; icone invariate, D10) (fase 5).
- [ ] **Messaggi della squadra SwSh in chiaro**: la finestra è uno sprite
  (`sSpritePal_MessageWindow`, grigio), non tematizzata; in scuro usa la box
  standard, che segue il tema. Decidere se tematizzare lo sprite (fase 6).
- [ ] **Squadra**: Soft-Boiled e Fusione (pal 10 SwSh), lotta multipla
  (compagno), uovo e Pokémon esausto con un tema; squadra aperta dalla borsa
  e dalla lotta; pagina dell'uovo nel summary; selezione delle mosse nel
  summary (sprite del cursore, non toccato) (fase 6).
  **Fase 10:** esausto con un tema (Oro scuro, SwSh) e squadra e borsa aperte dalla lotta (Oro scuro) viste; il resto no. Nel cambio forzato dopo l'esausto il riquadro dell'oggetto tenuto era vuoto per lo slot esausto: non confrontato con DEFAULT.
- [x] **Pokédex**: pagine EVO, FORMS, CRY, SIZE, AREA, risultati di ricerca e
  pagina della cattura col tema; Pokédex aperto dalla squadra SwSh; DEFAULT
  scuro (corpo chiaro, scelta di upstream) (fase 7).
  **Fase 10:** INFO, AREA, STATS, EVO, FORMS, CRY, SIZE in Oro chiaro, aperto dalla squadra SwSh; lista/info/ricerca in tutte le 8 combinazioni; DEFAULT scuro visto (testata grigia, D7). **Trovato e corretto**: con un tema le lettere "VU" della pagina CRY erano magenta (entry 0 di pal 0 riscritta dal buffer, vedi 5.10).
- [x] **DexNav** (solo render offline) e **ricorda mosse** a schermata intera
  col tema; opzioni/sfide dal titolo, prima di una nuova partita (fase 7).
  **Fase 10:** DexNav in Oro scuro e Cristallo chiaro, ricorda mosse in tutte le 8 combinazioni, opzioni dal titolo. Sfide dal titolo non viste.
- [ ] **PC** (fase 8, dalla review della #200), tutti da provare con un tema:
  - **ricerca per nome** in un tema scuro: la scintilla dello shiny accanto
    al contatore usa le entry 4-5 della pal 15, che il tema scuro scrive
    (4-9) prima che la finestra dei risultati le ricarichi; controllare che
    la scintilla abbia i suoi colori e che il testo `n/N` si legga;
  - **multi-move** (selezione di più Pokémon) e **MOVE ITEMS**: il multi-move
    ricarica la pal 13 con la palette standard; le cornici dei dialoghi
    usano la 14, quindi non dovrebbe vedersi, ma non è stato aperto;
  - **ordina** e il messaggio ALL con conferma;
  - **FRAME TYPE 21** nel PC, e **Argento scuro** (provati Oro, Cristallo,
    Argento chiaro);
  - Pokégear/Volo restano fuori per scelta.
  **Fase 10:** Argento scuro con FRAME TYPE 21: menu contestuale, messaggi, menu del box, ricerca (`1/3` leggibile). La scintilla non vista (nessuno shiny fra i risultati); multi-move, MOVE ITEMS e ordina non aperti.
- [x] **CHANGELOG**: la sezione `2.0.6.PLUS.17` è giusta solo se nel
  frattempo non è uscita un'altra release (fase 2).
  **Fase 10:** ultimo tag `v2.0.6.PLUS.16`, la sezione `2.0.6.PLUS.17` è giusta.

## 6. Scartato, e perché

- **Pulsanti colorati dei comandi** (rosso/giallo/verde/blu, stile touch
  screen): grafica e tilemap nuove per un'unica schermata; scelta D6.
- **Box dei dialoghi con forma diversa per ogni tema**: la forma resta una
  (arrotondata), cambia la palette; l'unica forma nuova è quella GBC di
  TYPE 21.
- **Shiny verde** per il tema Oro: si confonde con la barra HP. **Ametista**:
  proposta, scelto il rubino (D5).
- **Ricolorare tutte e 20 le FRAME**: toglierebbe senso all'opzione (D3).
- **Trainer Card**: il colore dice il numero di stelle (D8).
- **Copiare i colori da HGSS**: i colori sono disegnati qui, ispirati ai
  colori delle tre versioni; le entry si derivano dalle grafiche di questo
  repo (CLAUDE.md §2).
