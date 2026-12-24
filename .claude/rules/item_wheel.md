---
paths:
  - "src/item_wheel.c"
  - "include/item_wheel.h"
  - "graphics/overworld_catch/wheel_*.png"
  - "src/field_control_avatar.c"
---

# Ruota di SELECT (piano `item-wheel-weather`, fasi 1-2)

I quattro posti e la borsa: `bag.md`. Qui la ruota sul campo, `item_wheel.c`.

- **Tasti** (`FieldGetPlayerInput`): meno di 20 frame = tocco, ultimo usato; da
  `SELECT_HOLD_FRAMES` si apre, appena il giocatore è fermo su una casella (il
  conto parte dalla pressione, anche a metà passo; rilasciato oltre la soglia ma prima della
  fine del passo = niente, non un tocco). `SELECT_HOLD_DONE` = la ruota ha già avuto
  la sua occasione: SELECT ancora giù dopo B non la riapre e non vale come tocco.
- **Il rilascio si legge solo dentro il blocco "fermo su una casella e non a velocità
  massima"**: un SELECT lasciato fuori di lì (Mach Bike lanciata, corrente, ghiaccio) va
  dimenticato subito, o vale come tocco secondi dopo, quando il giocatore rallenta.
- Croce = sceglie, rilascio = usa, B = chiude. **Rilasciare senza aver scelto non
  usa niente**: per l'ultimo usato c'è il tocco. Posto vuoto o strumento non in
  borsa = palla vuota, non si sceglie; il posto resta scritto (lo libera il
  tocco). Niente di usabile = il messaggio del tocco.
- **Il look è quello del pannello della palla** (utente, 24/12): BG pal 13 e
  colori da `CatchPanel_LoadPalette`, indici `PANEL_COLOR_*`. `OFF`/`OFF_LIGHT`
  sono solo gli anelli non scelti. Un colore si cambia in `catch_panel.c`, per tutti e due.
- **Nessuno sprite**: le palette OBJ sul campo possono essere finite e in grotta
  buia ogni sprite vuole un gemello. Tutto su BG0, tile 8-119, spostato di 4 px
  (`ChangeBgX`, da rimettere a 0) perché palle e linguetta sono larghe tile dispari.
- **Due icone per palette** (BG 14 e 15), con i colori più vicini fusi
  (`MergeIconColors`): entry 1 = interno della palla, 2-15 le icone. Nessun
  HBlank. Le due palette si salvano all'apertura e si rimettono alla chiusura
  **prima** di usare lo strumento, che spesso apre un messaggio.
- L'interno della palla deve contenere l'icona 24x24 intera: gli angoli stanno a
  16,3 px dal centro, l'anello comincia a 16,4. Più spesso entra nelle tile
  dell'icona, che non hanno i suoi colori.
- Chiusa in ricerca DexNav (stesse tile, sua palette 14) e dove il tocco non va
  (`CanUseRegisteredItemsHere`). In sella, in bici, in Surf, con una Ball fuori si apre.
  **Non a lotta automatica in corso** (`AutoBattle_IsActive`): bloccare i controlli
  la annulla senza esito; anche il menu Start lì non si apre.
