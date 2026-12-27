---
paths:
  - "src/battle_interface.c"
  - "src/battle_bg.c"
  - "src/battle_panel.c"
  - "include/battle_panel.h"
  - "src/battle_healthbox.c"
  - "include/battle_healthbox.h"
  - "src/battle_gfx_sfx_util.c"
  - "src/battle_controller_player.c"
  - "src/battle_message.c"
  - "include/battle_interface.h"
  - "src/battle_gimmick.c"
  - "src/type_icons.c"
  - "include/type_icons.h"
  - "graphics/battle_interface/**"
  - "graphics/types/**"
  - "graphics/text_window/**"
---

# UI di lotta: palette, tema scuro in lotta, icone dei tipi

Tema scuro fuori dalla lotta: `dark_ui.md`. Racconto delle misure: `docs/claude/battle-ui-history.md`.

## Pannello in basso (`battle_panel.c`, stile nuovo con ogni FRAME TYPE)

Messaggi, comandi, mosse, PP e tipo, Sì/No, livello, MOVE INFO: colori di
`UiKit_GetPalette` (otto combinazioni), nessuna palette scura a parte.

- **La pagina è `UI_KIT_LINE`, non la 0**: qui la 0 è trasparente e lascia
  vedere la lotta. Vale anche per `BattlePutTextOnWindow` e per chi carica la box
  fuori dalla lotta (evoluzione, scambio, schiusa: `LoadBattlePanelPalette`).
- Palette BG: 0 pannello, 1 cornice dell'utente (solo il giudizio dell'Arena), 5
  PP/tipo/Arena/VS, 13 icona del tipo; 2-4 sfondo, 6 VS, 8-11 effetti. Libere: 12, 14, 15.
- **Le finestre del pannello dividono un solo buffer** (`B_WIN_PANEL_BUFFER`,
  `BorrowWindowBuffer`): lo heap in lotta è agli sgoccioli e un `Alloc` che fallisce
  è un `assertf`. Il pannello che si apre riscrive quello di prima: chi ne chiude uno
  ridisegna l'altro. Liberi 20,3 KB (erano 13,8), misurati in singola e doppia.
- La box (`kit/textbox.png`, `textbox_map.bin`) la genera
  `docs/plans/ui-restyle-2/battle_textbox.py`: i numeri di tile cambiano, non
  scriverne a mano nel codice (l'Arena lo faceva).
- Le animazioni scrivono sulle tile di BG0 da 0x200 in su.
- Segno dell'efficacia, PP e icona si disegnano da soli: durante la scelta del
  bersaglio si ridisegna **solo** il segno.
- `DUMMY_WIN_TEMPLATE` non ha indice: va dopo l'indice più alto della tabella.

## Barre della vita (`battle_healthbox.c`, sola grafica: D1 di `ui-restyle-2`)

Due sprite per riquadro e **una palette** (`enum HealthboxColor`). Pagina, testi,
barra, esperienza, segni e stato sono dipinti sulle tile dei due sprite; **quando**
ridisegnare lo decide `battle_interface.c`. Geometria: `gHealthboxLayouts`.

- La seconda riga si divide: Ball, stella, stato, poi la barra in ciò che resta
  (`hMain_BarLeft`). Chi cambia segni o stato chiama `UpdateHealthboxMarks`, che
  ridisegna anche la barra da `hOther_ShownHp`, non dal Pokémon: può essere a metà discesa.
- OBJ VRAM non accetta scritture di un byte: `FillRow` lavora a u32.
- Il printer degli sprite **perde la prima lettera** di un testo che comincia oltre
  il primo sprite: `PrintText` lo fa partire dal secondo.
- Cambi forma a uno sprite già creato? Richiama `CalcCenterToCornerVec`, o sta 16 px più giù.
- **Larghezza**: al massimo 105 px a metà bordo, come le vecchie (#334, test). Targhette, gimmick e
  barra ESP seguono `edge` da sole; ESP e nome del giocatore vogliono `edge` + 4.
- "Lv" è `CHAR_LV`: `CHAR_LV_2` in FONT_SMALL di HnS è vuoto.
- Entry 5 (`HEALTHBOX_BASE`) è anche l'ombra sotto l'avversario e la barra delle Ball della
  squadra (`battle_sprites.py`); 10 e 11 sono i DYNAMIC_COLOR dei segni ♂♀ (`strings.c`);
  12-15 il fondo dello stato, una per lottatore.
- **Shiny**: pagina di un altro colore pieno (oro; bronzo in scuro; rubino con COLOR
  Oro). Una sfumatura vicina a quella normale non si nota (#146).
- Al level-up il box prende una copia della palette; `RestoreHealthboxPalette` ridà quella
  giusta (#80). Il lampo è sulla pagina (argomento 1 in `battle_anim_scripts.s`).
- **Palla tenue col TcloneR** (#221): un pixel sì e uno no; con gli allenatori la
  stella non c'è (`GetHealthboxMarks`, `trainer_catch.md`).
- `unusedBattleUI` (`global.h`): il bit della vecchia opzione, può essere 1. I `.png` di
  GEN 3 e GEN 4 restano per il sync, fuori dalla ROM.

## Popup abilità, tab R, MOVE INFO, Ball della squadra

Tutti con la palette dei riquadri (`TAG_HEALTHBOX_PAL`): **chi se ne va libera le sue tile,
mai la palette** (`DestroySpriteAndFreeResources` la toglierebbe ai riquadri).

- Popup: due sprite dipinti come i riquadri (`Healthbox_DrawPopUp*`), il secondo in
  `oam.affineParam`.
- Tab R: due disegni nello stesso foglio, senza e con le frecce (`ShowLastBallArrows`). R e
  START sono disegnati: cambiando i tasti in `config/battle.h` si ferma la build.
  Ball al centro della pagina: misure in `battle_interface.h`, disegno nello script, test.
- I `.png` di `kit/` li genera `docs/plans/ui-restyle-2/battle_sprites.py`.
- Pulsante delle gimmick: `GetGimmickTriggerRest`, dalla geometria del riquadro. La entry 1
  della sua palette (la targhetta) è `HEALTHBOX_BASE`.

## Tipi degli avversari (`src/type_icons.c`)

- Targhette 32×16 che proseguono il bordo obliquo; posizione da `GetTypeTagRest`. Per ogni
  tipo due disegni (sopra e sotto): undici righe più in giù il gradino cade diversamente.
  Li genera `type_tags.py` da `graphics/types/*.png`; la entry 15 è il bordo del riquadro.
- Riquadro subpriority **1**, targhette 255 e 254: escono da sotto il riquadro.
- Lo sprite copia solo il suo disegno e resta con `animPaused`: con la sola `animEnded`
  legge oltre l'animazione vuota e sporca la VRAM.

Icone 32×16 di tipi e gare (`graphics/types/*.png`, di missiri): una palette
per tutte, i tre `move_types_N.pal` identici (`paletteNum` 13-15 resta valido);
`none`/`stellar` = `mystery`. Ricorda mosse e DexNav seguono solo COLOR.

Il tema COLOR (Oro/Argento/Cristallo) ha la sua mappa in `ui_theme.md`.
