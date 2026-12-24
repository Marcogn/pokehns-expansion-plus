---
paths:
  - "src/item_menu.c"
  - "src/item_menu_icons.c"
  - "graphics/bag/**"
---

# Borsa: icone nella lista

- **Le icone blittate nella lista della borsa: la palette del tema è la
  trappola.** `WIN_ITEM_LIST` usa **BG pal 1** ed è riempita con `PIXEL_FILL(0)`.
  Quella palette **cambia col tema**, e cambia solo in parte. Misurata da
  `graphics/bag/soulgold/menu_male.gbapal` e `menu_male_dark.gbapal`:

  | entry | chiaro | scuro | |
  | --- | --- | --- | --- |
  | 0 | — | — | trasparente: si vede la borsa dietro |
  | 1 | **nero** | **bianco** | è `TEXT_COLOR_WHITE`, il colore del testo |
  | 2, 3, 6, 7, 8 | chiari | scuri | cambiano |
  | 4, 5, 9, 10, 11, 12, 13, 14, 15 | uguali | uguali | **fissi nei due temi** |

  Quindi: un pixel sull'indice **1** si inverte col tema, uno su **11** o **15**
  no. Due bug distinti, stessa radice:
  - **badge `SEL`** (allora `select_button*.png`, oggi `select_slots.png`): i 154 pixel di sfondo
    stavano sull'indice **10**, opaco, e in tema scuro erano un rettangolo
    bianco. In Soulgold stanno sullo **0**. Rimappato 10 → 0: il badge si fonde
    con la lista, e il contorno (indice 1) esce bianco su scuro e nero su
    chiaro, leggibile in entrambi;
  - **badge `HM`** (`graphics/bag/hm.png`): qui il rimappaggio 10 → 0 **non
    basta**, ed è stato il mio errore: quei 36 pixel sono solo gli **angoli
    arrotondati**. Il riquadro vero sono i **162 pixel sull'indice 1**, cioè il
    piatto del badge, che per forza si inverte col tema — nero in chiaro,
    bianco in scuro. **Soulgold ha esattamente lo stesso difetto**
    (`0:36, 1:162, 11:32, 15:26`, identico): non c'era niente da portare, la
    soluzione andava inventata. Piatto spostato sull'indice **11** (viola) e
    ombra delle lettere sulla **15** (rosa), entrambe fisse: badge viola con
    "HM" rosa, **identico nei due temi**. La rimappatura va fatta in **un solo
    passaggio** con un dizionario `{1: 11, 11: 15}`, non in due sostituzioni in
    fila, o il piatto nuovo finisce anche lui sul 15.

  Metodo che ha risolto e che vale la pena rifare: dumpare la `.4bpp` come
  **mappa di indici** (16×16 di cifre esadecimali) e renderizzarla offline con
  le `.gbapal` vere dei **due** temi affiancate. Dieci secondi, e si vede subito
  quale indice è il riquadro. Solo i `.png` sono tracciati: i `.4bpp` li genera
  la build.

## REGISTER e badge `SEL` (ruota di SELECT, piano `item-wheel-weather`)

- `graphics/bag/select_slots.png`: 8 badge 24x16 in colonna, nell'ordine dei posti
  (su, destra, giù, sinistra), poi gli stessi quattro in rosso per quello che usa il
  tocco. Indici 0, 1, 13 (blu) e 5 (rosso): 5 e 13 sono fissi nei due temi.
- REGISTER apre `ITEMWIN_REGISTER` (14x8, `baseBlock` 0x21D come gli altri menu
  contestuali: mai aperti insieme) e `Task_ChooseRegisterSlot` legge la croce.
- I posti si leggono solo con le funzioni di `item.c` (`GetRegisteredItem`,
  `FindRegisteredItemSlot`): sono sparsi fra SaveBlock1 e SaveBlock3.

## COLOR (piano `ui-theme`, fase 5)

Con un tema `LoadBagThemePalette` (`item_menu.c`) parte dalla palette
**maschile** del modo (D2: il genere non conta) e ritinge solo le entry di
sfondo della **pal 0** (1 pannelli, 2/3/6/8 stelle e linee, 4 bordi, 7/9
contorni, 10 cielo). **Pal 1 (lista, testo, badge `SEL`/`HM`) e le entry 11-15
non si toccano**: sono quelle di questa pagina. Gli indicatori di tasca del
tema scuro (pal 10/11) restano com'erano: usano solo le entry 1 e 9, e la 0 di
una palette BG diversa dalla 0 è sempre trasparente (scriverla non cambia nulla).

- **Puntini di tasca in chiaro + COLOR** (#212, `LoadBagThemedPocketIndicatorPalettes`
  in `item_menu.c`): sono celle di tilemap sulla **pal 0** (tile `0xC`/`0x34`,
  inchiostro = entry 9, centro dell'attivo = entry 1) sopra il cielo (entry 10).
  Il tema COLOR ritinge 9 e 10 con lo stesso colore (`FRAME_DARK`): puntini
  invisibili (misurato in emulatore: inchiostro == cielo). Ora usano le pal
  10/11 del tema scuro (nessun'altra cella le usa), qui tinte da `FRAME` (inattivo)
  e `FRAME_LIGHT`/`BG` (attivo): contrasto 3,6-4,9 sul cielo. Chiaro senza COLOR
  resta sulla pal 0 (contrasto basso ma voluto da prima), scuro invariato.
  `DrawPocketIndicatorSquare` sceglie la palette con `IsDarkUiEnabled() ||
  GetUiThemeColors() != NULL`: le due condizioni vanno tenute uguali a quelle
  del caricamento in `LoadBagMenu_Graphics`.
