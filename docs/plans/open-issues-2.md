# Piano: issue aperte (#191-#226)

**Stato (20/12): fasi 1-14 fatte (#198, #191, #215, #226, #212, #222, #219,
#197, #216, #225, #192, #224, #220, #221, #213, #218), più il crash dello
stagno di Violapoli (5.10b). Piano chiuso: resta il merge della PR di chiusura
`plan/open-issues-2` → `master` (utente, merge commit).** Branch:
`plan/open-issues-2`.

Raccoglie le issue aperte al 19/12 fra #191 e #226 **tranne** #223
(censimento DexNav di Kanto, grotte e percorsi extra) e #214 (simboli dei
tipi Gen 8): per decisione dell'utente avranno un piano loro (D1). Ogni
issue ha contesto, piano e criteri di accettazione già scritti su GitHub:
qui solo decisioni, fatti ricontrollati, ordine e modelli. Ogni fase chiude
le sue issue (`Closes #N` nella PR della fase verso `plan/open-issues-2`;
le issue si chiudono col merge finale in `master`).

## 1. Cosa si fa

| Issue | Cosa |
| --- | --- |
| #191 | Throw Master: con più compiti fatti insieme, il messaggio "hai finito una sfida" una volta sola |
| #192 | Alpha Hunter: il campeggiatore di Violapoli si deve trovare |
| #197 | Ricorda mosse aperto dal riassunto: al ritorno lo stesso Pokémon, niente uovo o schermata blu |
| #198 | Tana del Drago: il follower torna dopo la scena di Sandra |
| #212 | Borsa: puntini di scorrimento visibili col tema chiaro e COLOR Cristallo (e Oro/Argento) |
| #213 | Targhette del nome: leggibili nel tema scuro, **colore per classe di allenatore** (D4) |
| #215 | CANDY JAR: tutte le caramelle create, non solo la prima |
| #216 | FAST INTRO: lo scorrimento d'entrata saltato sempre, **solo quello** (D5) |
| #218 | Crediti finali: prima pagina con nome dell'hack, autore e fonti (testo deciso in fase, D6) |
| #219 | Animazioni che scuriscono lo sfondo (Forza Lunare, Lucelunare, Scarica): niente bande colorate |
| #220 | Shiny nel campo: scintilla sopra finché non c'è la lotta o non spariscono (riuso di `shiny_sparkle`, D3) |
| #221 | Lotte con allenatori, TcloneR in borsa: indicatore "già catturato" tenue (D7) |
| #222 | Sfondo di lotta specchiato dopo la pagina del Pokédex di una cattura nuova |
| #224 | Surf: anche il Pokémon cavalcato ha il riflesso sull'acqua |
| #225 | DexNav con OVERWORLD CATCH: **L+R** avvia la ricerca della specie registrata (D2) |
| #226 | Menu squadra SwSh: via la striscia grigia in alto a destra |

## 2. Decisioni prese

Risposte dell'utente (19/12).

| # | Decisione |
| --- | --- |
| D1 | **#223 e #214 fuori da questo piano**, ciascuna in un piano suo da scrivere con `/new-plan` (#223 rifà il layout del censimento nel salvataggio, §3; #214 è ancora una valutazione: dove, sorgente, licenza). |
| D2 | **#225: L tenuto + R avvia la ricerca DexNav** della specie registrata con OVERWORLD CATCH accesa; R da solo continua a lanciare. OVERWORLD CATCH spenta: invariata (R = ricerca). Schermata del DexNav, FAQ e `CHANGELOG.md` dicono il tasto. Da verificare in fase che L+R non sia già usato nel campo (L scorre le Ball solo con sinistra/destra, `overworld_catch.md`). |
| D3 | **#220: si riusa `graphics/field_effects/pics/shiny_sparkle.png`** (già in ROM, `gFieldEffectObjectTemplate_ShinySparkle`) in loop leggero sopra il Pokémon; niente grafica nuova. Sempre attiva, nessuna opzione né bit di salvataggio; shiny selvatici **e** statici (decisioni già nell'issue). |
| D4 | **#213: leggibilità nel tema scuro e colore della targhetta per classe di allenatore.** I passanti e i personaggi senza classe tengono il colore del tema. La tabella classe → colore la propone la fase (render) e la sceglie l'utente. |
| D5 | **#216: FAST INTRO salta solo lo scorrimento d'entrata**, come dice la sua descrizione; i testi d'inizio lotta restano a FAST BATTLES / `B_FAST_INTRO_PKMN_TEXT`. Si corregge il "funziona solo a volte". |
| D6 | **#218: il testo della pagina lo decide l'utente in fase**: la fase prepara nome, autore e fonti da `README.md` §Credits e `CREDITS.md` (controllati sul codice in ROM) e li mostra prima di scriverli. |
| D7 | **#221: l'indicatore tenue compare col TcloneR in borsa e la specie già catturata, solo nelle lotte in cui il TcloneR può catturare** (`CanCatchTrainerMon`, `trainer_catch.md`); altrove nulla. |
| D8 | **#191**: la riga per il 2° e 3° premio (o la scelta di saltare il messaggio) la approva l'utente in fase: i testi del Throw Master sono suoi (`side-quests.md` D1). |

## 3. Fatti verificati (19/12, `master` dc1349eb)

I riferimenti delle issue sono stati ricontrollati dove una fase ci si
appoggia; il resto (righe esatte) va riletto all'inizio della fase.

- **#191**: `Route36_EventScript_ThrowMasterTaskPrize`
  (`data/maps/Route36_hns/scripts.inc:440`) apre con `msgbox
  Route36_Text_ThrowMasterTaskDone` e a `:447` torna alla stessa etichetta
  finché lo stato è `THROW_MASTER_STATE_REWARD`: il messaggio si ripete.
- **#198**: `DragonsDen_Cavern_Trigger_ClairLeft`
  (`data/maps/DragonsDen_Cavern_hns/scripts.inc:28`) fa `setflag
  FLAG_TEMP_HIDE_FOLLOWER` a `:30` e arriva a `releaseall` (`:47`) senza
  `clearflag`; `ClairMid` (`:50`) e `ClairRight` (`:69`) non lo toccano.
- **#215**: `sText_CandyJarMadeCandy` (`src/item_use.c:98`) =
  `"The CANDY JAR created:\n{STR_VAR_1}{PAUSE_UNTIL_PRESS}"`; l'elenco in
  `gStringVar1` è unito con `\n` (riquadro di due righe).
- **#216**: valore salvato `challengeSettings.fastIntro` (1 bit,
  `include/global.h:265`): **0 = salta** lo scorrimento (`!fastIntro` in
  `src/battle_controllers.c:2503`, `src/battle_intro.c:190/277/392`;
  `fastIntro` in `src/battle_main.c:604/643/2907/2920/2940`); partita nuova
  = 1 (`src/new_game.c:132`), cioè OFF, coerente con `OPTIONS.md` (ON /
  **OFF**). La polarità quindi torna: il "solo a volte" va cercato con una
  ROM strumentata (punti di lettura, valore nel `.sav`, ripristino in
  `src/oak_speech_hns.c:631` e `src/option_menu.c:1526/1673`).
- **#219**: `GetBattlePalettesMask` (`src/battle_anim_mons.c:1335`) dà
  per lo sfondo `0xe` (palette BG 1-3); le scene Plus usano le palette BG
  **2-4** (`.claude/rules/battle_backgrounds.md`, "Formato"): la 4 resta
  fuori da ogni `F_PAL_BG`. Ipotesi dell'issue, non riprodotta.
- **#222**: `gBattle_BG3_X = 256` in `src/battle_script_commands.c:11846`
  (stato 3 di `Cmd_displaydexinfo`) e in `src/evolution_scene.c:240, 346,
  408, 526`. Nelle scene Plus la metà destra della mappa di BG3 è lo
  specchio dell'immagine (`tools/battle_bg/quantize.py`); misure dei
  tilemap nell'issue. #219 e #222 toccano gli stessi sfondi: stessa fase.
- **#225**: `src/field_control_avatar.c:330-331`: R chiama
  `IsOverworldCatchEnabled() ? OverworldCatch_TryThrow() :
  TryStartDexNavSearch()`; `TryStartDexNavSearch` non ha altri chiamanti.
- **#197**: `MENU_STATE_RETURN_TO_FIELD` (`src/move_relearner.c:786`) e i
  due azzeramenti di `gRelearnMode` (`:772`, `:817`); sospetti nell'issue,
  **nessuno verificato**: va strumentato, non dedotto.
- **#221**: `TryAddPokeballIconToHealthbox` esce per
  `BATTLE_TYPE_TRAINER` a `src/battle_interface.c:1991`; il precedente di
  rimappatura dei pixel del riquadro è `CopyBallCaughtIndicatorGfx`
  (tema scuro).
- **#213**: la targhetta stampa con i colori fissi 1 e 2
  (`include/config/name_box.h:14-15`) sulla palette della finestra di
  dialogo (`DLG_WINDOW_PALETTE_NUM`), condivisa con i dialoghi: un colore
  per classe non può riscrivere quelle entry senza cambiare anche il
  testo del dialogo (trappola da chiudere in fase: palette propria della
  targhetta o tinta a runtime solo delle sue entry).
- **#224**: `src/surfable.c` non ha codice di riflesso; la sovrimpressione
  del Pokémon è uno sprite semplice, non un oggetto. Precedente: il
  riflesso della cavalcatura del Poké Ride (`.claude/rules/pokeride.md`).
  `STATIC_ASSERT` sui tag di palette del Surf rispetto a
  `PAL_RAW_REFLECTION_OFFSET` a `surfable.c:49-50`.
- **#218**: `PAGE_INTERVAL = PAGE_COUNT / 9` (`src/credits_hns.c:812`)
  colloca le 9 scene: pagine in più spostano tutte le scene.
- **#192, #212, #220, #226**: riferimenti nelle issue, non ricontrollati
  qui; #226 è già stata decodificata offline (tile `0x09-0x0B` della riga 0
  di `graphics/party_menu/swsh/tiles.bin`, usate solo lì).

## 4. Spazio misurato

- **ROM**: 96,02 %, 1 335 996 byte liberi (CI di `master` dc1349eb, run
  50495518959). Nessuna fase aggiunge più di qualche KB (#218: stringhe;
  #220 riusa una grafica già in ROM; #213: una tabella e forse una
  palette).
- **Salvataggio: nessuna fase lo tocca.** #216 legge il bit che c'è,
  #221 e #220 non salvano nulla (D3, D7), #225 usa `DN_VAR_SPECIES` già
  esistente. (Per il piano di #223: flag 0x4D4-0x4FF, **44, liberi e già a
  zero**, `save.md`; i percorsi di Kanto più grotte e percorsi extra di
  Johto superano i 44 se ognuno ha un flag: da contare là.)
- **VRAM / sprite**: #220 e #224 aggiungono sprite nel campo: con
  `OW_GFX_COMPRESS` ci sono 10 tile libere su 1024 nel Safari
  (`overworld_encounters.md`); se lo sprite non si crea, niente scintilla
  o niente riflesso, mai un errore o uno script fermo.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Script e testi piccoli: #198, #191, #215**. #198: `clearflag FLAG_TEMP_HIDE_FOLLOWER` dopo la scena, controllo di `ClairMid`/`ClairRight`. #191: messaggio solo al primo premio, riga per i successivi **approvata dall'utente** (D8). #215: le caramelle su più pagine o in due righe, un solo `{PAUSE_UNTIL_PRESS}` | **Sonnet 5.5** | build verde; in emulatore: follower visibile dopo ciascuno dei tre trigger di Sandra senza cambiare mappa; Throw Master con 1, 2 e 3 compiti fatti insieme e borsa piena a metà; CANDY JAR con 1, 2, 3 e 4 tipi di caramella (screenshot). `.srm` non serve (stati forzati con trucchi o GDB) |
| 2 | **Grafica dei menu: #226, #212**. #226: righe 0-1 delle tile `0x09-0x0B` di `tiles.png` all'entry dello sfondo, indice contato sul `.4bpp` (CLAUDE.md §2). #212: quali puntini, quale palette, render con i `.gbapal` veri in chiaro × Oro/Argento/Cristallo, poi la correzione senza toccare entry condivise | **Sonnet 5.5** | screenshot del menu squadra SwSh e della borsa in chiaro, scuro e COLOR (tre colori); pixel misurati: striscia sparita, resto del menu identico; puntini con contrasto misurato; tema scuro e COLOR spento invariati |
| 3 | **Sfondi di lotta: #222, #219**. Riproduzione (cattura di una specie nuova, lotta selvatica e con TcloneR; Forza Lunare, Lucelunare, Scarica, una dissolvenza al bianco), lettura di BG3_X e della palette BG 4 durante l'animazione; poi correzione (BG3 a 0 dopo il Pokédex per le scene Plus senza cambiare le HnS; palette 4 dentro la maschera o quantizzatore su 2-3, scelta dopo aver visto cosa vive nella 4) | **Opus 5.5** | in emulatore, scene Plus di un percorso, una grotta, una palestra e una sala dei Superquattro, più BATTLE TERRAIN OLD: sfondo non specchiato dopo la pagina del Pokédex (confronto pixel con prima della pagina) e sfondo tutto scuro/bianco nelle quattro animazioni; lotte normali e sfondi a riposo identici al pixel; `evolution_scene.c` controllata |
| 4 | **#197 ricorda mosse dal riassunto**: riproduzione (squadra e PC, mossa imparata, B, mossa dimenticata), ROM strumentata su `MENU_STATE_RETURN_TO_FIELD`, correzione e guardia sull'indice fuori intervallo | **Opus 5.5** | il riassunto riapre lo stesso Pokémon sulla stessa pagina in tutti i casi provati, nessuna schermata blu (screenshot dopo ogni passo). **Serve il `.srm` solo se il caso non si riproduce da una partita nuova**: l'issue dice che un salvataggio dell'utente lo riproduce |
| 5 | **#216 FAST INTRO** (D5): ROM strumentata sui punti che leggono `fastIntro` (valore letto, tipo di lotta, chi chiama), il valore nel salvataggio e il suo ripristino dopo Opzioni e dopo l'Oak speech; poi correzione | **Opus 5.5** | con ON lo scorrimento è saltato in **ogni** lotta provata (selvatica, allenatore, doppia, dopo salva-carica e dopo aver aperto Opzioni); con OFF scorre sempre; testi d'inizio invariati; byte di `ChallengeSettings` uguali prima/dopo su un `.sav` vecchio. **Serve il `.srm`** (il caso dell'utente funziona "solo a volte") |
| 6 | **#225 DexNav con L+R** (D2): controllare che L+R sia libero nel campo (`overworld_catch.md`, BUTTON MODE L=A), poi la ricerca della specie registrata su L tenuto + R; testi della schermata del DexNav, FAQ | **Sonnet 5.5** | in emulatore con OVERWORLD CATCH accesa: L+R con specie registrata apre la finestra di ricerca, R da solo lancia ancora, L+sinistra/destra scorre ancora le Ball, L+R senza specie registrata non fa nulla di strano; OVERWORLD CATCH spenta e BUTTON MODE L=A invariati |
| 7 | **#192 campeggiatore di Violapoli**: raggiungibilità di (13,48) da tutte e due le entrate, sprite creato, "!" visibile; poi spostarlo o precisare il luogo nel quest book | **Sonnet 5.5** | percorso dal lato del Percorso 31 e del 32 registrato con screenshot; NPC trovato e parlato con la missione N attiva; un `.sav` vecchio carica con la missione invariata. **Serve il `.srm`** se l'NPC si vede da una partita nuova (per capire cosa manca all'utente) |
| 8 | **#224 riflesso del Pokémon in Surf**: riproduzione sul Percorso 35, poi una copia riflessa della sovrimpressione come per il Poké Ride; shiny, alfa 1,5×, ponti, ghiaccio, immersione | **Opus 5.5** | screenshot nelle quattro direzioni su due laghi; Poké Ride che riflette ancora; shiny e alfa con palette e scala giuste; niente riflesso dove l'acqua non riflette; Safari con molti nuotatori: niente errori se lo sprite non si crea |
| 9 | **#220 scintilla persistente** (D3): sprite legato all'OWE shiny (posizione, priorità, visibilità), distrutto a despawn, cambio mappa, inizio lotta, Ball lanciata (`HoldOWEForThrow`); shiny statici letti nel codice; dopo l'animazione di spawn | **Opus 5.5** | Force Shiny: scintilla dalla comparsa fino a lotta / cambio mappa / despawn (screenshot in più momenti); nessuna scintilla rimasta dopo cattura o fuga; più shiny insieme nel Safari a tabella oggetti piena: niente out of memory né script fermi; non shiny e follower invariati |
| 10 | **#221 indicatore tenue col TcloneR** (D7): condizione (`ITEM_TCLONER` in borsa, `CanCatchTrainerMon`, specie catturata), resa tenue (rimappatura su un'entry più chiara o retino), indici contati sui `.4bpp` per skin e tema | **Opus 5.5** | screenshot Gen 3 e Gen 4, chiaro/scuro/COLOR: specie catturata = palla tenue, non catturata = nulla, senza TcloneR = come prima; doppia e due allenatori per avversario; stella shiny e stato non si sovrappongono; lotte selvatiche identiche al pixel. L'utente sceglie quanto tenue dagli screenshot |
| 11 | **#213 targhette, leggibilità e meccanismo del colore** (D4): render della targhetta in ogni tema, ombra corretta nel tema scuro; palette o tinta propria della targhetta così che un colore per classe non tocchi i dialoghi; un colore di prova su una classe | **Opus 5.5** | contrasto misurato nel tema scuro (e invariato o migliore negli altri); testo dei dialoghi identico al pixel con la targhetta colorata accanto; build verde |
| 12 | **#213 tabella dei colori per classe**: proposta di colori per classe (render), scelta dell'utente, tabella compilata; i passanti tengono il colore del tema | **Sonnet 5.5** | screenshot di 6-8 classi diverse nei temi chiaro e scuro, scelte dall'utente; un passante e un personaggio di storia invariati; `speaker_names.md` aggiornata |
| 13 | **#218 pagina dei crediti** (D6): testo preparato e **approvato dall'utente**, nuove pagine prima di `PAGE_HNS_DIRECTOR`, larghezza misurata, scene ricollocate | **Sonnet 5.5** | screenshot di ogni pagina nuova, nessuna riga tagliata; le 9 scene (bici e intermezzi) ancora in ordine; fonti uguali a `README.md` §Credits |
| 14 | **Revisione finale**: `/code-review` medio sull'intero diff, `CHANGELOG.md`, regole toccate (`relearner.md`, `battle_backgrounds.md`, `battle_ui.md`, `bag.md`, `party_menu.md`, `dexnav.md`, `overworld_catch.md`, `overworld_encounters.md`, `pokeride.md`, `trainer_catch.md`, `speaker_names.md`, `candy_jar.md`, `quest_book.md`), ROM consegnata | **Opus 5.5** | CI verde; ROM provata in emulatore col `.srm` dell'utente (opzioni invariate, una lotta con FAST INTRO, una cattura nuova, un Surf). **Serve il `.srm`** |

L'ordine mette prima le fasi piccole e già decise (1-2), poi i bug che
rompono qualcosa (3-5), poi le comodità (6-7), poi le tre sprite/palette
nuove (8-10) e le targhette (11-12), per ultimo i crediti. Le fasi 3-13 sono
indipendenti e si possono scambiare; la 12 dipende dalla 11.

### 5.1 Fase 1, com'è stata fatta (19/12)

- **#198**: `clearflag FLAG_TEMP_HIDE_FOLLOWER` prima di `releaseall` in
  `DragonsDen_Cavern_Trigger_ClairLeft`. `ClairMid`/`ClairRight` non alzano il
  flag e non servono modifiche. Dettagli e trappola in `field.md`.
- **#191** (D8, scelta dell'utente: **nessuna riga nuova**): il ciclo dei premi
  rientra in `Route36_EventScript_ThrowMasterTaskPrizeNext`, dopo il `msgbox`.
- **#215**: `AppendCandyJarRewardLine` ha un indice di riga; separatori `\p`/`\n`
  alternati (`candy_jar.md`).
- **Verifica** (mGBA con ROM di prova a scenari, vedi `emulator.md`, "ROM a
  scenari"): Sandra, tre trigger; **senza** la correzione il follower sparisce
  dopo un giro nel menu squadra (screenshot a confronto), con la correzione
  resta; Throw Master con 1, 2, 3 compiti (messaggio una volta, premi uno per
  uno, poi il Talismano); CANDY JAR con 1, 2, 3, 4 tipi (schermate in sequenza,
  tutte le caramelle, un solo A finale; percorso dell'oggetto registrato su
  SELECT: quello da menu usa lo stesso testo).
- **Non provato**: Throw Master con la borsa piena a metà. Non si riesce a
  riempire la tasca Ball (39 posti, un oggetto per tipo; un Ultra Ball a 999
  viene aggiunto lo stesso); il ramo è codice invariato
  (`Common_EventScript_ShowBagIsFull` chiude lo script, il premio non è
  segnato finché `giveitem` non riesce).

### 5.2 Fase 2, com'è stata fatta (19/12)

- **#226**: righe 0-1 delle tile `0x09-0x0B` di `tiles.png`: indice 3 (grigio
  149) → 1 (sfondo 231); 44 px. Indici verificati uguali nel `.4bpp`.
  Misurato: differenza confinata a 172 px (2 righe × 86) in chiaro e COLOR
  Cristallo; scuro senza striscia. Classico non toccato (altra tilemap).
- **#212**: i puntini sono le celle di tilemap `0xC`/`0x34` sulla pal 0;
  con COLOR chiaro inchiostro (entry 9) e cielo (entry 10) diventano lo stesso
  colore (`FRAME_DARK`). Palette proprie 10/11 tinte dal tema
  (`bag.md`). Contrasto misurato sul cielo: Oro 4,9, Argento 4,3, Cristallo
  3,6. Chiaro senza COLOR e scuro (con e senza COLOR) **uguali al pixel** sulle
  celle dei puntini.
- `CHANGELOG.md`: sezione `## 2.0.6.PLUS.19` (la PLUS.18 è già taggata).

**Handoff per la fase 3 (Opus 5.5)**
- Toolchain nel container: `apt-get update` e `gcc-arm-none-eabi
  binutils-arm-none-eabi libnewlib-arm-none-eabi libpng-dev mgba-sdl xvfb
  xdotool imagemagick`. **`make hns` in locale chiede `UNUSED_ERROR=0`** (la CI
  lo passa già): senza, 7 `-Wunused-function` di `berry.c` fermano la build.
- Per le prove in emulatore c'è una ricetta rapida di ROM a scenari in
  `docs/claude/emulator.md` ("ROM a scenari"): salta l'intro, parte da una
  mappa e uno stato a scelta. Per #222/#219 serve una lotta: aggiungi allo
  scenario una chiamata a `BattleSetup_StartWildBattle`-like o usa il menu
  debug (R+START → Trainers → Try Battle).
- Resta in piedi tutta la fase 3 come da tabella (BG3_X e palette BG 4);
  #212 e #226 sono chiuse, non riaprirle.

### 5.3 Fase 3, com'è stata fatta (20/12)

- **#222**: la metà destra della tilemap di BG3 (scorrimento a 256) è in HnS lo
  sfondo senza pedane, nelle scene Plus lo specchio. Si vedeva in **tre**
  punti, non uno: pagina del Pokédex (`Cmd_displaydexinfo`), lotta ridisegnata
  dopo il menu squadra a squadra piena (`CB2_ReshowBlankBattleScreenAfterMenu`,
  255) ed evoluzione (`evolution_scene.c`, le due scene che caricano lo
  sfondo; quelle di scambio no). Ovunque `IsPlusBattleSceneDrawn() ? 0 : 256`
  (`battle_bg.c`): **HnS invariato**, anche il modern (`tall_grass_modern` ha
  a destra alberi specchiati: è arte di HnS, non toccata).
- **#219**: ipotesi dell'issue confermata. `BATTLE_BG_PALETTES_MASK` = `0x1E`
  (`include/battle_anim.h`) in `GetBattlePalettesMask` e nel `0xE` di
  `AnimTask_BlendColorCycleExclude` (con le gare resta `0xE`). Prima di
  allargare: contati gli usi della pal BG 4 in lotta (nessuno: UI 0, 1, 5, 6,
  7, 13; sfondi animati 8, 9; tilemap HnS solo 2-3). Quantizzatore non toccato.
- Regola `battle_backgrounds.md` (diario spostato in
  `docs/claude/battle-backgrounds-history.md`, la regola superava 8 KB).
- **Verifica** (`.sav` dell'utente, Percorso 43 di notte, ROM strumentata con
  ambiente forzato e mosse scritte; dettagli nel diario): ROM senza correzione
  = specchio (BG3_X 0x100) e bande accese (1040 px); con la correzione pagina
  del Pokédex identica a prima nelle prime 12 righe in montagna, palestra,
  Karen, erba; squadra piena e B: dritta; OLD: 256 come prima; evoluzione da
  Caramella Rara: dritta. Forza Lunare, Lucelunare, Scarica e Giudizio tutto
  nero/bianco in grotta, palestra, Karen, erba, montagna, OLD. Sfondo a riposo
  identico al pixel fra le due ROM.
- **Non provato**: cattura col TcloneR in una lotta con allenatore (stesso
  comando `displaydexinfo`, stesso codice); Dark Void (al posto di Giudizio per
  il bianco).

**Handoff per la fase 4 (Opus 5.5)**
- Strumenti di sessione (stub GDB a socket, pressione tasti, raffiche di
  screenshot) descritti in `docs/claude/emulator.md`, "Raffiche e stub".

### 5.4 Fase 4, com'è stata fatta (20/12)

- **Causa (#197), misurata con una ROM strumentata** (byte in IWRAM scritti in
  `MENU_STATE_RETURN_TO_FIELD` e in `ShowPokemonSummaryScreen`): per un Pokémon
  del box il ritorno passava `GetBoxedMonPtr(box, 0)` e la posizione come
  indice nudo con `SUMMARY_MODE_RELEARNER_BATTLE`; `isBoxMon` lo alzano solo
  `SUMMARY_MODE_BOX` e `PC_MON_CHOSEN`, quindi restava 0 e il box (80 byte a
  Pokémon) era letto come squadra (100 byte). Letti: modo 5, `partyMon` 0xFE,
  posizione 7, box 3, riassunto riaperto con `isBoxMon` 0. Nessuno dei sospetti
  dell'issue sulla squadra: lì i valori erano giusti.
- **Correzione**: i due rami del box passano `PC_MON_CHOSEN` (la funzione legge
  da sola box e posizione); guardia sull'indice di squadra fuori intervallo
  (→ 0) e `PC_MON_CHOSEN` mai passato come indice di squadra nel ramo `default`.
  Regola `relearner.md`.
- **Verifica** (`.sav` dell'utente, PC dal menu debug): ROM senza correzione,
  Shellder al posto 7 del box 4, START → B → "Sì" = schermata blu `INVALID MOVE:
  1855` (screenshot). Con la correzione, screenshot dopo ogni passo: box con B
  (stesso Shellder, stessa pagina), box imparando TACKLE al posto di
  SUPERSONIC passando dal riassunto "dimentica" (torna lo stesso Shellder con
  TACKLE), squadra dal PC (Electivire, B), squadra dal menu (Togetic,
  imparata MAGICAL LEAF dimenticando una mossa). All'uscita il PC rimette il
  cursore sul Shellder.
- **Non provato**: squadra con un uovo dentro (la causa era il box, non la
  squadra); la scheda gare (non raggiungibile dal riassunto: START solo sulla
  pagina mosse di lotta).

**Handoff per la fase 5 (Opus 5.5)**
- Il `.sav` dell'utente (caricato il 19/12, nome PLUS.11, `saveVersion` 8 come
  quello noto) ha `fastIntro` = 0, cioè ON (salta). Nella fase 3 le lotte
  selvatiche sul Percorso 43 sono partite senza scorrimento visibile: da
  confermare con la ROM strumentata.

### 5.5 Fase 5, com'è stata fatta (20/12)

- **"Funziona solo a volte" non riprodotto.** ROM strumentata (array in IWRAM
  scritto da `HandleIntroSlide`, dai tre `BattleIntroSlide*`, da
  `BtlController_HandleDrawTrainerPic` e da `SpriteCB_WildMon`: valore letto,
  ambiente, `gBattleTypeFlags`, task scelto, callback degli sprite) e raffiche
  di screenshot, sul `.sav` dell'utente (`fastIntro` 0 = ON): selvatica
  (Percorso 43, Slide1 → `BattleIntroNoSlide`, nessuno scorrimento), allenatore
  (Pokémaniaco Brent: sprite con `SpriteCB_TrainerSpawn`), doppia (menu debug
  Trainers, flag 0x0D), multi con Lance (script di debug: Lance è un partner
  **sopra** `TRAINER_PARTNER(PARTNER_NONE)` e passa dalla via normale), dopo
  aver messo OFF e poi ON in Opzioni, dopo salva + reset + continua. Con OFF
  (da Opzioni) allenatore e giocatore scorrono come prima. Il valore e
  l'etichetta coincidono (`sChoices_OnOff`, ON = 0 = salta).
- **L'unico buco trovato**: la multi della Torre Lotta con un compagno (id di
  un allenatore del Frontier, **sotto** `TRAINER_PARTNER(PARTNER_NONE)`) usava
  `BattleIntroSlidePartner` senza guardare l'opzione, su livelli che
  `DrawBattleEntryBackground` con l'opzione ON non carica: bande nere sulla
  scena. Ora con ON prende la via senza scorrimento (`HandleIntroSlide` e la
  finestra in `CB2_InitBattleInternal`, helper `IsBattleIntroSlideSkipped`).
  Provato forzando `gPartnerTrainerId` a 5 via GDB nella multi con Lance: ROM
  vecchia = bande nere (screenshot), ROM nuova = apertura normale; il compagno
  ha uno sprite a caso, effetto dell'id finto. Con OFF il codice non cambia.
- **Testi d'inizio** invariati (D5). Le lotte **in link** ignorano ancora
  l'opzione (`BattleIntroSlideLink`): non provabili qui, lasciate.
- **Salvataggio**: `ChallengeSettings` riletta dal `.sav` salvato dopo il
  giro: identica all'originale tranne il bit 7 del byte 31
  (`noOverworldCatch`), che il passo 15 della migrazione (`saveVersion` 8 → 18)
  azzera di suo: non è questa fase. Fatti in `save.md` (Polarità).
- **Da chiedere all'utente**: il `.sav` di chi ha segnalato #216, se il
  problema torna; qui l'opzione funziona in ogni lotta provata. "Intro" può
  voler dire anche la transizione dal campo (la Poké Ball che copre lo
  schermo), che l'opzione non ha mai toccato.

- **Revisione della PR #229** (`/code-review` medio): in `evolution_scene.c`
  il controllo della fase 3 stava **prima** di `gBattleEnvironment =
  BATTLE_ENVIRONMENT_PLAIN` e guardava l'ambiente dell'ultima lotta. Provato
  con `gBattleEnvironment` = BUILDING (8, senza scena Plus sul Percorso 43)
  scritto via GDB prima della Caramella Rara su Quilava: ROM della fase 3 =
  BG3_X 256, sentiero specchiato (cartello a sinistra); spostato dopo
  l'assegnazione = BG3_X 0, dritto (cartello a destra); con GRASS dritto in
  tutte e due. La verifica della fase 3 era passata perché erba e PLAIN hanno
  entrambe la scena Plus. FAQ: nuova sezione *Battles* su cosa salta FAST
  INTRO (non la transizione dal campo), nota in `OPTIONS.md`.

**Handoff per la fase 6 (Sonnet 5.5)**
- Nessun legame con le fasi 3-5. Il `.sav` dell'utente (PLUS.11, Percorso 43,
  OVERWORLD CATCH: il bit è 1 nel file, ma la migrazione lo riporta a ON al
  caricamento) va bene per provare L+R.

### 5.6 Fase 6, com'è stata fatta (20/12)

- **#225**: `IsDexNavSearchCombo()` in `field_control_avatar.c`: con OVERWORLD
  CATCH acceso, R con **L tenuto** chiama `TryStartDexNavSearch`, R da solo
  lancia. Esclusi `L=A` (L è anche un A: parlerebbe all'NPC davanti) e la sella
  del Poké Ride (L/R cambiano cavalcatura). Con OWC spento invariato (R = ricerca).
  Regole: `dexnav.md`, `overworld_catch.md`; FAQ e `CHANGELOG.md` dicono il tasto.
  Non toccate le descrizioni dell'opzione (due righe già piene).
- **Verifica** (mGBA, ROM di questa fase, **`.sav` dell'utente**, Percorso 43,
  specie scritta in `VAR_DEXNAV_SPECIES` via GDB): OWC acceso, Oddish (non
  qui) registrato: R da solo niente messaggio, L+R "It couldn't be found
  nearby"; Venonat registrato: L+R apre la finestra di ricerca; L+Destra mostra
  il pannello delle Ball e scorre (PREMIER BALL); OWC spento (SB3 +0x2F bit 7):
  R da solo avvia la ricerca come prima, L non fa più il pannello.
- **Non provato**: `L=A` (ramo escluso dal codice) e il Poké Ride.

### 5.7 Fase 7, com'è stata fatta (20/12)

- **#192**: l'NPC **c'è, si vede e si raggiunge**. `map.bin`: (13,48) sta nella
  stessa componente connessa (888 caselle) dell'ingresso sud (Percorso 32, x 16-19
  y 54), del cancello di Percorso 31 (49,46) e del lato ovest (Percorso 36);
  in emulatore, col `.sav` dell'utente, warp a (17,53): salito di ~5 passi, "!"
  rosso visibile, dialogo d'introduzione, missione aggiunta. Il `.sav` (alla
  Route 43, Alpha Hunter mai accettata) carica con la missione invariata.
- La causa è che il luogo del libro era solo "Violet City" e l'NPC sta in una
  tasca dell'angolo SO: ora `sText_VioletCamper` ("Violet City, south-west
  corner", 369 px su 480 a 2×, entra) in tutti i passi della missione. Non spostato.
- **Seguito (20/12)**: l'utente segnalò che il campeggiatore «sparisce» dopo il
  cambio mappa; non riprodotto (ricompensa dovuta, warp, ingresso dal Percorso
  32, salva e ricarica: sempre presente) e poi l'utente ha trovato che era un
  suo errore. Nessun bug nell'NPC; resta utile il luogo nel libro.
- **Non provato in emulatore**: la camminata dal cancello di Percorso 31
  (solo BFS statica sul `map.bin`, collisioni; i salti e le MN non ci sono).
  Un salvataggio fatto *dentro* Violapoli prima dell'aggiunta del camper non
  avrebbe l'oggetto (`field.md`, template dal salvataggio): non provabile col
  `.sav` ricevuto, che è a Percorso 43.

**Handoff per la fase 8 (Opus 5.5)**
- Ricetta di prova di questa sessione: `mgba -g` con `SDL_AUDIODRIVER=dummy`
  (senza, lo schermo resta nero), un solo `mgba` vivo (`pkill -9 -x mgba`
  prima di riavviare: altrimenti la porta 2345 è del vecchio). Un demone Python
  tiene la connessione GDB e legge/scrive la RAM da una fifo; `warp` aggiunto:
  breakpoint su `DoWarp`, dal debug `Utilities → Warp to map warp` (gruppo 0,
  mappa 2 = Violapoli) si riscrive `sWarpDestination` con coordinate a scelta.
  **`gSaveBlock1Ptr` cambia a ogni mappa**: indirizzo delle var da ricalcolare
  (`vars` = SB1 + 6844).
- Restano le fasi 8-14 come in tabella (le 8-10 fatte in parallelo, sotto).

### 5.8 Fase 8, com'è stata fatta (20/12)

Fatte in parallelo con le 6-7 (altra sessione): l'utente ha chiesto le 8-10.

- **Causa (#224)**: `GroundEffect_WaterReflection` riflette lo sprite del
  giocatore e, per il Poké Ride, la cavalcatura; per il Surf nulla. Riprodotto
  sul Percorso 35 col `.sav` dell'utente (Surf con Poliwrath).
- **Correzione**: `enum ReflectionSource` (oggetto, Poké Ride, cavalcatura del
  Surf, sovrimpressione) al posto di `isPokeRide`; `GetSurfMonSpriteId` e
  `GetSurfMonOverlaySpriteId` in `surfable.c` (controllo sulla callback: dopo
  un ricaricamento o un'immersione gli id cambiano). I due riflessi li crea
  il riflesso del giocatore quando mancano (`TrySetUpSurfMonReflections`): il
  suo effetto a terra scatta una volta, spesso prima del Surf. Specchiati
  sulla stessa linea del giocatore, sotto (cavalcatura) e sopra
  (sovrimpressione) il suo riflesso come gli sprite veri. Alfa: matrice propria
  in DOUBLE (1,5× capovolta), liberata da `DestroyReflectionSprite`. Due
  guardie generali: `SetUpReflection` esce se la tabella sprite è piena (prima
  scriveva in `gSprites[MAX_SPRITES]`) e un riflesso senza palette libera
  sparisce invece di prendere la 15. Regola `overworld_encounters.md`.
- **Verifica** (mGBA, ROM con trucchi in RAM, scenari in scratchpad): ROM
  vecchia contro nuova sul Percorso 35 col Tyranitar della segnalazione,
  quattro direzioni (prima solo il giocatore, dopo anche il Tyranitar);
  Poliwrath sul Percorso 35 e sullo stagno di Violapoli (secondo lago); shiny
  (palette 9 = palette 2 del Tyranitar shiny col filtro dello stagno); alfa
  (cavalcatura, sovrimpressione e riflessi in DOUBLE; le "matrici 18-19"
  annotate qui erano 2-3 della cavalcatura più `VFLIP`: corretto nella review
  di #232, ora riflessi 5-6, bitmap `0x7f` stabile); Poké Ride
  a nuoto su Poliwrath riflette ancora; Lago d'Ira (`MB_OCEAN_WATER`) nessun
  riflesso; tabella sprite piena (trucco) e riflesso chiesto: nessun crash,
  `gSprites[MAX_SPRITES]` identico byte per byte.
- **Non provato**: ponti (nessuna mappa HnS ha ponti su acqua da Surf: i
  comportamenti "ponte" stanno in cinque interni), ghiaccio (niente Surf),
  immersione (per costruzione: sott'acqua il flag è `UNDERWATER`, la
  cavalcatura non ha la callback del Surf e i riflessi si distruggono).
- **Da far scegliere all'utente**: lo sprite della cavalcatura contiene
  l'anello d'increspatura bianco, che si specchia anch'esso (due anelli).
- **Visto per caso, non di questa fase**: surfando nello stagno di Violapoli il
  gioco è andato in crash due volte (`Jumped to invalid address`), **anche
  con la ROM senza modifiche**; non si è ripetuto a comando e potrebbe venire
  dallo stub GDB che ferma il gioco a ogni lettura. Da riprovare senza stub.
  **Causa trovata e corretta: 5.10b** (non lo stub: palette piene).

### 5.9 Fase 9, com'è stata fatta (20/12)

- **Cosa (#220)**: `UpdateOWEShinySparkles` (`wild_encounter_ow.c`, chiamata
  in `OverworldBasic` dopo `UpdateAlphaOWESprites`, prima di
  `BuildOamBuffer`): per ogni oggetto OWE shiny uno sprite con la grafica di
  `FLDEFFOBJ_SHINY_SPARKLE` e una callback propria che ripete l'animazione
  con 60 frame di pausa. Posizione ricalcolata ogni frame sulla testa dello
  sprite visibile (quello da nuoto in acqua; alfa in DOUBLE: cima = `vecY *
  4/5`), priorità dell'OWE, sottopriorità −1. Nascosta con l'oggetto
  (`invisible` di sprite o oggetto: Ball lanciata, script). Distrutta quando
  l'oggetto non è più un OWE shiny o il `localId` cambia (ricambio nello
  stesso slot); dopo un ricaricamento (`ResetSpriteData`) l'id salvato non
  passa il controllo su callback e oggetto e la scintilla rinasce. Niente
  nel salvataggio.
- **Guardie**: `CanAllocSpriteTiles(8 + OWE_SPRITE_TILE_HEADROOM)`, palette
  `GeneralFieldEffect0` caricata se manca (col meteo), `CreateSpriteUnchecked`
  (il `CreateSprite` ha un `assertf` a tabella piena). Template statico: lo
  sprite ne tiene il puntatore.
- **Trappola trovata**: `FLDEFF_OW_ENCOUNTER_SPAWN_ANIM` (0x51) non esce mai
  da `sActiveList` (preesistente: la lista si riempie di 0x51), quindi
  `FieldEffectActiveListContains` è sempre vero. Prima stella dopo 40 frame
  invece di aspettare la fine dello spawn. Il leak è corretto in 5.10b.
- **Shiny statici** (letti nel codice): leggendari e regali tirano lo shiny in
  `CreateMon` all'inizio della lotta; gli unici oggetti shiny sulle mappe
  sono decorativi (Rattata del Percorso 1, Magikarp del 20, `trainer_type`
  NONE): niente scintilla, come deciso (D3).
- **Verifica** (mGBA, `.sav` dell'utente sul Percorso 43, Force Shiny da
  trucco in RAM): scintille su tutti gli OWE shiny (anche Entei vagante), in
  loop sopra la testa (sequenza di 80 fotogrammi guardata); nascosta durante
  il lancio della Ball, sparita dopo la cattura; lotta con Girafarig shiny:
  resta fino alla transizione, dopo la fuga Girafarig e scintilla spariti e
  le altre ricreate; warp al Percorso 35: array vuoto. Safari Low Mid con
  OWE aggressivi: nessun crash (solo 6 oggetti attivi: tabella oggetti piena
  non raggiunta). VRAM esaurita a mano (bitmap delle tile tutta occupata) e
  scintille distrutte: non rinascono, nessun blocco, gli OWE si
  muovono ancora. Tabella sprite piena: provata solo col trucco (il
  `CreateSprite` del trucco ha dato la schermata blu "OUT OF SPRITE SLOTS",
  da cui `CreateSpriteUnchecked`); per la scintilla vale per costruzione.
  Follower e OWE non shiny: nessuno sprite in più (`sOWEShinySparkleIds`
  solo sugli slot shiny).
- **Non provato**: alfa shiny (a terra e in acqua), solo per costruzione (cima
  calcolata: −h per un alfa alzato di un quarto e scalato 1,5×).

### 5.10 Fase 10, com'è stata fatta (20/12)

- **Cosa (#221, D7)**: `TryAddTClonerCaughtIndicator` (`battle_interface.c`),
  chiamata da `TryAddPokeballIconToHealthbox` al posto del `return` per
  `BATTLE_TYPE_TRAINER`. Lato avversario e `CanCatchTrainerMon()` vero:
  specie con `FLAG_GET_CAUGHT` e nessuno stato = palla tenue nella tile 8
  della barra; altrimenti tile a 0 (il foglio è `gBlankGfx`, così il Pokémon
  dopo non eredita la palla). Senza TcloneR la tile non si tocca: lotte con
  allenatori identiche a prima. Niente indicatore Nuzlocke e niente stella
  shiny nelle lotte con allenatori (la stella non c'è mai stata lì, preesistente:
  non toccato).
- **Tenue = retino** (`FadeBallCaughtRow`): pixel alterni a scacchiera, gli
  altri trasparenti, così si vede il box sotto. Nessuna entry di palette,
  quindi vale da sé per le due skin, chiaro, scuro e COLOR; il bianco del tema
  scuro è rimappato come per la palla piena. Lotte selvatiche: stesso codice
  con `faint` FALSE.
- **Scelta dell'utente**: `docs/plans/open-issues-2-221/styles.png` mette a
  confronto tre stili sulle due skin in chiaro e scuro: 1 retino (quello
  messo), 2 solo contorno (in Gen 3 il contorno, entry 5, disegna anche la
  banda: esce una "G"; in scuro quasi invisibile), 3 contorno pieno e retino
  dentro (quasi la palla piena). Cambiare stile = cambiare la maschera in
  `FadeBallCaughtRow`.
- **Trappola trovata**: la skin di default dei salvataggi recenti è quella
  che il codice chiama Gen 4 (`newBattleUI` 1): la palla in VRAM è
  `gen4/ball_caught_indicator.4bpp` (indici 1, F, 2), non quella di `hns/`.
  Prima di contare indici, leggi la tile in VRAM.
- **Verifica** (mGBA, `.sav` dell'utente, ROM con trucchi in RAM per lotta
  con allenatore, TcloneR, opzioni e Pokédex; casi in
  `docs/plans/open-issues-2-221/cases.png`): Brent (Lickitung catturato) nelle
  due skin × chiaro/scuro × stile; COLOR Oro in Gen 4 scuro e Gen 3 chiaro;
  senza TcloneR niente palla; doppia di Brent con il bit di Ivysaur tolto:
  Lickitung tenue, Ivysaur niente; Brent + Ron (Gen 3 scuro): Lickitung e
  Nidoking tenui; Polverevelenosa: PSN al posto della palla, nessuna
  sovrapposizione; Lickitung KO → Ivysaur non catturato: tile vuota.
  Lotta selvatica con Lickitung catturato: tile in VRAM uguale byte per byte
  alla palla piena attesa (bianco 2→9 del tema scuro).
- **Non provato**: palla tenue con uno stato tolto in lotta (la tile torna
  dallo stesso codice delle selvatiche); Gen 3 scuro con COLOR (provato Gen 4
  scuro e Gen 3 chiaro).
- **Note per le fasi successive**: le fasi 8-10 non toccano targhette,
  dialoghi né crediti. Da sapere per le prove: un trucco in RAM agganciato a
  `OverworldCatch_UpdatePanel` (variabile EWRAM letta e azzerata a ogni
  frame) avvia lotte, dà oggetti e cambia opzioni senza menu; `CreateSprite`
  in `make hns` ha un `assertf` (schermata blu) a tabella piena, nei trucchi
  usare `CreateSpriteUnchecked`. Restano aperti, non di queste fasi: crash
  dello stagno di Violapoli e leak di `sActiveList`: corretti in 5.10b.
  Scelte dell'utente (20/12): stile 1 per la palla tenue (le palle diverse
  fra chiaro e scuro non gli piacciono molto: da rivedere a parte), due
  anelli d'increspatura per ora, scintilla così ma forse da cambiare.

### 5.10b Crash dello stagno di Violapoli (fuori tabella, 20/12)

Chiesto dall'utente dopo la fase 10 ("controlla bene il crash").

- **Riproduzione**: stato dell'emulatore in Surf nello stagno (ROM del branch
  dopo il merge delle fasi 6-7). Senza debugger un avvio su due si bloccava
  (`Illegal opcode 0000ea00` in ciclo); con lo stub GDB fermo, schermo
  congelato con un "?" spurio: **non era lo stub**. Registri al blocco: PC 4,
  modo UND, LR_und `0x0200199c` = istruzione in EWRAM (`gObjectEvents`).
- **Causa** (stack IWRAM letto, sei livelli identici fino a sfondarlo):
  `GroundEffect_Ripple` → `LoadSpritePalette` senza slot liberi (nello stagno
  sono **già tutti e 16 occupati**: riflessi, increspature, OWE in acqua con 2
  palette) → `RemoveOldestGeneratedOWE` → `RemoveObjectEvent` →
  `OnOverworldWildEncounterDespawn` (chiamata **prima** di `active = FALSE`)
  → `FldEff_OWE_SpawnAnim` → `LoadSpritePalette` → di nuovo lo **stesso** OWE.
  Codice dello svuotamento palette venuto col port degli OWE (`sprite.c`).
- **Correzione**: `sFreeingPaletteFromOWE` in `LoadSpritePalette` (una
  richiesta annidata fallisce: l'animazione di sparizione salta, poi l'OWE
  tolto libera lo slot); `FieldEffect_LoadFadedPalette` e
  `FieldEffectScript_LoadFadedPalette` non usano `0xFF` come palette
  (`UpdateSpritePaletteWithWeather(0xFF)` scriveva ben oltre il buffer);
  `RemoveOldestGeneratedOWE` non indicizza `gObjectEvents[16]`. In più il
  leak della 5.9: `FldEff_OWE_SpawnAnim` si toglie da `sActiveList` e gli
  sprite "a salto" fermano il loro effetto, non lo 0 (il "!" degli
  allenatori).
- **Verifica**: stesso stato, slot liberi riempiti da GDB e una camminata:
  ROM di prima **5 blocchi su 6** (PC 4, UND), ROM corretta **5 vive su 5**,
  un OWE tolto e il suo slot di nuovo `ffff`, NPC parlato dopo, colori
  normali. Stress casuale senza debugger, stesso stato: ROM corretta 3 prove
  da 3 minuti senza blocchi (la ROM di prima si era bloccata in 1 avvio su 7
  di quel tipo: il caso forzato è la prova vera).
- **Revisione della PR #232** (fasi 8-10 e crash, `/code-review` medio),
  quattro difetti veri, corretti:
  1. riflesso della cavalcatura alfa: `UpdateObjectReflectionSprite`
     rimetteva ogni frame `matrixNum` = matrice della cavalcatura | `VFLIP`
     (2 → 18): la matrice allocata restava persa e `SetOamMatrix` scriveva
     su una non allocata. Ora la matrice propria resta;
  2. la scintilla shiny caricava la palette con le 16 piene, cioè togliendo
     l'OWE più vecchio (magari lo shiny stesso): ora solo in uno slot libero;
  3. i tre `Load*ReflectionPalette` passavano 0xFF a
     `UpdateSpritePaletteWithWeather` (scrittura fuori da `gPlttBufferFaded`):
     ora `SetUpReflection` distrugge il riflesso;
  4. il riflesso senza palette usciva senza liberare la matrice dell'alfa.
  Verifica: `tyralpha.sav` (Tyranitar alfa a nuoto, stagno del Percorso 35):
  cavalcatura 2, sovrimpressione 3, riflessi 5 e 6, bitmap `0x7f` stabile
  dopo otto cambi di direzione (prima 18-19 e una matrice persa per riflesso).

### 5.11 Fase 11, com'è stata fatta (20/12)

- **Causa (#213)**: il nome era stampato con le entry 1/2 della pal 15 (fondo
  e lettera del dialogo); lo scuro le inverte, quindi nome RGB(5,5,5) con
  ombra RGB(28,28,28) sul corpo blu (9,14,20). Coi temi COLOR scuri (ACCENT
  chiaro) stessa inversione: lettera scura e ombra chiara.
- **Meccanismo**: lettera sulla **entry 10** (in campo nessuna grafica della
  pal 15 la usa: `message_box.4bpp` 0/1/11-14, `name_box.4bpp` 0/1/11/13-15,
  testi 1-9, nessun `{COLOR DYNAMIC}` nei testi di campo), ombra sulla 13
  (bordo), corpo sulla 15. Lettera chiara o scura scelta per contrasto WCAG
  (`SetPlateColors`); le entry si scrivono in `DrawNamebox`, perché
  `Task_DrawFieldMessage` carica la palette della box dopo lo spawn.
  Classe dal puntatore del nome (`GetSpeakerTrainer`). Regola
  `speaker_names.md` §Colore.
- **Verifica** (mGBA, **`.sav` dell'utente**, Percorso 43, savestate davanti a
  Brent, tema scritto in RAM: SB3 +47 bit 0x04, +96 bit 3-4): 8 temi × 3 ROM
  (prima, nuova senza colore di classe, nuova con Pokémaniaco viola di prova).
  Contrasto lettera/corpo: chiaro DEFAULT 4,9 invariato (Oro 4,97, Argento
  6,6, Cristallo 5,83, invariati: ombra da (12,12,12) a (9,8,11)); **scuro
  DEFAULT 2,97 → 4,9**; scuri Oro/Argento/Cristallo 7,33/6,94/6,94 con ombra
  chiara → 9,6/9,21/8,26 senza ombra. **Dialogo identico al pixel** alla ROM
  di prima nelle 16 combinazioni (righe 119-160 e bordo a destra della
  targhetta; escluse le celle di mappa con sprite che si muovono).

### 5.12 Fase 12, com'è stata fatta (20/12)

- Tabella `src/data/speaker_plate_colors.h`: 40 classi HnS in 9 famiglie
  (acqua, aperto, ragazzi, combattenti, mistici, appassionati, eleganti, duri,
  altri), **scelta dall'utente** dai fogli renderizzati (ricolorando la
  targhetta vera dell'emulatore). Tutte ≥ 4,5:1 con la loro lettera; Sciatore,
  Gemelle e Ombrellino chiari, lettera scura.
- **Decisione dell'utente**: classi di storia (capipalestra Johto e Kanto,
  Superquattro, Campione, rivale, admin Rocket, Frontier Brain, professore)
  senza colore. Prima della lotta parlano col nome `SP_NAME_*` dall'aspetto;
  dopo, `SetScriptSpeakerToTrainer` dà il nome della tabella allenatori: con
  una voce cambierebbero colore a metà dialogo.
- **Verifica**: ROM usa-e-getta con un byte in EWRAM che forza la classe,
  Brent dal savestate, chiaro e scuro: Pokémaniaco, Nuotatrice, Montanaro,
  Sciatore, Ragazzo, Gemelle, Karateka, Team Rocket, Ombrellino = colori dei
  fogli; Capopalestra = blu del tema. ROM finale: passante "ROCKET" nel
  cancello del Percorso 43 e personaggio con nome ("LANCE", aspetto scritto
  in RAM sul Rocket) col corpo del tema (74,115,165), lettere bianche.
- `speaker_names.md` aggiornata (Kanto della fase 4 spostato in
  `docs/claude/speaker-names-history.md`: la regola superava 8 KB).
- **Non provato**: FRAME TYPE 21 (entry 13 = grigio GBC (5,6,6), ombra un po'
  più scura; per il colore della lettera non cambia nulla); i compagni della
  Torre Lotta (`gBattlePartners`, stesso codice).

**Handoff per la fase 13 (Sonnet 5.5)**
- Nessun legame con le targhette. Strumenti di questa sessione (savestate
  F1/Shift+F1 su `mgba -g`, demone GDB a socket, `trainerType` a 0 in
  `gObjectEvents` +7 per passare davanti a un allenatore senza lotta) in
  `docs/claude/emulator.md`.

### 5.13 Fase 13, com'è stata fatta (20/12)

- **Testo deciso dall'utente** (D6), dopo che la prima bozza è stata
  rifiutata: nome dell'hack "Heart and Soul Plus"; lui è direttore e
  sviluppatore principale **e** playtester (non solo TcloneR); crediti di
  tutte le fonti del `README.md` §Credits **senza duplicare** chi è già nei
  crediti di H&S (RavePossum, Phantonomy, Grintoul, Pokeemerald Expansion);
  una pagina **verso la fine** che dice che Claude è stato usato per le sole
  parti nuove di Plus, non per Heart & Soul né per il lavoro accreditato.
  Tutto in inglese.
- `src/data/credits_hns.h`: `PAGE_HNS_TITLE` ora ha "POKéMON HEART & SOUL" /
  "PLUS" / "Credits"; 7 pagine nuove `PAGE_PLUS_*` fra il titolo e il
  Director di H&S (sviluppatore e tester, Soulgold, sfondi di lotta, Team
  Aqua's Asset Repo, menu, Ride System, Pokémon selvatici); `PAGE_PLUS_AI`
  ("About This Hack") dopo l'ultimo playtester, prima dei crediti di Emerald.
  `PAGE_COUNT` passa da 56 a 64: `PAGE_INTERVAL = PAGE_COUNT / 9` ricolloca le
  9 scene da sola (controllato: scene bici e mostri ancora alternate).
- **Larghezza**: la riga più larga ("Director and Lead Developer", "Skeli789
  and the CFRU team", "credited here are not covered.") sta nei 240 px;
  centrate con `GetStringCenterAlignXOffsetWithLetterSpacing`.
- **Verifica**: ROM usa-e-getta con `SetMainCallback2(CB2_StartCreditsSequence)`
  all'inizio di `CB2_InitTitleScreen` (non committata), screenshot ogni
  secondo per 7 minuti: tutte le pagine nuove viste, nessuna riga tagliata,
  la pagina AI fra l'ultimo playtester e i crediti di Emerald, poi THE END e
  il giro ricomincia. ROM finale ricostruita senza lo strumento.
- `.srm` non serve. `CHANGELOG.md` aggiornato.
- **Fuori tabella, chiesto dall'utente nella stessa sessione**: title screen
  col nome "Heart & Soul Plus" da un suo mockup: pillola dorata PLUS fra due
  Poké Ball sotto l'ovale, al posto del "+". Sprite 64×64 per metà, palette
  e misure in `title_screen.md`. Poi, su richiesta, logo, pillole e versione
  centrati sul faro (x 119,5; HnS li aveva a 116): visto in mGBA, logo 120,
  ovale 119,5, versione 79-161, animazione d'entrata uguale; la pillola copre la cima della
  lanterna del faro.

**Handoff per la fase 14 (Opus 5.5)**
- Nessun legame con i crediti. Strumenti dell'emulatore (savestate F1/Shift+F1
  su `mgba -g`, demone GDB a socket, `trainerType` a 0 in `gObjectEvents` +7)
  in `docs/claude/emulator.md`. Il toolchain non c'era in questa sessione:
  `apt-get update` poi `gcc-arm-none-eabi binutils-arm-none-eabi
  libnewlib-arm-none-eabi`.

### 5.14 Fase 14, com'è stata fatta (20/12)

- **`/code-review` medio sull'intero diff** (`origin/master...plan`): due
  rilievi, tutti e due nei riflessi degli alfa (fase 8), verificati nel codice
  prima di correggerli. Un riflesso **fermo** (ghiaccio) copiava modalità DOUBLE
  e matrice dello sprite riflesso, e `UpdateObjectReflectionSprite` ci metteva
  `matrice | VFLIP` = un'altra matrice (2 → 18); da questo piano
  `DestroyReflectionSprite` liberava ogni riflesso DOUBLE, quindi anche quella
  matrice non sua (azzerata a identità). Il secondo (riflesso fermo di una
  cavalcatura alfa del Surf) in HnS non si raggiunge: niente Surf sul ghiaccio
  (5.8).
- **Correzione** (`src/field_effect_helpers.c`): `SetUpReflection` mette un
  riflesso fermo di uno sprite affine in OFF con `matrixNum` 0; solo i riflessi
  di cavalcatura e sovrimpressione del Surf liberano una matrice
  (`OwnsOamMatrix`); il verso del riflesso di uno sprite affine viene dal
  frame (`IsReflectedSpriteHFlipped`), non dal bit 3 dell'indice di matrice.
  Quest'ultimo valeva anche per il riflesso sull'acqua di un follower alfa
  rivolto a est (preesistente, dal piano `overworld-catch`): **non visto in
  emulatore**, nessun punto trovato con acqua che riflette sotto un follower.
  Regola `overworld_encounters.md`.
- **Verifica della correzione** (mGBA + GDB, salvataggio dell'utente con il
  bit alfa del Vileplume in testa alzato in RAM, byte 0x13): Grotta Gelata
  B1F, striscia x=26 a destra del ghiaccio (il controllo del riflesso guarda
  x±1). Riflesso del follower: OFF, `matrixNum` 16 (solo VFLIP), `still` 1;
  follower DOUBLE con matrice 2; `gOamMatrixAllocBitmap` 0x7. Sul ghiaccio
  (follower nascosto) riflesso distrutto, bitmap 0xb = riflessi 0-1 più la 3
  di un alfa selvatico vivo: nessuna matrice liberata per sbaglio.
- **Cancello, col `.srm` dell'utente** (PLUS.11, ROM del branch più la
  correzione): carica (Mark, 120, 6 medaglie); **opzioni** lette e coerenti
  (Generale, Overworld, Lotta: FAST INTRO ON, GEN 4, DARK); **FAST INTRO**:
  tre lotte selvatiche con OWE sul Percorso 43, già al primo screenshot dopo
  il nero Pokémon e riquadri fermi; **cattura nuova**: copia del salvataggio
  con il bit "catturato" di Flaaffy e Girafarig tolto (checksum ricalcolato,
  Pokédex 118), Flaaffy preso con la Ball rapida, pagina del Pokédex, poi
  sfondo uguale al pixel a prima della pagina sulle 14 righe alte (0 pixel
  diversi; specchiato: 4619); **Surf**: mare del Percorso 40 e stagno del
  Percorso 35, riflessi di giocatore e cavalcatura nelle quattro direzioni,
  verso giusto a est. Visto di passaggio: menu squadra SwSh senza striscia
  grigia (#226), titolo con la pillola PLUS.
- **Documenti**: titolo di `title_screen.md` e indice di `CLAUDE.md`
  ("pillola PLUS, centratura e versione"), voce del `CHANGELOG.md` sulla
  centratura sul faro (le due note opzionali della review di #234);
  `quest_book.md` e `overworld_catch.md`, già sopra gli 8 KB su `master`,
  riportate sotto senza togliere fatti; `CHANGELOG.md` con la correzione del
  riflesso; piano spostato fra i chiusi in `README.md`.
- **CI**: vedi le PR di questa fase e di chiusura.

- **`/pr-review` della PR di chiusura #236** (diff intero, `9ca69dd`): due
  rilievi. Il primo (vettori del riflesso di una cavalcatura alfa tornata
  normale) **non regge**: `UpdateObjectReflectionSprite` li ricopia dalla
  cavalcatura a ogni frame prima del blocco del Surf. Il secondo **sì**
  (5.10b): un OWE che sparisce con le palette piene, se è il solo (o primo a
  pari età: la sua età è già 0), viene riscelto dal ciclo di
  `LoadSpritePalette` dentro la sua stessa rimozione: rimosso due volte (lo
  sprite liberato può essere già quello dello spruzzo) e `RoamerMove(0)` con
  la categoria azzerata. Correzione: `sOWEBeingDespawned` in
  `wild_encounter_ow.c`, saltato da `GetOldestActiveOWESlot`. **Verifica**:
  ROM strumentata usa-e-getta (palette forzata piena per l'animazione, età a
  pari merito, rimozione del primo slot, contatori in EWRAM letti con GDB) sul
  Percorso 43 col `.sav` dell'utente: branch del piano rimozioni doppie 1,
  `RoamerMove` 1; con la correzione 0 e 0, gioco che prosegue.

**Handoff (dopo il piano)**
- La PR di chiusura `plan/open-issues-2` → `master` si unisce con un merge
  commit. #223 e #214 restano da pianificare (D1).

## 6. Scartato, e perché

- **#223 e #214 in questo piano** (D1): troppo grandi per una fase; il
  censimento ha decisioni sue (mappe, premi, salvataggio) e i simboli dei
  tipi sono ancora una valutazione.
- **#225: registrazione tolta, o ricerca su SELECT**: l'utente ha scelto
  L+R (D2).
- **#216: saltare anche i testi d'inizio lotta**: l'utente vuole solo lo
  scorrimento (D5).
- **#220: emote nuova in stile HGSS**: grafica da disegnare; si riusa la
  scintilla che c'è (D3).
- **#213: colore per tipo della squadra o per singolo allenatore**:
  scelta la classe (D4).
