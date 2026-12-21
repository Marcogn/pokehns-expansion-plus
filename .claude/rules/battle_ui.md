---
paths:
  - "src/battle_interface.c"
  - "src/battle_bg.c"
  - "src/battle_gfx_sfx_util.c"
  - "src/battle_controller_player.c"
  - "src/battle_message.c"
  - "include/battle_interface.h"
  - "src/type_icons.c"
  - "include/type_icons.h"
  - "graphics/battle_interface/**"
  - "graphics/types/**"
  - "graphics/text_window/**"
---

# UI di lotta: palette, tema scuro in lotta, icone dei tipi

Tema scuro fuori dalla lotta: `dark_ui.md`. Racconto delle misure: `docs/claude/battle-ui-history.md`.

## Una entry, due significati (esempi della regola del §2 di CLAUDE.md)

Succede di continuo. Esempi reali trovati in questo repo:

- palette del popup abilità: entry 7 è **sia** il pannello del popup **sia** la R
  del tab della ball → risolto spostando i pixel del tab su una entry libera (9);
- entry 5: sul tab MOVE INFO è la didascalia (va chiara), sul tab della ball è la
  lettera R (va scura) → il remap va fatto **per foglio**, non globale;
- barra HP entry 2: binario della barra (scuro) **e** metà bianca della ball di
  cattura (chiara) → remap solo su quell'elemento, con entry di destinazione
  **diversa per skin** (9 su gen4, 1 su gen3).

Prima di scurire/schiarire una entry, controlla **tutti** i disegni che la usano.

**Palla tenue col TcloneR** (#221, `TryAddTClonerCaughtIndicator`): retino sui
pixel (`FadeBallCaughtRow`), nessuna entry nuova; in lotta con allenatori la
stella shiny non c'è mai stata. Dettagli: `trainer_catch.md`.

## Mappa del tema scuro

Per non ri-scoprirla. Accessore unico: `IsDarkUiEnabled()` (`include/option_menu.h`).

| Cosa | Dove | Note |
| --- | --- | --- |
| Box messaggio, prompt azione | BG pal 0, entry 15 (fondo), 6 (ombra), 7/9–14 (bordo) | `ApplyDarkBattleUiPalettes()` in `battle_bg.c` |
| Box comandi, mosse, sì/no | BG pal 1 entry 14 (interno cornice) + BG pal 5 entry 8 | tutte e 20 le cornici in `graphics/text_window/` hanno l'interno sulla entry 14, bianca |
| Testo dei box comandi | BG pal 5: fg 14, ombra 13, fondo 8 | entry 8/9/10 di `text.gbapal` sono nere e inutilizzate |
| Cursore ▶ | BG pal 13 (`BATTLE_COMMAND_PAL_NUM`) | i tile 1 e 2 del textbox hanno lo sfondo sulla entry 1, che deve restare bianca per il testo |
| Healthbox / barra HP / shiny | palette sprite in `battle_gfx_sfx_util.c` | 4 palette per skin: normale, shiny, scura, shiny scura |
| Popup abilità + tab R e MOVE INFO | `sDarkAbilityPopUpPalette*` in `battle_interface.c` | palette condivisa fra tre disegni: attenzione |
| Simboli di efficacia accanto ai PP | stringhe in `MoveSelectionDisplayMoveEffectiveness` (`battle_controller_player.c`) | hanno il colore incorporato: solo l'highlight va da 14 a 8 |

Tutti i punti che ricaricano `gBattleTextboxPalette` su BG pal 0 chiamano subito dopo
`LoadBattleMenuWindowGfx()`, quindi gli override vivono solo lì dentro.

**Differenza voluta rispetto a Soulgold:** SG tiene chiara la healthbox shiny anche
in tema scuro e per farlo riscrive i pixel di ogni sprite della barra HP. Qui vanno
scuri tutti i box insieme, così la palette della barra è uno scambio secco e nessuno
sprite ha stato per-sprite che possa restare sbagliato dopo un cambio.

**Shiny scura (#78, #146)**: corpo **bronzo scuro** `RGB(12,8,2)` / `(10,6,1)`
(entry 2 e 4 in Gen 3, 2 e 3 in Gen 4) e l'oro sul bordo. Un oro pieno sotto
testo bianco dava 2,2:1; il corpo quasi nero di #78 (`RGB(6,5,3)`) non si
distingueva da un box normale (#146: "due righe d'oro"). Ora testo bianco 9,1:1
sul corpo, misurato sui pixel dello schermo; scelta dell'utente fra tre render
(`docs/plans/open-issues-1-146/`). Gen 3:
anello esterno 7, angoli 5 e 8 (7 è anche un pezzo della cornice dell'esperienza,
8 il contorno della stellina), coda diagonale 6 d'oro scuro; 3 resta scura, è
l'ombra del testo. Gen 4: oro
sulla 4 (riga sotto il bordo alto e in fondo), **non sulla 1**: è il contorno ma
anche l'ombra del testo scuro (`sDarkHealthBoxTextColorGen4`). Indici contati sui
`.4bpp` di `hns/` e `gen4/` (singola e doppia usano gli stessi): i `.png` hanno
indici diversi. Render fedele: dump di VRAM/OAM/palette in lotta ridisegnato con
la palette da provare (coincide pixel per pixel con lo screenshot).

## COLOR in lotta (piano `ui-theme`, fase 4)

Sopra la palette del modo (chiaro o scuro), liste `UiThemeEntry` (entry → ruolo,
`ApplyUiThemeEntries`, `ui_theme.c`): `battle_bg.c` (pal 0 box: 1 testo, 6 ombra,
9/10/13/15 + angoli 11/12/14; pal 1 = `ApplyUiThemeWindowFramePalette`; pal 5
solo le tre entry del modo, 14/13/15 o 8/14/13), healthbox in
`battle_gfx_sfx_util.c` (buffer EWRAM ricostruiti a ogni
`GetHealthBoxHealthBarPalettes`, quindi anche al level-up), popup e tab in
`GetAbilityPopUpPal` (`battle_interface.c`). Barra HP: non toccata (D10).

- **Cursore**: con un tema anche il chiaro lo disegna dalla pal 13
  (`UseBattleCommandCursorPal`), perché la entry 1 della pal 0 diventa il
  testo del tema. Una chiamata nuova che disegna il cursore usa quella.
- **Gen 3 entry 6** è anche tutta l'ombra sotto l'avversario
  (`enemy_mon_shadow.4bpp`): resta scura (`FRAME_DARK`→`FRAME` 3/8), mai
  `FRAME` pieno (ombra chiara). Gen 4: l'ombra è la entry 1 (contorno).
- Shiny: con Oro **rubino** (`sRubyShinyColors`, stesse liste della box
  normale sulla base normale del modo); Argento e Cristallo = shiny di oggi.
  In scuro il corpo è `RGB(17,4,8)`/`(14,3,6)`, luminanza ~3 volte il
  `#302818` del box Oro scuro (13/12: con `#581828` l'utente non li
  distingueva; stessa lezione di #146), testo 7,6:1.
- Descrizione della mossa: niente più eccezione, la cornice (tema) e la pal 5
  (tema) hanno lo stesso fondo.

**Level-up (issue #80)**: l'animazione presta al box una copia della palette e
`FreeHealthboxPalsForLevelUp` (`battle_anim_throw.c`) rimetteva sempre
`TAG_HEALTHBOX_PAL`; ora `RestoreHealthboxPalette(battler)` ridà quella giusta.
Misurato: 8 campioni col box normale fra Lv 9 e Lv 10 prima, 0 dopo.

**FRB (issue #75)**: la sesta riga di `gen4/status*.png` era una seconda BRN;
ridisegnata a indici (F, R dalla riga FRZ, B dalla BRN). Gen 3 e i menu
(squadra, summary) avevano già FRB.

**Attenzione alle stringhe con i colori incorporati.** `gText_BattleYesNoChoice` e
`gText_BattleSwitchWhich` avevano `{BACKGROUND}`/`{TEXT_COLORS}` dentro il testo, che
scavalcano il colore scelto da `BattlePutTextOnWindow`. In Soulgold quelle stringhe
sono testo puro. Se una finestra resta chiara pur essendo nella lista di
`IsDarkBattleCommandWindow`, guarda prima la stringa.


## Icone dei tipi in lotta

`src/type_icons.c` c'era, con `B_SHOW_TYPES` su `SHOW_TYPES_NEVER`. Una feature
sempre spenta ha dati posizionali di default di expansion (`sTypeIconPositions`
era così). La healthbox ha subpriority **1**, le icone **255**: ciò che si
sovrappone alla box finisce *dietro* e non si vede.

- Misura: `import` + `convert -sample 240x160!` dà il framebuffer 1:1, `txt:-`
  stampa i pixel. In singola il bordo sinistro della box è a **x 12**, il destro
  a **x 101**; lo sprite è largo 8 e la x è il **centro** (riposo 7).
- **Disposizione**: singola a **sinistra** (`{17, 26}`, la slide toglie 10),
  doppia a **destra** come SG (+66 dall'origine della box). La scaletta di 4 px
  della seconda icona vale solo in doppia (in singola i 12 px non bastano).
- L'arte (`graphics/types/battle_icons*.png`) è identica a SG ed è
  **asimmetrica**. `ShouldFlipTypeIcon` specchia solo in doppia
  (`UseDoubleBattleCoords`): la regola vera è "da che parte della healthbox sta
  l'icona". In singola le direzioni di `GetTypeIconSlideMovement` /
  `GetTypeIconHideMovement` sono speculari a SG, ed è corretto.
- `tHorizontalPosition` (`data[4]`, `type_icons.h`): la slide si aggancia alla x
  di riposo del **singolo sprite**, o l'indent di 4 px viene riassorbito.
  `type_icons.c` differisce da SG solo per la tabella e `tHideIconTimer = 0`.

Icone 32×16 di tipi e gare (`graphics/types/*.png`, di missiri): una palette
per tutte, i tre `move_types_N.pal` identici (`paletteNum` 13-15 resta valido);
`none`/`stellar` = `mystery`. Ricorda mosse e DexNav seguono solo COLOR.

Il tema COLOR (Oro/Argento/Cristallo) ha la sua mappa in `ui_theme.md`.
