# Piano: icone dei tipi Gen 8 e negozio di Mudskip (Team Aqua's Asset Repo)

**Stato (21/12): chiuso, fasi 1 e 2 fatte (#239, #241); resta il merge della PR di chiusura `plan/gen8-ui` → `master` (utente).** Branch: `plan/gen8-ui`. Chiude #214.

## 1. Cosa si fa

1. **Icone dei tipi in stile Gen 8** (di *missiri*) al posto delle icone 32×16 di `graphics/types/`, **contest compresi** (BTY/COL/CUT/SMT/TGH). Si vedono ovunque si vedono già oggi: riassunto (tipi del Pokémon, mosse, categorie di gara), Pokédex HGSS, DexNav, ricorda mosse. Nessuna schermata nuova.
2. **Negozio di Mudskip**: la schermata d'acquisto usa il pannello del Team Aqua's Asset Repo e uno **sfondo a scorrimento** al posto della vista della mappa. È **scuro** col tema scuro e **chiaro** (palette ricavata) senza.

## 2. Decisioni prese (utente, 21/12)

| # | Decisione |
| --- | --- |
| D1 | **Un piano per le due grafiche del Team Aqua's Asset Repo**, con le fasi condensate (l'utente ha poco utilizzo: niente fasi di sola documentazione, revisione solo alla chiusura). |
| D2 | **Le icone sostituiscono le vecchie**, contest compresi (#214: "simboli al posto dei nomi" è risolto così, perché le icone nuove hanno simbolo e sigla). Le scritte dei tipi in lotta (`gTypesInfo[].name`) restano testo. |
| D3 | **Negozio: scuro e chiaro.** Scuro con `IsDarkUiEnabled()`, chiaro altrimenti, con una palette ricavata ricolorando quella di Mudskip (render da far approvare all'utente in fase). Le tinte COLOR (`ui_theme.md`) restano fuori: il negozio segue solo chiaro/scuro. |
| D4 | (21/12, in fase 2) Col tema scuro il negozio è scuro **tutto**: anche descrizione, soldi/BP, quantità, Sì/No e messaggi, non solo il pannello di Mudskip. Palette chiara: candidata B (pesca/crema). |

## 3. Fatti verificati (21/12, `master` 5ca9f74f)

**Sorgente.** `Pawkkie/Team-Aquas-Asset-Repo`, commit `9268618`. Il README di radice dice che gli asset sono **liberi da usare e modificare, con credito all'autore**. Nel `CHANGELOG.md` e nel README vanno citati *missiri* (icone) e *Mudskip* (negozio), più il repository.

**Icone** (`User Interface/missiri/Gen 8 Type Icons/`):
- 24 PNG 32×16 indicizzati (16 colori), **con gli stessi nomi** di `graphics/types/`: 18 tipi (incluso `mystery`) e 5 categorie di gara (`contest_*`). Mancano **`none.png` e `stellar.png`**.
- **Tutti i PNG hanno la stessa palette** e i tre `move_types_{1,2,3}.pal` di missiri sono **identici**: indice 0 = `(27,89,153)` (trasparente), corpo grigio scuro `(74,82,82)`, testo bianco. Copiare i tre `.pal` lascia validi i campi `.palette` 13/14/15 di `gTypesInfo` (`src/data/types_info.h`) e `gContestCategoryInfo` **senza toccare codice**.
- L'icona ha 2 righe trasparenti sopra e sotto (il corpo è alto circa 12 px). Le posizioni di oggi (`SetTypeSpritePosAndPal`, `src/pokemon_summary_screen.c:4922`) vanno guardate a schermo, non cambiate a priori.
- `stellar` non si vede in HnS: `P_SHOW_TERA_TYPE` è `GEN_8` (`include/config/pokemon.h:56`), quindi il riquadro del tipo Tera del riassunto (`:4955`) è spento. Oggi `none.png` è una copia di `mystery`.
- Build: `graphics_file_rules.mk:426-431` unisce i `.4bpp` di tipi e gare in `move_types.4bpp` e i tre `.gbapal` in `move_types.gbapal`, caricati da `gMoveTypes_Gfx`/`gMoveTypes_Pal` (`src/graphics.c:1802-1803`).
- Utenti di `gMoveTypes_Pal` (tutti su pal OBJ 13-15, o sul `paletteNum` passato): riassunto (`pokemon_summary_screen.c:1841`), Pokédex HGSS (`pokedex_plus_hgss.c:4736`), ricorda mosse (`move_relearner.c:1190`), DexNav (`dexnav.c:2600`).
- **Non sono queste icone**: le icone piccole del menu squadra SwSh (`graphics/party_menu/swsh/move_types.png`, 16×336, `src/data/swsh_party_menu.h:75`) e quelle accanto ai box della lotta (`graphics/types/battle_icons*.png`, `src/type_icons.c`, `battle_ui.md`). Restano come sono (§6).

**Negozio** (`User Interface/Mudskip/Shop Menu/`):
- `menu.png` 192×8 (tile), `menu.bin`, `scroll.png` 32×8, `scroll.bin`, `preview.png`. È **una sola palette** da 16 colori, condivisa da pannello e sfondo. Il README descrive il port sul `shop.c` **vanilla**: tile del pannello da 0 su BG1, sfondo a scorrimento su BG2 (`ChangeBgY(2, 96, BG_COORD_SUB)` nel VBlank), niente `BuyMenuDrawMapGraphics`, `cursorPal`/colori della lista cambiati.
- **Il `shop.c` di HnS non è il vanilla.** `graphics/shop/menu.png` è 232×8 contro 192×8 (ci sono tile in più). C'è l'icona BP (`gShopMenuBP_Gfx`, `src/graphics.c:1871`). Il negozio di Kurt usa `WIN_BERRIES` (`shop.c:1737`). La palette va in `SHOP_MENU_PALETTE_ID`, che **dipende dal layout** (6 per HnS, `shop.c:56`). Il port si fa a mano, non applicando il diff del README.
- `BuyMenuInitBgs` (`shop.c:1704-1706`) usa tre buffer di tilemap per la vista della mappa, che è disegnata da `BuyMenuDrawMapGraphics` (`:1795`). Le tile vanno in VRAM a `0x3A0` (`:1725`).
- **Trappola già nota** (`dark_ui.md`): il negozio ricarica la pal 15 chiara (`shop.c:1740-1743`) perché la lista è stampata sul pannello chiaro. Con il pannello scuro questa riga e i colori del testo (`sShopBuyMenuTextColors`, `:1165`) vanno rifatti per tutti e due i temi.

## 4. Spazio misurato

- **ROM**: `master` 5ca9f74f, CI run 50751808797: **32.223.556 / 33.554.432 byte (96,03%), 1.330.876 liberi**. Mancano circa 660 KB all'avviso del 98%. Le icone sostituiscono file della stessa dimensione (circa 0 byte in più). Il negozio aggiunge tile e tilemap compressi, pochi KB.
- **Salvataggio**: nulla.
- **Palette**: le icone non usano slot nuovi (si riscrivono 13-15). Il negozio usa la sua palette in `SHOP_MENU_PALETTE_ID`. Sfondo e pannello devono restare sulla stessa palette o su slot BG liberi, da verificare in fase 2.
- Questa sessione non ha `arm-none-eabi-gcc`: il numero viene dal log della CI. Ogni fase lo rimisura con la sua build.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Icone Gen 8.** Copiare i 24 PNG e i tre `.pal` di missiri in `graphics/types/`. Per `none.png` e `stellar.png` si copia la nuova `mystery`: stellar non si vede (§3), se l'utente vuole un'icona sua la si disegna dopo. Controllare il centraggio dove il corpo alto 12 px si vede spostato. `CHANGELOG.md` con il credito e una riga in `battle_ui.md` o `dark_ui.md` (dove sono le icone). | **Sonnet 5.5** | Build verde. Screenshot (emulatore, misurati in pixel) di riassunto (pagina info con due tipi, pagina mosse, pagina gare), Pokédex HGSS, DexNav e ricorda mosse, **in tema chiaro, scuro e una tinta COLOR**. Nessun pixel di colore vecchio nelle icone: si confronta la palette OBJ 13-15 letta dalla RAM con il `.pal` nuovo. **Senza `.srm`** (basta una partita nuova con il debug, R+START). |
| 2 | **Negozio di Mudskip, poi chiusura.** Port a mano sul `shop.c` di HnS (§3). Palette chiara ricavata dalla scura, con il render offline mostrato all'utente **prima** di scriverla (CLAUDE.md §2). Tema scelto con `IsDarkUiEnabled()`. Negozi normale, di Kurt e a BP. `CHANGELOG.md`, `dark_ui.md` e la regola sui negozi in `field.md`. Poi **`/code-review` medium sull'intero diff del piano**, ROM da 32 MB consegnata e PR `plan/gen8-ui` → `master`. | **Opus 5.5** | Build verde e CI verde con la % di ROM annotata. Screenshot di acquisto, quantità, conferma e uscita, in **tema chiaro e scuro**, per un Market, per Kurt e per un negozio BP. Uscendo, la mappa e la casella di testo sono intatte (pal 15, `dark_ui.md`). La lista scorre (frecce) e lo sfondo si muove. `/code-review` senza punti bloccanti aperti. **Senza `.srm`.** |

## 6. Scartato, e perché

- **Applicare il diff del README di Mudskip così com'è**: è scritto per lo `shop.c` vanilla e HnS ha tile, finestre e palette in più (§3).
- **Tinte COLOR per il negozio**: escluse dall'utente (D3). Restano possibili in seguito, sulla mappa di `ui_theme.md`.
- **Icone piccole del menu squadra SwSh e icone della lotta**: sono altri disegni (16×16 e quelle di `type_icons.c`), e missiri non le fornisce. Cambiarle vorrebbe dire disegnarle: fuori da #214.
- **Simboli al posto dei nomi scritti in lotta** (`battle_controller_player.c`): le icone sono 32×16 e la finestra delle mosse non ha spazio. Non è stato chiesto (D2).

## 7. Com'è andata

### 5.1 Fase 1, com'è stata fatta (21/12)

- Copiati i 24 PNG e i tre `.pal` di missiri in `graphics/types/`; `none.png` e
  `stellar.png` = nuova `mystery`. **Nessuna riga di codice toccata.** Build
  verde, ROM 96,02% (32.219.908 B, build locale).
- Credito in `CHANGELOG.md` (2.0.6.PLUS.19, *Changed*) e README (Credits); nota in
  `battle_ui.md`.
- **Verifica (mGBA, partita nuova + debug, senza `.srm`)**: schermate guardate in
  tema chiaro, scuro e COLOR=GOLD+scuro: riassunto (info GRS/PSN, mosse, gare),
  Pokédex HGSS (INFO, STATS), DexNav (NRM/FLY), ricorda mosse (tipo e gara).
  Centraggio ok senza ritocchi. **Palette OBJ 13-15 letta dalla RAM**
  (`0x050003A0`, 3×16 colori, stub GDB) = i tre `.pal` nuovi, e diversa dai vecchi.
- Ricorda mosse e DexNav seguono solo COLOR: in scuro+DEFAULT il ricorda mosse
  resta chiaro (voluto, `dark_ui.md`). Non verificato: DexNav/ricorda mosse in
  tinta chiara COLOR (Silver); stessa palette, nessun rischio atteso.
- Trucchi di sessione: Start apre il menu a strisce sull'**ultima icona usata**,
  senza wrap; il sottomenu squadra ha 5 voci (Pokédex è la quinta) se la mossa
  ha un effetto da campo; il ricorda mosse dal debug passa dal selettore PC
  (Up Up sul tasto *Party Pokémon*) ed esige un Pokémon >Lv1; flag 0x962 (2402)
  mostra il DexNav.

**Handoff per la fase 2 (Opus 5.5).** Nulla di questa fase da rifare. Branch di
sessione da `plan/gen8-ui`. Prima di scrivere la palette chiara, render offline
da far approvare (CLAUDE.md §2). Il negozio Azalea Mart: debug warp gruppo 4,
mappa 1; Hoenn non raggiungibile dal debug.

### 5.2 Fase 2, com'è stata fatta (21/12)

- **Port a mano** sul `shop.c` di HnS: `menu.png`/`menu.bin` di Mudskip al
  posto di quelli di HnS, `scroll.png`/`scroll.bin` nuovi; via la vista della
  mappa (otto funzioni, `viewportObjects`, BG3, due dei quattro buffer: −992 B
  di ROM). Dettagli e trappole in `field.md` (negozi) e `dark_ui.md`.
- **Palette chiara**: tre candidate renderizzate in emulatore (scrivendo la
  pal 12 in RAM a negozio aperto) e mostrate all'utente; scelta **B**, i colori
  pesca/crema del negozio HnS di prima sugli stessi ruoli di Mudskip
  (`graphics/shop/menu_light.pal`, valori nel commit).
- **Decisione dell'utente in corso di fase (D4)**: col tema scuro diventa scuro
  **tutto**, non solo il pannello: riquadri descrizione/icona (pal 12 entry
  1/4/8/9, che usano solo loro: contate su `menu.bin`) e finestre standard
  (testo 15, box 14, cornice 13) con `ApplyDarkUiBoxPalettes`
  (`text_window.c`), che applica lo scuro e **mai** COLOR (D3). Per questo la
  lista resta `{0, 2, 3}` anche in scuro: la pal 15 è scura anch'essa.
- **Verifica (mGBA, partita nuova + debug, senza `.srm`)**: Azalea Mart
  (gruppo 4, mappa 1; si parla da (4,3) guardando a sinistra), Kurt e negozio
  BP vitamine (10 voci, scorre con le frecce) aperti con due `special` in
  `Debug_EventScript_Script_7/8`, **ripristinato prima del commit**. Per
  ciascuno, chiaro e scuro: lista, quantità (1 e 2-3), conferma Sì/No,
  acquisto (soldi/BP/bacche scalati), uscita. All'uscita mappa e box intatti
  (box scuro col tema scuro, Oro con COLOR=GOLD+scuro; il negozio in quel caso
  resta scuro DEFAULT). Pal 12-15 lette dalla RAM a negozio scuro aperto = i
  valori scritti. Sfondo: due screenshot a 1 s, differenza solo fuori dal
  pannello (pannello 0 pixel diversi).
- ROM 32.218.916 B (96,02%), build locale; **CI** (run 50774670845) 32.221.460 / 33.554.432 B (96,03%), verde.
- **Trappola di sessione**: un savestate fatto con una ROM non si carica con
  una ROM ricompilata se il codice dopo `shop.c` si è spostato (gioco fermo
  sulla splash, `vblankCounter` fermo). Salvare **in gioco** dopo il primo
  arrivo nel negozio: il `.sav` vale per tutte le build.

**Handoff (chiusura).** `/code-review` medium sull'intero diff del piano, PR
di fase con base `plan/gen8-ui`, poi PR di chiusura `plan/gen8-ui` → `master`
da unire con merge commit (CLAUDE.md §10).
