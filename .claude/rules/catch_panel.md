---
paths:
  - "src/catch_panel.c"
  - "include/catch_panel.h"
  - "graphics/overworld_catch/**"
---

# Pannello della scelta: la palla in basso a sinistra (24/12)

Disegno approvato dall'utente su un fotomontaggio. **Cosa** mostra e **quando**
lo decide `UpdatePanel` (`overworld_catch.md`); **come**, `catch_panel.c`.

- `CatchPanel_Show(content)` a ogni frame: apre, ridisegna solo se `content`
  cambia (`memcmp`: azzerarlo tutto prima di riempirlo), fa scorrere la palla se
  cambia `isMon`. `CatchPanel_Hide()` libera finestra, sprite, tile e palette.
- **Una finestra BG0 12x7 a (0,13), tile 8-91** (i foglietti partono da 92: non
  c'è una tile in più), disegnata via software. **BG pal 13**: libera sul campo,
  fuori dalla tinta delle ore e del meteo (`sBasePaletteColorMapTypes`). Chi apre una schermata la ricarica da sé.
- **L'icona è l'unico sprite** (16 tile, 1 palette, più il gemello
  `ST_OAM_OBJ_WINDOW` in grotta buia). Tile o palette finite = palla vuota, il
  resto funziona. **Mai `LoadSpritePalette` a palette finite: sul campo fa posto
  togliendo il selvatico più vecchio, anche shiny.** Gli sprite stanno **sopra** BG0: per farla sparire dietro la
  linguetta si azzerano le sue righe (`DrawPanelIcon`), e il numero parte da
  x 58, fuori dai suoi 32 px.
- **Mai `BlitBitmapRectToWindow` a ogni passo**: va un pixel alla volta, e il
  gioco perdeva 16-21 fotogrammi su 44 a ogni cambio (utente, 24/12; ora circa
  0). Le immagini stanno su tile intere e si copiano a parole
  (`DrawPanelBall`); nome e linguetta solo quando cambia il contenuto. Misura:
  `panelTimer` cala di 1 per giro del gioco, i fotogrammi in cui non cala sono
  persi.
- La ricerca DexNav (L+R) disegna nel CB1 sulle stesse tile col pannello su:
  `TryStartDexNavSearch` chiama prima `CatchPanel_Hide`.
- **Cambio con L**: `sSlide`, 2 frame a passo; il contenuto cambia a
  `SLIDE_BOTTOM`, a palla nascosta. Ball scorsa o lanciata: subito.
- **I pallini promettono uno scorrimento** (`canScroll`): solo per le Ball e
  solo se ce n'è un secondo tipo. Per scegliere il Pokémon non basta accenderli:
  lotta e pannello usano `GetFirstLiveMon()`, chi segue il giocatore (D1 di
  `overworld-auto-battle.md`).
- **La ruota di SELECT usa palette e colori di questo pannello**
  (`CatchPanel_LoadPalette`, `item_wheel.md`): un colore cambiato qui cambia anche lì.
- Colori: quelli della striscia di Start (`sStripThemeEntries`); dentro la palla
  `BG` col chiaro e `FRAME_DARK` con lo scuro (bianco o nero, utente).
