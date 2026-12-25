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
  **Le schermate del kit fanno eccezione** (`ui_kit.md`): DEFAULT ha lì colori suoi, chiari e scuri.
  **Eccezioni volute**, non da "riparare": Pokédex HGSS (D7, `HGSS_DARK_MODE`
  è `IsDarkUiEnabled()`, `pokedex_plus_hgss.c:62`) e fondo della squadra
  CLASSIC (`ApplyPartyMenuBgColors`, fase 6) si scuriscono anche con DEFAULT.

## Dove

| Area | Punto d'ingresso | Regola |
| --- | --- | --- |
| Dialoghi, targhetta, cartello, cornice TYPE 1, 21 e 22, Sì/No, menu | `ApplyUiTheme{Text,MessageBox,Signpost,WindowFrame}Palette` (`text_window.c:210,220,240,260`) | `dark_ui.md` §COLOR |
| Box GBC (FRAME TYPE 21) e obliqua (TYPE 22) | `LoadMessageBoxGfx` (`text_window.c`), `WINDOW_FRAME_GBC`, `WINDOW_FRAME_SLANT` | `dark_ui.md` |
| Lotta, healthbox, shiny rubino | `ApplyUiThemeBattlePalettes` (`battle_bg.c:171`), `ApplyUiThemeHealthboxPalettes` (`battle_gfx_sfx_util.c:428`) | `battle_ui.md` |
| Menu a striscia, borsa, libro missioni | `sStripThemeEntries` (`strip_start_menu.c:342`), `LoadBagThemePalette` (`item_menu.c:532`), `sQuestThemeEntries` (`quest_book.c:145`) | `strip_menu.md`, `bag.md`, `quest_book.md` |
| Palla della scelta in campo, ruota di SELECT | `sPanelThemeEntries` (`catch_panel.c`) | `catch_panel.md`, `item_wheel.md` |
| Summary, squadra classica | `ApplyPartyMenuBgColors` (`party_menu.c`), `LoadUiThemeSummaryPalettes` (`pokemon_summary_screen.c:1737`) | `dark_ui.md`, `party_menu.md` |
| Opzioni, sfide, squadra SwSh | `UiKit_GetPalette` (`ui_kit.c`), `GetSlotPalette` (`swsh_party_menu.c`) | `ui_kit.md`, `party_menu.md` |
| Pokédex, DexNav, ricorda mosse | `ApplyDexThemeToBgPalettes` (`pokedex_plus_hgss.c:1211`), `ApplyDexNavGuiTheme` (`dexnav.c:214`) | `pokedex.md`, `dark_ui.md`, `dexnav.md` |
| PC (solo dialoghi) | `ApplyStorageUiTheme{Text,Frame}` (`pokemon_storage_system.c:988,994`) | `pc_box.md` |

Fuori per scelta (D8/D10): Pokégear, mappa del Volo, Trainer Card, sfondi dei
box, barre HP/EXP, tipi, genere, icone, sprite.

## Trappole

- **Una entry, due disegni**: contare *tutti* i disegni che la usano prima di
  tematizzarla (barra HP, popup abilità, summary pal 6 entry 8): `battle_ui.md`.
- **La entry 0 non si tematizza**: `ApplyUiThemeToLoadedBgPalette` scrive
  1-15. In pal 0 la 0 è lo sfondo, e il Pokédex HGSS carica da 1: riscriverla
  dal buffer rimetteva il magenta del file nelle lettere "VU" della pagina
  CRY (trovato alla chiusura).
- **Pokédex CRY e AREA** (13/12, utente): il tasto A e il riquadro play della
  CRY usano entry 7/9/11 della pal 0, che servono anche alle fasce della
  testata: col tema le celle del tasto (BG3, x 11-16, y 9-10) passano alla
  **pal 6**, copia della 0 (`ApplyCryButtonTheme`). Le etichette DAY/NIGHT
  dell'AREA stampano su pal 0 con la croce del D-pad (indici 1/2/4 di
  `keypad_icons.png`): col tema finestra su **pal 11**
  (`LoadAreaLabelThemePalette`). Con DEFAULT nessuna delle due carica niente.
- **Una box è la cornice di una palette attorno a una finestra di un'altra**:
  il tema lo applica chi carica *entrambe* le metà.
- **Con un tema la borsa ignora il genere** (D2); con DEFAULT il genere resta.
- **TYPE 2-20 restano le loro** (D3): col tema cambia solo l'interno (entry 14).
- **Con FRAME TYPE 21 la targhetta del nome cambia anche con DEFAULT**:
  `name_box.4bpp` usa le entry 13-14 della box, che `LoadMessageBoxGfx`
  sovrascrive coi grigi GBC. Voluto (bordo uguale alla box GBC).
- Un tema scuro in cui `FRAME_DARK` è quasi il fondo perde il filo esterno di
  TYPE 21: scelta nota, non un bug.
- **Banco di prova per l'emulatore**: un `const u8` letto dal codice viene
  ripiegato dal compilatore; per patchare byte della ROM serve `const volatile`.
  E `make … | grep " error "` non vede `error:` (usa `grep -E "error|ROM:"`).
