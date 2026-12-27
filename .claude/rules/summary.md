---
paths:
  - "src/pokemon_summary_screen.c"
  - "include/pokemon_summary_screen.h"
  - "graphics/summary_screen/bw/**"
  - "docs/plans/ui-restyle/summary.py"
  - "test/summary_screen.c"
  - "src/move_relearner_screen.c"
---

# Summary Bianco/Nero (piano `ui-restyle` fasi 7-8)

Grafica e disposizione di RavePossum, **codice nostro**: tasti, Pokédex, ricorda
mosse, uova, PC e scambio mosse sono quelli di prima, cambia solo il disegno.
Nessuna opzione: il vecchio non c'è più (i suoi file grafici restano, senza `INCBIN`).

- **Grafica generata**: `summary.py <clone di RavePossum>` scrive tutto
  `graphics/summary_screen/bw/`. Non ritoccare i PNG a mano. I numeri delle tile
  che mette il gioco (pallini, barre, cuori) sono fissi: `TILE_*` in cima al `.c`.
- **Palette**: `SummaryScreen_GetPalettes` dal kit; pal 0 pagina (`PSS_COLOR_*`), 1
  barra PS, 2 barra ESP, 3 cuori (la pagina con altri `FILL`), **6 testo**: il kit con
  8 rosso, 9 blu, 13-15 PP (entry che qui nessun disegno usa). COLOR e DARK UI non
  vogliono altro. Contrasto: `test/summary_screen.c`.
- **Etichette (`LABEL`) e carta (`PAPER`) sono entry diverse**: nell'originale erano la 1,
  e allo scuro le scritte sparivano.
- **BG**: 0 testo, 1 riquadro della mossa, 2 pagina, 3 quadretti (fermi). Le
  pagine sono tilemap in RAM: si cambia buffer a metà mosaico (`PssScroll`).
- **La barra PS legge il Pokémon**, non `summary.currentHP`: con R/L lì ci sono IV o EV.
- **L'ombra è uno sprite senza grafica sua**: copia tile e matrice del ritratto a ogni
  fotogramma (`SpriteCB_MonShadow`). Chi distrugge il ritratto mette `SPRITE_NONE`.
  Il ritratto è a destra, quindi **non** specchiato (`data[1] = TRUE`).
- **`HidePageSpecificSprites` non nasconde il cursore**: fra le due pagine mosse resta.
  Prima lo riaccendeva il lampeggio, che non c'è più.
- **Il ricorda mosse usa questa grafica** (`SummaryScreen_GetMovesGfx`,
  `_LoadPalettes`, `_DrawContestHearts`): chi la cambia guarda anche lui.
- **Cambio Pokémon**: gli sprite rifatti a metà (`Task_ChangeSummaryMon`) nascono già
  nascosti fuori dalla loro pagina: `SetInfoPageIcons` arriva due fotogrammi dopo (#331).
- **Testata**: `GetHeaderHint` dice solo un tasto che lì funziona adesso; con lo
  stesso controllo di `Task_HandleInput`. Chi cambia un tasto cambia entrambi.
- **Descrizioni**: `SummaryScreen_BreakText` le rispezza in `FONT_SMALL`.
  `BreakStringNaive` (upstream) dalla seconda riga dimentica uno spazio: per questo la
  larghezza gliene toglie uno. Mosse 114 px x 4, abilità 178 x 2, uovo 208 x 2 + 2.
- **"HM moves can't be forgotten" non è raggiungibile** (`P_CAN_FORGET_HIDDEN_MOVE`
  TRUE): si prova solo forzando `CanReplaceMove`.
- Heap in lotta con la squadra SwSh: minimo libero 18 KB (prima 8,8).
