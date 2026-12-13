---
paths:
  - "src/ui_theme.c"
  - "include/ui_theme.h"
  - "src/text_window.c"
---

# Tema COLOR (Oro / Argento / Cristallo)

Piano chiuso/aperto in `docs/plans/ui-theme.md` (decisioni D1-D10, verifiche per
fase). Qui solo la mappa e le trappole; **le entry di ogni schermata stanno
nella regola dell'area** (colonna "Dove").

## Come funziona

- Opzione `COLOR` = 2 bit `uiTheme` in `ExtraOptions` (`include/global.h:373`),
  zero = DEFAULT, niente migrazione. Voce `ITEM_GENERAL_UI_THEME`
  (`option_menu.c:58`, subito dopo DARK UI).
- **Si legge solo con** `GetUiThemeColors()` (`ui_theme.c:91`): le 8 colonne
  del tema nel modo chiaro/scuro corrente, **`NULL` con DEFAULT**. Nessuna
  schermata legge i bit da sé; `GetUiTheme()` (`ui_theme.c:86`) solo per
  sapere *quale* tema (es. rubino con Oro).
- Tabella `sUiThemeColors[tema][scuro][ruolo]` (`ui_theme.c:14`): i ruoli
  (`UI_COLOR_*`, `ui_theme.h`) sono **significati**, non indici. Ogni schermata
  elenca `UI_THEME_ENTRY / UI_THEME_MIX` (entry → ruolo) **contate sui suoi
  `.4bpp`** (CLAUDE.md §2) e le applica con `ApplyUiThemeEntries`
  (`ui_theme.c:110`) o, su una palette già caricata,
  `ApplyUiThemeToLoadedBgPalette` (`:118`). Sfumature fra due ruoli:
  `MixUiThemeColor` (`:100`, ottavi).
- **DEFAULT è il gioco di prima, anche con DARK UI**: ogni funzione del tema
  deve far niente (o ciò che faceva lo scuro) con `NULL`. Una schermata che non
  ha mai avuto un look scuro (PC) non deve scurirsi con DARK UI+DEFAULT.

## Dove

| Area | Punto d'ingresso | Regola |
| --- | --- | --- |
| Dialoghi, targhetta, cartello, cornice TYPE 1 e 21, Sì/No, menu | `ApplyUiTheme{Text,MessageBox,Signpost,WindowFrame}Palette` (`text_window.c:210,220,240,260`) | `dark_ui.md` §COLOR |
| Box GBC (FRAME TYPE 21) | `LoadMessageBoxGfx` (`text_window.c:302`), `WINDOW_FRAME_GBC` | `dark_ui.md` |
| Lotta, healthbox, shiny rubino | `ApplyUiThemeBattlePalettes` (`battle_bg.c:171`), `ApplyUiThemeHealthboxPalettes` (`battle_gfx_sfx_util.c:428`) | `battle_ui.md` |
| Menu a striscia, borsa, libro missioni | `sStripThemeEntries` (`strip_start_menu.c:342`), `LoadBagThemePalette` (`item_menu.c:532`), `sQuestThemeEntries` (`quest_book.c:145`) | `strip_menu.md`, `bag.md`, `quest_book.md` |
| Squadra, summary | `ApplyUiThemePartyMenuColors` (`swsh_party_menu.c:1537`), `LoadUiThemeSummaryPalettes` (`pokemon_summary_screen.c:1737`) | `dark_ui.md`, `party_menu.md` |
| Pokédex, opzioni, sfide, DexNav, ricorda mosse | `ApplyDexThemeToBgPalettes` (`pokedex_plus_hgss.c:1211`), `ApplyUiThemeOptionMenuPalettes` (`ui_theme.c:172`), `ApplyDexNavGuiTheme` (`dexnav.c:214`) | `pokedex.md`, `dark_ui.md`, `dexnav.md` |
| PC (solo dialoghi) | `ApplyStorageUiTheme{Text,Frame}` (`pokemon_storage_system.c:988,994`) | `pc_box.md` |

Fuori per scelta (D8/D10): Pokégear, mappa del Volo, Trainer Card, sfondi dei
box, barre HP/EXP, tipi, genere, icone, sprite.

## Trappole

- **Una entry, due disegni**: contare *tutti* i disegni che la usano prima di
  tematizzarla (barra HP, popup abilità, summary pal 6 entry 8): `battle_ui.md`.
- **Una box è la cornice di una palette attorno a una finestra di un'altra**:
  il tema lo applica chi carica *entrambe* le metà.
- **Con un tema la borsa ignora il genere** (D2); con DEFAULT il genere resta.
- **TYPE 2-20 restano le loro** (D3): col tema cambia solo l'interno (entry 14).
- Un tema scuro in cui `FRAME_DARK` è quasi il fondo perde il filo esterno di
  TYPE 21: scelta nota, non un bug.
- **Banco di prova per l'emulatore**: un `const u8` letto dal codice viene
  ripiegato dal compilatore; per patchare byte della ROM serve `const volatile`.
  E `make … | grep " error "` non vede `error:` (usa `grep -E "error|ROM:"`).
