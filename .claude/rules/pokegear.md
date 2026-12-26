---
paths:
  - "src/pokenav*.c"
  - "src/match_call.c"
  - "src/region_map.c"
  - "src/field_region_map.c"
  - "include/pokenav.h"
  - "include/match_call_page.h"
  - "include/pokenav_mon_page.h"
  - "test/pokenav.c"
---

# Pokégear: menu, rubrica, chiamate

Stile del kit (`ui_kit.md`) in tutte le pagine, mappe comprese. I titoli a sprite
di HnS non ci sono più.

## In comune a tutte le pagine (`pokenav_main_menu.c`)

- **BG0**: intestazione alle righe 0-1 e tasti alla riga 22, fuori schermo.
  Una pagina scorre BG0 di 32 px: l'intestazione esce e i tasti occupano le
  ultime due righe. Quindi **y 144-159 non è di nessuna pagina**.
- La palette 0 è quella del kit e la sua entry 0 (PAGE) è lo **sfondo del menu e
  della rubrica**: chi la cambia cambia il fondo. BG3 nel menu è spento.
- Le palette si caricano nel buffer **non sfumato** (`Pokenav_LoadKitPalette`): la
  dissolvenza le porta su. Ora sfuma tutto (`PALETTES_ALL`), prima no la barra.
- Lo sprite del Pokégear è affine DOUBLE: chi lo sposta usa
  `PlaceSpinningPokenavSprite`, chi esce lo rimette con `ShowSpinningPokenavSprite`.
- `GetPokenavMenuType()` dipende dai flag: con la radio c'è sempre anche
  Condition, quindi "la seconda voce" non è sempre Call.

## Menu (`pokenav_menu_handler_gfx.c`)

Le voci sono testo (`gPokenavMenuItemNames`) disegnato in due aspetti dentro la
VRAM degli sprite; il cursore cambia solo `tileNum`. Una voce nuova: nome,
descrizione e basta, `test/pokenav.c` ne prova lo spazio.

## Lista (`pokenav_list.c`)

- `drawRowFunc` nel template = lista del kit: disegna lei la riga intera, niente
  frecce né icone nella tilemap. NULL = la lista di prima (fiocchi e ricerca).
  I template vanno azzerati (`= {0}`): sono in pila.
- La finestra è un **anello di 16 righe**, 32 tile: la riga dello schermo passa da
  `GetWindowRow`. `MoveSelection` ridisegna le due righe **prima** che scorra.
- **Le tile della lista (20 colonne) entrano nel char block di BG2.** Per questo
  BG2 ha `PAGE_BASE_TILE`, e la sua tilemap si riempie con quello: la tilemap non
  conosce la base, e con 0 le caselle vuote mostravano la riga 13 dell'anello.
  Si vedeva solo con il cursore lì: **provare la lista riga per riga, 16 di fila**.

## Rubrica (`pokenav_match_call_gfx.c`)

- `headerId` è una riga di `gRematchTable` per un allenatore e di
  `sMatchCallHeaders` per gli altri: guardare sempre `isSpecialTrainer`. CHECK lo
  dimenticava. In HnS nessun contatto raggiungibile ha una pagina CHECK (i flag
  di Steven, Wally e rivali valgono 0).
- Chi non combatte (Mom, Elm, Baoba, Al, Cody, Cara) ha classe -1: prima si
  leggeva fuori da `gFacilityClassToPicIndex`. Ora il ritratto viene da
  `sContactPics`; senza riga lì, `TRAINER_PIC_COUNT` = Pokégear. **Contatto nuovo
  = una riga**, con la classe del suo sprite sulla mappa.
- `prof_elm_hns`, `mom_hns`, `baoba_hns` (`front_pics/`) sono di Plus: Elm disegnato
  da zero, gli altri due da Allevatrice e Gentleman. Quelli di Pokémon Showdown
  (kyledove) non si usano: la loro pagina vieta di modificarli senza permesso, e
  a 64 px e 15 colori andrebbero modificati.
- "All battles" è `GAME_STAT_TRAINER_BATTLES`, di tutta la partita, non del contatto.
- Il riquadro del messaggio parte a y 96: il nome del luogo deve finire prima.

## Chiamata sul campo (`match_call.c`)

- Riquadro obliquo **con ogni FRAME TYPE**, targhetta compresa (`IsPlateSlanted`).
  Testo e cornice sulla palette 15, icona sulla 14, con la sua entry 8 (il fondo
  di `nav_icon.png`) presa dal riquadro.
- Tile 0x200-0x26B testo, 0x26C-0x279 cornice, 0x27A-0x2F9 icona.
- **`DrawSlantMessageBox` riempie anche l'interno**: `PutWindowTilemap` va dopo, o il
  testo non si vede.
- `MatchCall_EndCall` ricarica la cornice del giocatore, anche dopo uno script.
- Da un interno si legge solo "A call can't be made from here.": per provare un
  messaggio vero `gMapHeader.mapType` = `MAP_TYPE_ROUTE`.

## Radio, condizione, liste dei Pokémon, fiocchi

- Radio (`pokenav_radio.c`): finestre del kit su BG1. Nome della stazione in
  `GetRadioStationName`, spazio `RADIO_STATION_NAME_WIDTH`. La grafica vecchia
  resta in `graphics/`, non più inclusa.
- Condizione (`pokenav_conditions_gfx.c`): pagina disegnata su BG3; il grafico
  è di `ConditionGraph`, qui ci sono solo colore (palette 3, entry 1) e testo
  (palette 15). "Beauty" deve restare a sinistra delle palle della squadra.
- Le Ball della squadra stanno sotto l'intestazione, che è opaca e davanti (`CONDITION_PARTY_ICON_Y`).
- L'icona delle liste: palette per personalità (Frillish e Jellicent femmina ne hanno un'altra) e
  spenta la prima volta, perché si carica a schermo nero. `bgTilemapBuffer` va tenuto allineato a
  4: si copia a word, e a un indirizzo dispari sovrascrive il campo prima.
- Ricerca e fiocchi condividono `pokenav_mon_page.c` (intestazione e pannello
  su BG2, lista su BG3). Il riepilogo fiocchi (`pokenav_ribbons_summary.c`)
  ha pannello e testi su BG2; griglia (BG1) e sprite sono quelli di prima, e
  la descrizione parte a y 112, sotto la riga dei fiocchi dono.

## Mappe (Pokégear, Volo, a muro)

- Intestazione comune `DrawRegionMapHeader` (`region_map.c`): il nome del luogo
  sta in alto, perché una striscia in basso copre le caselle selezionabili
  (il cursore va da y 16 a 135). Spazio `REGION_MAP_PLACE_WIDTH`.
- La mappa è a 8 bit e occupa le palette BG 7-9: il kit sta in 0 o 15.
- Lo zoom in HnS è irraggiungibile: `UpdateMapSecInfoWindow` esce prima, il
  codice dei riquadri di città resta per non divergere da upstream.
- **Uno sprite si libera per tag: chi lo crea deve salvare i tag.**
  `CreateRegionMapPlayerIcon` non li salvava, e con la struct azzerata uscendo
  dalla mappa si liberavano tile e palette del tag 0, l'icona del Pokégear.
