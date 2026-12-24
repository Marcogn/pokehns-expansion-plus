---
paths:
  - "src/text_window.c"
  - "include/text_window.h"
  - "src/shop.c"
  - "src/region_map.c"
  - "src/field_region_map.c"
  - "src/egg_hatch.c"
  - "src/trainer_card.c"
  - "src/pokemon_summary_screen.c"
  - "src/swsh_party_menu.c"
  - "src/party_menu.c"
  - "include/option_menu.h"
---

# Tema scuro fuori dalla lotta

Accessore unico `IsDarkUiEnabled()` (`include/option_menu.h`). La mappa del
tema in lotta è in `battle_ui.md`; il racconto è in
`docs/claude/battle-ui-history.md`.

**Non viene da Soulgold.** In SG 1.2.1 l'opzione copre solo lotta e borsa
(provato compilando SG: con il tema scuro summary, dialoghi, menu di pausa e
squadra SwSh restano chiari; il summary differisce di **0 pixel**). Se qualcuno
dice "in SG è scuro", controlla prima quale opzione e quale schermata.

| Cosa | Dove | Note |
| --- | --- | --- |
| Box dei messaggi, cornici, Sì/No, scelte, salvataggio, menu debug | `ApplyUiTheme*Palette` in `text_window.c` (tema scuro **e** COLOR: con un tema i suoi ruoli, con DEFAULT lo scuro di sempre), da `LoadMessageBoxAndBorderGfx`, `LoadSignPostWindowFrameGfx`, `LoadMessageBoxAndFrameGfx` (`menu.c`) | testo 1/2/3 e coppie 4/5, 6/7, 8/9; box 11/12; cartello 11; cornice entry 14 |
| Menu della borsa | `LoadBagMenuTextWindows` (`item_menu.c`) | cornice pal 14, box pal 13, testo pal 15 |
| Menu e messaggi della squadra (entrambe le varianti) | dopo il caricamento di pal 13/14/15 | |
| Messaggi della squadra SwSh | `PrintMessage` (`swsh_party_menu.c`) | con il tema scuro niente sprite SwSh (box grigio senza cornice, sparito sullo sfondo scuro): cornice dell'utente pal 13 (tile 0x63) e colori standard del dialogo sulla pal 14, come la squadra classica. Bianco 1 rimappato al fondo: stampare `WHITE` su quel box dava un testo "vuoto" (issue #79). Ogni chiusura usa già `ClearStdWindowAndFrameToTransparent` |
| Squadra SwSh | `ApplyDarkPartyMenuColors` (`swsh_party_menu.c`) | sfondo = solo pal 0; testo pannello destro pal 1 (12/7); riquadri da `palBuffer` (selezionato pal 6, scelto per Switch pal 10) |
| Squadra classica | `ApplyPartyMenuBgColors` (`party_menu.c`, solo `IS_HNS`) | scuro = solo lo sfondo, pal 1 entry 3 cornice, 4/5 strisce (prima restava chiaro); i riquadri azzurri restano |
| Negozio (acquisti) | `ApplyDarkUiBoxPalettes` (`text_window.c`, solo scuro, **mai COLOR**: D3 di `gen8-ui`) da `BuyMenuInitWindows`; pannello `sShopDarkBoxColors` (`shop.c`) | testo 15, box 14, cornice 13; pannello pal 12 entry 1/4/8/9 = solo i due riquadri (`field.md`) |
| Summary | `LoadDarkSummaryPalettes` (`pokemon_summary_screen.c`, solo `IS_HNS`) | pagine pal 0..3 (5 pannello, 12 pannello colorato, 13 bordo, 14/15 cornice e fondo), pal 4 barra, **pal 5 ritratto dello shiny** (3/4, `SetMonPicBackgroundPalette`), pal 6/7 testo, pal 8 PP = `gDarkPPTextPalette` |

## COLOR (piano `ui-theme`)

Le stesse quattro `ApplyUiTheme*Palette` mettono i ruoli di `GetUiThemeColors()`
(`ui_theme.c`) sulle entry contate: box 13 bordo, 14 corpo, 11 rilievo, 12
fondo; **targhetta 15 corpo** (nessun'altra grafica di finestra la usa) e 13
bordo; il nome e il suo colore li scrive la targhetta (`speaker_names.md`,
"Colore"); cartello 11 e 15; **solo FRAME TYPE 1** entry 1-8 (2, 4-7 mescolate fra
due ruoli con `MixThemeColor`), le altre cornici solo l'interno 14. Testo 1/2/3
= `BG`/`TEXT`/`SHADOW`; coppie 4-9 come sono in chiaro, quelle dello scuro in
scuro. **FRAME TYPE 21** (`WINDOW_FRAME_GBC`): cornice `21.png` (entry 1 filo, 3 spazio, 14
interno) e box `hns/message_box_gbc` (13/14/12, stesse entry della box
normale); con un tema `FRAME_DARK` e `FRAME`, con DEFAULT grigi neutri scritti
da `LoadMessageBoxGfx` (che carica la box GBC per **ogni** chiamante). Chi non chiama queste funzioni (mappe, schiusa) resta
DEFAULT, come restava chiaro; il menu acquisti è scuro o chiaro e basta. Le chiamate del Pokégear usano la loro finestra
(pal 14, `match_call.c`): fase 8.

**Squadra e summary** (fase 6): il tema va **sopra** la palette del modo e
non tocca le entry del testo, quindi una superficie con testo resta chiara in
chiaro e scura in scuro (`BG`/`SELECT`, tirati verso `FRAME`); dove i due
modi vogliono ruoli diversi c'è una lista `[dark]`. SwSh
(`ApplyUiThemePartyMenuColors`): pal 0 dello sfondo, pal 3 entry 12
(contorno, copiato poi sulle pal 4-8) e `palBuffer` per stato; nel riquadro 1
fondo, 3 fascia **e** ombra del glifo 2. Classica (`ApplyPartyMenuBgColors`):
pal 1 e `palBuffer` (riquadro 1 contorno, 7/8 filo interno, 5 fondo, 4 fascia;
glifo bianco 3 fisso). Summary (`LoadUiThemeSummaryPalettes`): pal 0-3 entry 5,
12-15, ritratto 3/4, barra pal 4 3/6-9; le testate (1, 2, 6-11) restano, le
pagine si distinguono; ritratto dello shiny pal 5 (3/4, la 4 tinta verso `ACCENT`). Nella SwSh l'id 115 (fascia del selezionato chiaro) si tema solo in chiaro: in scuro lo usa l'esausto selezionato sotto il glifo scuro 51. Fissi: esausto (rosso), compagno (giallo), scelto per
Switch nella classica (verde).

- **Nella SwSh lo Switch non ha un colore suo**: `GetPartyBoxPaletteFlags`
  dà al Pokémon scelto `PARTY_PAL_SELECTED`, come al cursore (anche in
  DEFAULT); la pal 10 (`PARTY_PAL_TO_SWITCH`) serve a Fusione e Soft-Boiled.

**Pokédex e schermate piccole** (fase 7): `HGSS_DARK_MODE` = `IsDarkUiEnabled()`
in `pokedex_plus_hgss.c` (DEFAULT scuro = palette di upstream: testata e tasti
grigi, corpo **chiaro**). Col tema, pal 0 (BG e sprite dell'interfaccia): 1
fondo, 3 riga **e ombra del testo**, 15 **testo** (`TEXT_DYNAMIC_COLOR_6` =
0xF), 7/8/9 badge; barre statistiche: solo traccia/etichetta; ricerca: pal
proprie, 1 = testo **e** contorni. Opzioni/sfide: `ApplyUiThemeOptionMenuPalettes`;
la barra in alto stampa con le entry 9/10 col tema. Ricorda mosse: cornice
pal 14, testo pal 15. DexNav: solo strisce, barre e riquadro HIDDEN.

## Trappole

- **La telefonata del Pokégear mette la sua icona sulla pal 15** (testo):
  `MatchCall_EndCall` la ripristina, anche per `pokenavcall`. Chi stampa nel
  campo senza aprire una box (pannello e foglietti) se la carica da sé.

- **Una box è la cornice di una palette attorno a una finestra stampata con
  un'altra.** Scurire tutti i caricamenti della cornice
  (`LoadUserWindowBorderGfx`) lasciava nella borsa un anello scuro attorno a un
  menu bianco (il suo testo usa `gStandardMenuPalette` su pal 15): i caricatori
  semplici restano neutri, lo scuro lo applica chi carica **entrambe** le metà.
- **Una schermata che non diventa scura e usa la pal 15 senza caricarla deve
  ricaricare quella chiara**: negozio (che poi la scurisce da sé), mappa del Volo (`region_map.c`), mappa
  della città (`field_region_map.c`), Sì/No della schiusa (`egg_hatch.c`); la
  Trainer Card carica le due metà senza scurirle. Idioma già in `pokedex.c` e
  `mail.c`: `LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(15), ...)`.
  Candidati non visti: `daycare.c`, `field_specials.c`.
  Lo stesso vale per una **finestra** su pal 15 in una schermata che non la
  carica: il tag "START RELEARN" del summary la ereditava (lettere vuote col
  tema scuro aprendo dal menu, giuste tornando dal relearner, che carica
  `gStandardMenuPalette`). Ora è su **pal 9** (`RELEARN_PROMPT_PAL`, il summary
  carica solo 0-8): copia della 7 (testo 3/4, che il tema non tocca) con
  1/2 = entry 6/2 della pal 2, il grigio e il bianco dei badge START/L/R della
  pagina statistiche (13/12, utente: era nero). L'ombra dell'icona usa la 2
  come le lettere: `ShowRelearnPrompt` la cancella a mano. Esce solo dove START
  apre il relearner (`ShowRelearnPrompt` anche da `CloseMoveSelectMode`: prima
  compariva sulle mosse gara dopo A/B).
- Nel summary la entry 8 della pal 6 è **sia** un colore del testo (`{COLOR}{08}`)
  **sia** l'ombra del glifo 7 (♂): resta il valore originale, che va per entrambi.
- Restano chiari, coerenti come prima: PC dei box (con DARK UI e DEFAULT; col tema COLOR i suoi dialoghi lo seguono, `pc_box.md`),
  Trainer Card, mappa del Volo, mappa della città, schiusa. Opzioni, sfide,
  ricorda mosse e DexNav seguono solo il tema COLOR (DEFAULT: com'era).

Il tema COLOR (Oro/Argento/Cristallo) ha la sua mappa in `ui_theme.md`.
