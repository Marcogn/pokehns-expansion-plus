---
paths:
  - "data/scripts/field_move_scripts_hns.inc"
  - "data/scripts/obtain_item.inc"
  - "data/scripts/berry_tree.inc"
  - "data/scripts/apricorn_tree.inc"
  - "data/event_scripts.s"
  - "asm/macros/event.inc"
  - "src/shop.c"
  - "src/overworld.c"
---

# Script di campo, MN, negozi, nickname

- **Script delle MN: la build `hns` usa `data/scripts/field_move_scripts_hns.inc`**,
  non `field_move_scripts.inc` (`data/event_scripts.s`, `#if IS_HNS`). Il piano
  del port di Fast HMs citava il secondo e dava per uguali le etichette di SG:
  non lo sono. Nel file `_hns` Taglio, Spaccaroccia, Forza, Cascata e Testata
  hanno **già** il sì/no e il `dofieldeffect` commentati, e Strength mostra il
  messaggio dentro `EventScript_ActivateStrength`. Prima di toccare uno script di
  MN controlla quale dei due file è compilato (`nm pokehns.elf | grep
  EventScript_CutTree` e confronta con le etichette).

- **Un oggetto nuovo in una mappa va in fondo a `object_events`**: con un
  salvataggio fatto su quella mappa i template vengono dal salvataggio e
  `LoadSaveblockObjEventScripts` (`overworld.c`) rimette gli script **per
  indice**; inserito in mezzo, tutti quelli dopo prendono lo script del
  vicino e i `LOCALID_*` scalano (Camper del Percorso 36, revisione di #89).

- **Negozi**: tutti i Poké Mart normali usano `pokemart 0`, cioè un inventario unico
  scalato sui medaglieri (`sShopInventories` in `src/shop.c`). Per vendere qualcosa
  in una sola città si **appendono** extra a quella lista (`sMartExtras`), non si dà
  una lista fissa alla città. Nessun tetto al numero di oggetti: `MAX_ITEMS_SHOWN 8`
  è solo quante righe si vedono.
- **Schermata d'acquisto di Mudskip** (piano `gen8-ui` fase 2): niente più vista
  della mappa (`BuyMenuDrawMapGraphics` e compagnia tolti). BG1 pannello e BG2
  sfondo dividono il char block 0: 4 tile dello sfondo da 0, pannello da 4
  (è lì che punta `menu.bin`), palette 12 già scritta nelle entry dei due `.bin`
  (`SHOP_MENU_PALETTE_ID`). Sfondo: `ChangeBgY(2, 96, BG_COORD_SUB)` nel VBlank.
  Pal 12 = `menu.png` (scuro) o `menu_light.pal` (pesca, scelto dall'utente);
  entry 3 e 5 servono **sia** al pannello (contorno, corpo) **sia** allo sfondo,
  1/4/8/9 solo ai riquadri descrizione e icona. Le finestre (13/14/15) restano
  quelle di prima; la lista usa `{0, 2, 3}` in tutti e due i temi perché anche
  la pal 15 si scurisce. Prove: Azalea Mart, Kurt e BP via `special` in uno
  script di debug usa-e-getta (`CreateKurtBallShop`, `CreateBPVitaminShop`: 10
  voci, scorre).
- **Ball speciali nella lista per medaglie** (`overworld-catch` fase 9): Heal,
  Nest, Repeat da 0, Net/Dive/Dusk/Timer/Luxury da 1, le 7 di Kurt (500) da 2,
  anche nelle liste `_PC` della sfida. Lista più lunga: 39 (Eight `_PC`);
  `sBadgeMartItems` è 48, con gli extra di Violet (2) dentro. Il Mart di
  Cherrygrove usa una lista sua finché la storia non lo rifornisce: per
  provare la lista per medaglie si va a Violet (gruppo 3, mappa 1; commesso
  a (2,3), si parla da (4,3) guardando a sinistra).
- **Nickname**: la domanda dei regali sta nei singoli script di mappa. È dietro la
  macro `asknickname` (`asm/macros/event.inc`) che, con l'opzione spenta, non mostra
  niente e lascia `VAR_RESULT` a NO. I due prompt del *valutatore di nickname* usano
  un testo proprio e non vanno toccati.

- **Effetto del PC** (`DoPCTurnOnEffect`/`DoPCTurnOffEffect`,
  `field_specials.c`): HnS salta `IsPlayerInFrontOfPC` (non conosce le sue
  metatile), e da *Access PC* del debug in mezzo a una rotta la casella del
  giocatore diventava un PC impassabile. Ora la metatile si cambia solo se
  lì c'è già quella del PC (`IsPCMetatileAt`). Violet: PC 0x062/0x063 in (11,1).

- **Mente**: tutte e 21 già in vendita al negozio di fiori di Goldenrod, dietro
  medaglia 3 e dietro il toggle `MODE_MINTS` del challenge menu.

## Descrizione dell'oggetto ottenuto (`src/overworld.c`, piano `small-features-1` fase 2)

`OW_SHOW_ITEM_DESCRIPTIONS` vale `OW_ITEM_DESCRIPTIONS_ALWAYS`: nessun campo di
salvataggio (`FIRST_TIME` vorrebbe 113 byte, vedi il piano).

- Comandi `showitemdescription` / `showberrydescription` / `hideitemdescription`:
  il riquadro è la finestra (1,1) 28x3 tile, l'icona è uno sprite a (26,24).
  `EventScript_ObtainedItem`, `EventScript_PickUpItem` e
  `EventScript_PutHiddenItemInPocket` (`obtain_item.inc`), più alberi di bacche
  e di Ghicocche (`headerType` 1, che scrive in `gStringVar3`).
- **Alberi di bacche in HnS**: si compila il ramo `#if IS_HNS` di
  `berry_tree.inc` (`BerryTree_EventScript_Hns_PickBerry`, raccoglie e
  ripianta), non quello vanilla. Il riquadro va mostrato **prima** di
  `ObjectEventInteractionPlantBerryTree`, che richiama `GetBerryTreeData` e
  rimette in `VAR_0x8006` i dati del nuovo albero. L'id dell'oggetto lo scrive
  `ObjectEventInteractionPickBerryTree` (ramo HnS): `GetBerryTreeData` ci
  lascia il **numero** di bacche, che `ScriptShowItemDescription` leggerebbe
  come id. Nessuna mappa HnS ha alberi di Ghicocche.
- A capo **per pixel**: `StringCopy` + `StripLineBreaks` +
  `BreakStringAutomatic(196, 2, FONT_SMALL, HIDE_SCROLL_PROMPT)`; il vecchio
  conteggio di 32 caratteri non limitava le righe. Una riga sola va a y=4.
- La palette dell'icona ha il tag suo `ITEM_PALETTE_TAG` (`ITEM_TAG |
  BLEND_IMMUNE_FLAG`); `DestroyItemIconSprite` libera tile e palette con i
  rispettivi tag. Tile e palette con tag diversi: se se ne cambia uno, va
  cambiato anche nel `Free*ByTag`.
- Con grotta buia o Piramide (`GetFlashLevel() > 0 || InBattlePyramid_()`)
  l'icona si crea due volte (la seconda come finestra OBJ).
- Un oggetto aggiunto a mano in uno script deve chiamare `hideitemdescription`
  dopo ogni `showitemdescription`, altrimenti il riquadro resta.

## Testata: aspettare la lotta prima di `releaseall` (26/10)

- In `field_move_scripts_hns.inc` la Testata faceva `special
  RockSmashWildEncounter` e subito `goto EventScript_EndHeadbutt`
  (`releaseall`): il `waitstate` dopo era irraggiungibile (import iniziale di
  HnS, `2e22dff0`). Ora `goto_if_eq VAR_RESULT, FALSE, ...` e `waitstate`,
  come Spaccaroccia.
- **Perché conta**: lo spawn degli OWE genera il Pokémon **dentro
  `gEnemyParty`** e poi lo azzera (`SetSpeciesInfoForOWE`,
  `wild_encounter_ow.c`), e gira solo a controlli sbloccati. Uno script che
  avvia una lotta e fa `releaseall` prima di `waitstate` lascia 89
  fotogrammi di transizione a controlli sbloccati: se in quel momento nasce
  un OWE, la lotta parte con l'avversario azzerato ("wild !", Lv0, sviene
  subito). **Regola**: ogni script che crea un selvatico e poi avvia la
  lotta deve tenere i controlli bloccati fino a `waitstate`/`dowildbattle`.
- Misura (due ROM strumentate gemelle): script vecchio 89/89 fotogrammi
  sbloccati e lotta con specie 0, nuovo 0/89 (dettagli nel piano
  `small-features-1`, §5.2).
- Gli "alberelli con i puntini rossi" di Route 43 sono alberi da Testata, non
  alberi di bacche.

- **Follower e `FLAG_TEMP_HIDE_FOLLOWER`** (#198): `setflag` non nasconde il
  follower subito; agisce alla prossima `UpdateFollowingPokemon` (ritorno da
  menu, lotta, warp), e i temp flag si azzerano solo al caricamento di una mappa
  o al passaggio di una **connessione** (`LoadMapFromCameraTransition`). Uno
  script che lo alza deve abbassarlo prima di `release` (Tana del Drago, scena
  di Sandra): senza, il follower sparisce dopo il primo menu. Prova: dopo la
  scena apri e chiudi la squadra, poi un passo; **non** camminare verso Sud,
  attraversa la connessione e azzera il flag.
- **Throw Master** (#191): `Route36_EventScript_ThrowMasterTaskPrize` mostra
  "hai finito una sfida" una volta; il ciclo dei premi rientra in
  `..._TaskPrizeNext`. Col sacco pieno nulla è segnato come dato: il discorso
  dopo riparte da capo (stesso messaggio, premio mancante).
