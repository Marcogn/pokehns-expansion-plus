---
paths:
  - "src/item_menu.c"
  - "src/item_menu_icons.c"
  - "src/bag_screen.c"
  - "include/bag_screen.h"
  - "graphics/bag/**"
---

# Borsa (e lista del negozio)

Disegno in `src/bag_screen.c` col kit (`ui_kit.md`), usato da borsa (`item_menu.c`)
e negozio (`shop.c`). Storia: piano `ui-restyle` §7.6.

## Trappole

- **In lotta l'heap non regge una finestra a schermo intero** (mancavano 8296
  byte: schermata blu). Resta in memoria solo la striscia dietro la lista;
  testata, linguetta e barra si disegnano in finestre temporanee copiate in VRAM
  e tolte (`DrawStrip`). Non unirle.
- BG0/1 testo e menu (char block 0), BG2 pannello (char block 2,
  tile `BAG_TILE_*` < 768: oltre cominciano le tilemap).
- La riga scelta è bianca sulla fascia: `list_menu` la stampa come le altre, poi
  `RepaintRow` la ridipinge. Dopo `RedrawListMenu` va rifatto **e ricopiato in
  VRAM** (nel negozio restava scura).
- **L'icona 24x24 è l'angolo in alto a sinistra di uno sprite 32x32**: per
  centrarla, `x2/y2` = centro + 4 (decorazioni comprese, `decoration.c`).
- Descrizioni: si rifanno le righe sui 196 px; `JoinBrokenWords` riunisce le
  parole spezzate dal sorgente. Una parola nuova spezzata va in `sWordTails`.
- `COMPOUND_STRING` dentro una funzione ha durata automatica: non restituirne il
  puntatore.
- **Stile obliquo con ogni FRAME TYPE** in borsa e negozio: `Menu_HasSlantLook`
  (`CB2_BagMenuRun`, `CB2_BuyMenu`) abilita strisce e box dei messaggi;
  `LoadSlantWindowBorderGfx` (tile 1, **pal 14**: le strisce la vogliono lì) e
  `LoadSlantMessageBoxGfx` (tile 0xA, pal 13). Un'altra schermata che lo volesse
  va aggiunta lì e deve caricare entrambi. BUY/SELL/QUIT sul campo segue FRAME.
- Due colonne: la striscia sinistra entra nella cella accanto fino al bordo
  obliquo della destra, unica linea fra le due (`DrawStrip`).
- Una cella vuota della griglia (`ACTION_DUMMY`) o che manca non ha striscia
  (`FindBlankStrips`), e quella accanto si chiude da sé.
- **Chi ridipinge una riga usa `BagScreen_GetRowFont`**: `list_menu` stringe i nomi a
  `textNarrowWidth`, e nel negozio la riga toccata restava in `FONT_NORMAL`.
- **Una riga che rientra scorrendo la scrive `list_menu` coi colori normali**: chi ne ha di
  suoi (l'oggetto che si sposta) va ridipinto a ogni passo del cursore
  (`BagMenu_MoveCursorCallback`), non solo quando il cursore la lascia.
- Numeri della MT: `gBagMoveDataColors` (pal 12, `menu_info2`): la entry 14 come
  testo è scura quanto la barra.
- Testata **senza contatore**: la capienza è il numero di posti, non quante MT
  esistono (l'utente l'ha fatto togliere).
- I menu contestuali stanno sopra la barra; il riquadro MT la prende tutta
  (`SetTmHmPanelShown`).

## Palette della lista (pal 1)

Colori del kit, più quattro entry fisse per i badge (`BagScreen_GetRowPalette`):
**5** rosso (`SEL` del tocco), **11** viola (piatto `HM`), **13** blu (`SEL`),
**15** rosa (lettere `HM`). Le `.4bpp` dei badge usano **indici**: un pixel sulla
1 diventa il bianco del kit, sullo 0 è trasparente. Per capirne uno, dumpare la
mappa di indici e renderizzarla con la palette vera.

## REGISTER e badge `SEL` (ruota di SELECT, piano `item-wheel-weather`)

- `graphics/bag/select_slots.png`: 8 badge 24x16 in colonna, nell'ordine dei posti
  (su, destra, giù, sinistra), poi gli stessi quattro in rosso per quello che usa il
  tocco. Indici 0, 1, 13 (blu) e 5 (rosso).
- REGISTER apre `ITEMWIN_REGISTER` (14x8, `baseBlock` 0x21D come gli altri menu
  contestuali: mai aperti insieme) e `Task_ChooseRegisterSlot` legge la croce.
- I posti si leggono solo con le funzioni di `item.c` (`GetRegisteredItem`,
  `FindRegisteredItemSlot`): sono sparsi fra SaveBlock1 e SaveBlock3.
- **Zaino all'80%** (`BAG_SPRITE_SCALE`): `StartSpriteAffineAnim` riparte da 256, quindi ogni
  animazione affine dello zaino comincia con un frame assoluto a quella scala.
