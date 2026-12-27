---
paths:
  - "src/ui_kit.c"
  - "include/ui_kit.h"
  - "src/bag_screen.c"
  - "src/settings_screen.c"
  - "include/settings_screen.h"
  - "src/option_menu.c"
  - "src/trainer_card.c"
  - "src/voltorb_flip.c"
  - "src/map_name_popup.c"
  - "include/map_name_popup.h"
  - "src/wallclock.c"
  - "src/main_menu.c"
  - "src/naming_screen.c"
  - "src/easy_chat.c"
  - "include/easy_chat.h"
  - "src/challenge_menu.c"
  - "graphics/ui_kit/**"
---

# Kit dello stile nuovo (piano `docs/plans/ui-restyle.md`)

Lo stile del menu Start, della ruota e della palla come pezzi per qualunque
schermata a tutto schermo. Riferimento visivo: `ui-restyle/mockup.py`.

## Palette: una sola, 16 ruoli (`enum UiKitColor`)

- `UiKit_GetPalette` dà i 16 colori per COLOR **e** DARK UI. Con DEFAULT ha due
  colonne sue (`sDefaultPalettes`): qui DEFAULT + DARK UI **è scuro** (D1),
  al contrario di `GetUiThemeColors()`, che con DEFAULT è `NULL`.
- **0 = pagina = pixel trasparente.** Caricata in pal 0 fa anche da sfondo;
  su un'altra pal la schermata deve caricarsi lo sfondo da sé, e i vuoti di
  una finestra mostrano il BG sotto.
- **1 bianco e 2 grigio sono fissi**: i tasti `{A_BUTTON}` si disegnano con le
  entry 1 e 2 (`keypad_icons.png`). **10-15 sono quelle di `bg.pal`** del menu Start.
- Testo: sulla pagina `TEXT`/`SHADOW`, sulle parti scure `WHITE`/`GREY`, sulla
  fascia `WHITE`/`BAND_LOW`; non scelto `DIM` (pagina) o `BAND_DIM` (fascia).
- Un colore cambiato deve passare `test/ui_kit.c` (contrasto WCAG minimo per ogni
  coppia testo/fondo, otto combinazioni). I più stretti: bianco su `BAND_LIT` in
  Oro chiaro (3,2), `BAND_LOW` su bianco in Oro chiaro (4,2).

## Disegno

- Tutto in software sui pixel di una finestra; `FillSpan` scrive una tile per
  volta. La pendenza è sempre "/": **un pixel a sinistra ogni due righe**, e le x
  sono quelle della riga in alto.
- **Il costo è il testo**, non le bande: due righe 4 fotogrammi, sei righe 8; un
  tasto tenuto ripete ogni 5. Una lista che scorre sposta i pixel e ridisegna solo le
  righe cambiate (`ScrollRows`).
- Borsa e negozio hanno un modulo loro sopra il kit, `bag_screen.c` (`bag.md`).
- **Pagina liscia, righe senza fondo** (utente, 25/12): niente strisce oblique dietro al
  testo e niente righe grigie alterne, stancavano la vista. La pagina è il colore di
  sfondo (pal 0 entry 0), senza un BG suo. `UI_KIT_LINE` resta per posti vuoti e barre.
- **La tabella dei `BgTemplate` senza dimensione** (`[]`): una voce vuota vale `.bg = 0`
  e sovrascrive il BG 0 (testata del DexNav illeggibile).
- `UiKitList_Move`: stesse regole di `list_menu.c` (oltre la metà si muove la
  lista; il giro da un capo all'altro solo con una pressione nuova).

## Opzioni e sfide (`settings_screen.c`)

- Le due schermate danno le righe con una callback (`SettingsGetRowFunc`) e tengono
  valori, blocchi e salvataggio; il disegno è uno. Voci in `gOptionMenuTabs` e
  `gChallengeMenuTabs`, letti da `test/ui_kit.c` e da `tools/gen_options_doc.py`.
- Le scelte si vedono tutte se entrano accanto al nome, se no solo quella corrente
  fra "<" e ">": lo decide la larghezza, non il loro numero.
- **I nomi sono in minuscolo** ("Fast HMs"), come nei mockup; HnS li ha in
  maiuscolo: al sync i conflitti su quelle righe sono attesi, e il generatore li confronta
  senza guardare le maiuscole. Documenti e note continuano a dire FAST HMS.
- Tile (char block 1): pagina 1-12, cornice 16-24, testata 32, righe 92, fondo 452-631.
- Lo smoke test riconosce la schermata da `CB2_SettingsScreen`.

## Menu iniziale e tastiera dei nomi

- `main_menu.c`: un BG, pal 15; le finestre vecchie del menu non ci sono più, ma quelle
  del discorso del Professore restano (`LoadMainMenuWindowFrameTiles`).
- Il blocco CONTINUE è alto 52: con la pendenza "/" perde 26 px a sinistra in basso,
  quindi parte da x 29 e non da dove partono le altre strisce.
- `naming_screen.c`: BG3 (char block 0) è la scena, BG1/BG2 le due pagine di tasti che
  scorrono. La finestra del nome copre parte della Ball: `DrawTextEntry` la ridisegna.
  Pal 10 = kit, pal 11 = kit con i colori del sesso alle entry 8 e 9.
- **Una schermata si accende solo a disegno finito**: `SetVBlankCallback(NULL)`, disegno,
  `BlendPalettes(PALETTES_ALL, 16, RGB_BLACK)`, poi il suo VBlank e la dissolvenza. Senza, si
  vede, torna nera e riappare (ricorda mosse, 26/12).
- **Tastiera**: la finestra dei tasti è un rettangolo sopra il pannello inclinato;
  `PrintKeyboardKeys` ne ritaglia l'angolo **dopo** le lettere (gli spazi ridipingono il fondo).

## Trainer Card (`trainer_card.c`)

- **BG1 sta sopra la scheda** e ha la mappa dove il campo tiene la sua (0xE800): si svuota
  all'apertura, o si vedono i tetti. Una schermata nuova si guarda **da più mappe** (Ecruteak
  ha molti tile su BG1), non solo da quella di partenza.

- Una sola finestra a tutto schermo su **BG0**, che il giro della carta schiaccia;
  ritratto e medaglie sono tile di **BG3** (spenti durante il giro), le icone
  della squadra sprite. BG2 non si usa: il fondo è `UI_KIT_PAGE`.
- La finestra usa le tile 1-600 del charblock 0; medaglie e ritratto vanno dopo
  (`BADGE_TILE`, `PIC_BASE_BLOCK`), il riquadro del link sta nel charblock 2.
- La riga 0 dello schermo deve restare PAGE: il giro ripete quella riga sopra la carta.
- Il grado (stelle) è la entry 13 delle vecchie palette, messa in `UI_KIT_ACCENT`.

## Voltorb Flip e orologio

- Voltorb Flip: il pannello a destra (`WIN_PANEL`, BG0) **copre** quello
  disegnato nel tabellone; note, livello e tasti sono suoi. Gli sprite di monete
  e cifre hanno priorità 0, o finiscono sotto il pannello.
- Orologio: tasti e D-pad erano nella tilemap dell'arte; `ClearOldKeys` li toglie
  e rimette il bordo dell'orologio specchiando le colonne di sinistra.
- La lettera che si legge (`mail.c`) non usa il kit: è tutta disegno.

## Scelta delle parole (`easy_chat.c`)

- Una finestra a tutto schermo su BG0, pal 0. Input e parole sono di expansion; il disegno
  è sostituito: ogni `ECFUNC_*` ridisegna la sua parte (`StartEasyChatFunction`).
- **In HnS si arriva solo a** lettera, tre frasi della Torre Lotta e intervista della
  Pensione (Percorso 34). Gli altri tipi (profilo, quiz, intervista con le persone)
  hanno lo stesso disegno, ma non li apre nessuna mappa.
- **Testo centrato in una striscia obliqua**: a metà altezza i bordi sono già più a sinistra
  di un quarto dell'altezza (`PrintCentered`), se no sembra spostato a destra (utente, 26/12).
- Con l'elenco aperto la quinta riga della lettera è sotto: la frase sale di una riga se
  il cursore è lì (`GetFirstPhraseRow`).
- Un `COMPOUND_STRING` dentro un blocco `{}` muore col blocco: titolo di spazzatura.

## Cartello del luogo (`map_name_popup.c`)

- Finestra 18x4 su BG0 da 0x21D a 0x264: la Match Call parte da 0x26C. Copre la
  giunzione dei foglietti di cattura (0x23D), che non sono mai su insieme al cartello.
- **Una palette sola (14)**: il cartello usa sei colori del kit, il disegno prende le altre
  nove entry (`MapSign_BuildPalette`, i colori più usati per primi). Un disegno con più di
  nove colori **nel pezzo che si vede** perde i più rari.
- Il disegno è un pezzo del cartello vecchio **con la cornice** (96x40, `ReadPictureRow`).
- **Si disegna a pezzi**, uno per frame alla fine dell'attesa (`DrawSignPart`): in una volta
  sola il giocatore, che cammina, restava fermo per tre frame.
  Posizioni scelte a mano dall'utente: non ritoccarle.
- **Kanto, Route 26-28 e Victory Road** hanno un disegno ciascuno (`sPlacePictures`, 48x24, già
  in posizione): si rigenera con `sign_editor/kanto_art.py --game` da `kanto_places.json`
  (posizioni dell'utente); mai più di nove colori, il colore 0 è il buco. Gli altri luoghi
  usano `sThemeSignArt`/`sPlaceSignArt`.
- La regione viene dal **luogo** (`GetRegionForSectionId`), mai dal disegno.
- Il nome sta a y -1, che una stampante non sa fare: si stampa a 7 e si sposta su di una
  riga di tile.
