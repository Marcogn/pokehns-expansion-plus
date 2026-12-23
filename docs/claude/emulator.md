# Emulatore: guida completa

Letta su richiesta da `CLAUDE.md` §3. Non è caricata in automatico.

mGBA gira headless e si pilota. Vale l'investimento: è così che sono stati trovati
i bug che l'analisi statica non vedeva.

```sh
apt-get install -y --no-install-recommends mgba-sdl xvfb xdotool imagemagick
Xvfb :99 -screen 0 800x600x24 &
DISPLAY=:99 SDL_AUDIODRIVER=dummy /usr/games/mgba pokehns.gba &   # in background
```

- Tasti: A=`x`, B=`z`, Start=`Return`, Select=`BackSpace`, L=`a`, R=`s`, frecce.
- Input: `xdotool windowfocus --sync $(xdotool search --class mgba|head -1)` e poi
  `xdotool keydown/keyup` (non `--window`: SDL ignora XSendEvent).
- Screenshot: `import -window root out.png`, poi
  `convert out.png -crop 240x160+280+220 +repage -scale 200% zoom.png`.
  **2× e non 4×**: un'immagine costa `⌈w/28⌉ × ⌈h/28⌉` token (patch di 28 px,
  doc Anthropic "Vision"), quindi 480×320 ≈ 216 token contro ≈ 805 a 960×640,
  e sono screenshot ripetuti a ogni passo. A 2× testo, icone dei tasti e numeri
  degli HP si leggono (provato su `docs/screenshots/options.png` e
  `battle_dark.png`); a 1× (240×160, ≈ 54 token) i glifi piccoli diventano
  incerti e la doc avverte che sotto i 200 px per lato il modello sbaglia di
  più. Il 400% solo per guardare un dettaglio, su un crop piccolo; i colori si
  misurano comunque da script, non a occhio.
- L'emulatore è lento sotto Xvfb: servono attese di 2-3 s fra i tasti.
- Menu debug in overworld: tieni **R** e premi **START**
  (`DEBUG_OVERWORLD_MENU` in `include/config/debug.h`, già TRUE).
  Da lì: `Trainers… → Try Battle` entra in lotta in pochi passi.
- Il salvataggio dell'utente è un `.srm`: copialo come `pokehns.sav` accanto alla ROM.

**Misura i pixel invece di fidarti dell'occhio.** Campionare i colori del crop e
risalire alle entry (`#292929` → `RGB(5,5,5)`) ha risolto in un colpo un problema su
cui l'analisi statica girava a vuoto da un'ora.

Con un salvataggio dell'utente già su una rotta con erba la lotta selvatica si
raggiunge camminando avanti e indietro (~15-20 passi). Attenzione: se l'opzione
`WILD BATTLES` è su OFF non succede niente e sembra un bug dell'emulatore.

Due accorgimenti che fanno risparmiare molto tempo:

- avvia `Xvfb` e `mgba` con `setsid nohup ... &`, altrimenti muoiono con la shell
  e ci si ritrova senza display a metà sessione;
- dopo **ogni** passaggio di menu fai uno screenshot e guardalo prima del passo
  successivo. Contare i `Down` alla cieca porta ad aprire le opzioni dal *title
  screen* invece che dal gioco, e te ne accorgi tre schermate dopo.

**ROM strumentata**: quando una feature non si vede e l'analisi statica non
conclude, la via più rapida è una build usa-e-getta con una condizione forzata
(es. `return FALSE;` in cima a `ShouldHideTypeIcon`) o una posizione forzata al
centro schermo. Due build da tre minuti hanno chiuso un problema su cui il
ragionamento girava a vuoto da un'ora. Ricordati di `cp` del file prima.

Spostate in `docs/claude/overworld-catch-history.md` (in fondo): **foto frame per
frame con GDB** (breakpoint con `commands`, `gSprites`) e **screenshot del README**
(debug per squadra e Ball, titolo con la versione).

## Memoria, musica e ora via GDB

- **Leggere il brano in riproduzione, per verificare la musica.** Con
  `mgba -g` (stub GDB, porta 2345) si legge la memoria con un client di dieci
  righe in Python (`$` + `m<addr>,<len>` + checksum). `gMPlayInfo_BGM` (da
  `nm pokehns.elf`) ha il puntatore all'header del brano al primo campo: lo si
  confronta con gli indirizzi dei simboli `mus_*` (`nm`) e si ha il nome. Per
  l'ora, `mgba` non ha opzioni RTC: si lancia con `faketime -f "@2026-10-12
  23:00:00" /usr/games/mgba ...`. Le stesse due scritture in RAM (`M<addr>,...`)
  permettono di dare mosse a un Pokémon: struct a bitfield cifrata
  (`personality ^ otId`), mosse negli 11 bit bassi dei primi quattro u16 della substruct
  indicata da `sSubstructOffsets[1][personality % 24]` (i 5 alti sono altro),
  checksum a somma di u16 da ricalcolare.

**Più letture della RAM nella stessa sessione**: lo stub di `mgba -g`
accetta una sola connessione e non fa detach (`E07`): un `gdb -batch` per ogni
lettura non va, la seconda connessione resta appesa. Funziona un solo
`gdb-multiarch` sempre aperto, alimentato da una fifo (`tail -f fifo |
gdb-multiarch`), con `continue &` dopo il collegamento e `interrupt` / `dump
binary memory` / `continue &` per ogni lettura. `pokehns.elf` non ha
informazioni di debug: gli indirizzi si prendono con `nm`, gli offset dei campi
compilando un `offsetof` con i flag del Makefile (`-mthumb -mabi=apcs-gnu
-march=armv4t -iquote include -DPOKEMON_HNS`). `gSaveBlock1Ptr` punta dentro
`gSaveblock1` con uno spostamento casuale (ASLR): si legge il puntatore, e lo si
rilegge dopo ogni ritorno al campo.

Trappole di sessione:

- **`gdb` su un file con `sed -i` perde l'output**: `sed -i` crea un file nuovo
  e `gdb` continua a scrivere su quello cancellato. Leggere da
  `/proc/<pid di gdb>/fd/1`.
- **I breakpoint con `commands ... continue &` perdono colpi**: non usarli come
  prova di "non chiamato", guarda i dati in RAM (o un watchpoint).
- `interrupt` è asincrono: aspetta "SIGINT" nell'output prima dei comandi.
- **Decodificare un Pokémon in RAM**: `struct Pokemon` 100 byte, sicuri a +32, 4
  sottostrutture da 12 byte cifrate con `personality ^ otId`, ordine
  `sSubstructOffsets[tipo][personality % 24]`; IV nel secondo u32 della
  sottostruttura 3, `abilityNum` bit 29-30 del terzo.
- **Misurare in frame, non con l'orologio**: ogni lettura ferma il gioco ~0,7 s;
  contatore `gMain.vblankCounter1` (`gMain` + 0x20).
- Mai `pkill -f` con una parola che compare nel comando stesso: uccide la shell.
- `xdotool search --class mgba` restituisce **due** finestre: i tasti arrivano
  solo all'ultima (`tail -1`).

## Nuova partita per i test

**Nuova partita in mGBA, per i test**: la camera della camera da letto è sul
bordo della mappa (metà schermo nera) e la scena aspetta input: **non è un
freeze**, l'ho scambiato per uno e ho perso tempo con un A/B. Il personaggio
però non cammina finché la scena non finisce; conviene saltare con il debug:
`Flags & Vars → Toggle Fly Flags`, poi `Utilities → Warp to map warp` (gruppo e
numero da `data/maps/map_groups.json`, es. Violet Gym = 3/5).

## Teletrasporti, scenari e NPC che vagano (sessione TcloneR, 23/10)

- **Warp di debug**: `Utilities → Warp to map warp…` chiede gruppo, mappa e
  numero di warp, che si impostano come gli altri campi numerici del menu
  (Destra/Sinistra cambia il passo, +1, +10, +100; Su/Giù il valore). Gruppo e numero da
  `data/maps/map_groups.json` (indice del gruppo in `group_order`, indice
  della mappa nella sua lista: Azalea 0/3, Goldenrod 0/4, Mahogany 0/9,
  Cerulean 0/34); il warp *n* è l'*n*-esimo di `warp_events` del `map.json`.
  `Give X → Give item XYZ` vuole l'id numerico dell'oggetto (TcloneR 903).
- **Molti casi di uno stesso dialogo: scenari in una ROM strumentata.** Uno
  script di debug che incrementa una var libera e, con un `switch`, imposta
  var e flag della storia e fa `warp` davanti all'NPC; un secondo script che
  ripete lo scenario corrente. Sedici varianti di dialogo provate in
  un'ora, contro una nuova partita per ognuna. `debug.inc` va ripristinato
  prima del commit (copia in scratchpad), e la ROM consegnata ricompilata
  senza.
- **Un NPC che vaga (`MOVEMENT_TYPE_WANDER_AROUND`) non si lascia
  pilotare**: premere A alla cieca non lo trova mai davanti, e premere una
  direzione sposta il giocatore. Per controllare i testi conviene una build
  usa-e-getta con l'NPC fermo; il vagare si guarda a parte nella build vera.
- **Fogli di contatto**: un `import` dopo ogni pressione di A e `montage
  t_*.png -tile 4x -geometry 240x160+2+2` danno un dialogo intero in
  un'immagine sola, comodo da leggere e da consegnare all'utente.
- **Dopo un riavvio del container Xvfb non c'è più** (`Can't open display`)
  mentre gli strumenti installati restano: rilanciare `Xvfb` prima di `mgba`.
- Modificare un `.sav` a mano (checksum per settore): `.claude/rules/save.md`,
  sezione `SAVE_VERSION 9`.

## Misurare gli OWE e trappole di sessione (overworld-catch fase 1, 16/11)

- **`mgba -g` non fa partire il gioco finché GDB non si collega**: schermo
  nero e nessun tasto. Si collega `gdb-multiarch` (`target remote :2345`,
  `continue &`) e **poi** si pilotano i menu con `xdotool`.
- **Un salvataggio fatto su una mappa con OWE li ripristina** (stanno in
  SaveBlock1): prima di contare gli spawn, ricarica la mappa con il
  teletrasporto di debug. Quel salvataggio è anche il caso di prova di
  `TryRemoveOWEAboveCap` (6 OWE salvati con i tetti vecchi).
- **Un tocco di `xdotool` di 0,15 s gira soltanto il giocatore**: per fare un
  passo servono ≥ 0,35 s di `keydown`.
- **Il teletrasporto di debug alla Verdanturf Mart (gruppo 37, mappa 3) manda
  in errore anche la ROM originale** (`Jumped to invalid address 01D001D0`):
  le mappe di Hoenn non si raggiungono dal debug. Negozi di Johto: Azalea
  Mart = gruppo 4, mappa 1.
- `Give X → Give item XYZ` parte da 1 e il numero a schermo è l'id (Nest Ball
  8, Heal Ball 6, Luxury Ball 14); **un prezzo si verifica meglio leggendo la
  ROM**: `gItemsInfo` (da `nm`), struct da 0x2C byte, `price` è il primo `u32`.

## Debug: variabili e stati (sessione small-features-1, 26/10)

- `Flags & Vars → Set Var XYZ…` mostra l'indice **decimale** (0x4000 = 16384):
  la riga sotto dà l'esadecimale, controllala (0x40C2 = 16578). Passo del
  campo: Destra/Sinistra 1 → 10 → 100.
- `Party → Edit Pokemon → Inflict Status1 → Party-wide` dà uno stato a tutta
  la squadra (c'è anche Frostbite); `Give X → Give item XYZ` vuole l'id
  decimale (Ice Heal 46). Il cursore dei menu debug si azzera a ogni apertura.
- La nuova partita: le pagine delle opzioni si scorrono con **R**, l'ultima
  chiede conferma; poi la scena della camera resta ferma ma R+Start apre il
  debug lo stesso.

## Lanci, bersagli e ordine nel frame (overworld-catch fase 3, 17/11)

- **Il salvataggio dell'utente ha `EASY CATCH` acceso**: ogni Ball cattura.
  Per provare un fallimento va spento (`challengeSettings` byte 31, bit
  0x08; `gSaveblock3 + 16 + 31`). Bit di sfida utili, stesso blocco:
  Nuzlocke byte 6 bit 0x04, flag delle zone dal byte 12, `skipNicknamePrompt`
  byte 31 bit 0x10. Si trovano compilando una `const struct` con un solo
  campo a 1 e guardando `.rodata`.
- **Spostare un OWE da GDB**: `currentCoords` e `previousCoords` (+0x10,
  +0x14); la grafica resta dov'era ma la logica usa le coordinate. Specie:
  `graphicsId` (+4) = `0x4000 | specie` (`0x1000` femmina). Fra due comandi
  però cammina: per prove a tempo serve una ROM usa-e-getta con
  `WanderAround_Step4` che torna subito al passo 1.
- **Due eventi nello stesso giro del ciclo**: breakpoint (senza `commands`)
  sulle due funzioni e, dal primo colpo, anche sulla funzione chiamata una
  volta per frame fra le due: se il secondo evento arriva prima di un
  secondo colpo di quella, è lo stesso giro. `vblankCounter1` da solo non
  basta: avanza anche dentro un frame lento.
- **Confrontare una formula prima e dopo un refactor**: nella ROM di prova
  si tiene la versione vecchia (`git show <commit>:file`, rinominata) accanto
  alla nuova e si scrivono i due risultati in EWRAM a ogni chiamata.
- In lotta R lancia `gBallToDisplay`: scriverlo da GDB e premere R evita
  la borsa. Stato di un battler: `gBattleMons[i]` da 136 byte, `hp` +42,
  `status1` +80.
- Un `g.py`/`ram.py` per comando ferma il gioco ogni volta: due pressioni
  "a 0,5 s" possono distare pochi frame di gioco. Per vincolare l'ordine si
  allunga un timer in RAM invece di contare sul tempo.

## Partita nuova veloce e ROM con trucchi (overworld-catch fase 5, 17/11)

- Toolchain assente in un container nuovo: `apt-get update` e poi
  `gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi libpng-dev`;
  senza `update` i pacchetti dell'emulatore non si trovano.
- L'intro di una partita nuova costa ~4 minuti di `xdotool`: una volta in
  overworld si salva in gioco (Start → Start nel menu a strisce → Sì) e le build
  successive ripartono da Continue (il `.sav` accanto alla ROM).
- **ROM con trucchi**: una `Cheat()` chiamata da `OverworldCatch_Update` che
  legge una variabile `volatile u8` (indirizzo da `nm`, in IWRAM) scritta da
  GDB (`interrupt`, `set var *(unsigned char*)0x... = N`, `continue &`) dà
  flag, Pokémon e Ball, o li toglie. Si compila e si ripristina il sorgente.
- Il tema scuro scritto in RAM (`gSaveblock3 + 16 + 31`, bit 0x04) non si
  vede finché le pal 14/15 non si ricaricano: la prima schermata dopo è chiara.

## Un client RAM senza GDB e passi contati (overworld-catch fase 9, 20/11)

- **Al posto di `gdb-multiarch`**: un demone Python tiene l'unica connessione
  allo stub di `mgba -g` (porta 2345; `+` per ogni pacchetto, `c` per
  ripartire, byte `0x03` per fermare, `m addr,len` / `M addr,len:hex`) e
  serve le richieste su un socket unix. Ogni lettura ferma e riparte il
  gioco da sé. **Letture oltre ~256 byte danno `E06`**: spezzarle; le
  risposte possono essere compresse (`X*N` = X ripetuto N-29 volte).
  Avviarlo **dopo** che mgba ascolta (connection refused se troppo presto).
- **Camminare di una casella**: `keydown`, attendere che `currentCoords`
  (+0x10) cambi, `keyup`. Con AUTORUN acceso un tocco di 0,3 s fa 2-4
  caselle; il primo tocco in una direzione nuova può solo girare.
- **Il Mart di Cherrygrove** a inizio storia vende solo Potion e Antidote:
  la lista per medaglie si prova a Violet (gruppo 3, mappa 1).
- Una prova che "tiene L per guardare il pannello" e lo rilascia senza
  scorrere **cambia modalità** Ball/Pokémon: tenerne il conto.
- **Spostare un OWE accanto al giocatore fa partire lotte** (i cacciatori ti
  toccano): per provare la collisione con la Ball a terra si scrive un
  record di `sCatch.throws` (48 byte: stato a 0, timer a 1, `spriteId` 64 a
  12, `landX/Y` a 34, bit `landBlocks` a 38) in un posto senza OWE.

## Lanci mirati e lotte di prova (side-quests fase 2, 28/11)

- **Coordinate degli oggetti = mappa + 7** (`MAP_OFFSET`): il giocatore sul
  warp (56,25) del Percorso 36 sta a `currentCoords` (63,32).
- **Mirare a un OWE che si muove non funziona**: la Ball va dove stava. ROM
  strumentata con un byte di trucchi letto da `OverworldCatch_Update`:
  `FreezeObjectEvent` su tutti gli OWE (`trainerType` 0xFF), poi
  `Unfreeze`; "notato" forzato con `warpArrowSpriteId |= 0x80`. Il ciclo che
  funziona: OWE liberi, a ogni lettura si cerca uno allineato entro 5
  caselle, **lo si congela subito**, ci si gira e si lancia (R). Una cattura
  (banner) li scongela tutti.
- **Girarsi senza muoversi**: con AUTORUN acceso anche un tocco di 0,03 s fa
  un passo; con B tenuto (passo lento) un tocco di 0,05 s gira e basta, e il
  passo lento non si sente. **Il polling della RAM ferma il gioco**: aspettare
  0,3 s fra una lettura e l'altra, se no un passo non finisce mai.
- **Stub GDB**: la risposta a una scrittura `M` è `OK`; un client che salta
  i pacchetti che cominciano per `O` (output della console) aspetta per
  sempre.
- **EASY CATCH** (SB3 +0x2F bit 3) rende ogni cattura `CAPTURE_GUARANTEED`:
  niente dadi, niente critica. Il `.sav` dell'utente ce l'ha acceso.
- Lotta selvatica a OVERWORLD CATCH spenta: correre su e giù nell'erba del
  Percorso 35 nord (mappa (30,9)); i selvatici inseguono e toccano. Nella
  borsa il cursore ricorda la tasca e la Ball; dalla prima voce Su va su
  CLOSE BAG.
- Gli OWE in acqua nascono **solo in Surf**: lo stagno del Percorso 35 si
  raggiunge dal warp 0 (cancello di Fiordoropoli), riva est a (25,31).

## Trucchi su Select e lanci di prova (side-quests fase 6, 29/11)

- **Select da solo in campo apre lo script "An item in the BAG can be
  registered"**: blocca i controlli e il suo `releaseall` **scongela tutti gli
  oggetti**. Un trucco su "Select + tasto" va premuto con i due tasti nello
  stesso `keydown`, e un OWE congelato va ricongelato a ogni frame finché non
  si lancia.
- **Il lancio vuole `FLAG_SYS_POKEMON_GET`** (`OverworldCatch_TryThrow`):
  `ScriptGiveMon` non lo alza. La Ball lanciata è `gLastThrownBall` se è in
  borsa; in lotta R lancia la stessa (`gBallToDisplay`).
- Un OWE da piazzare davanti al giocatore: farlo **qualche decina di frame
  dopo** il tasto (il giocatore si sta ancora girando o fa un passo), con
  `MoveObjectEventToMapCoords` (sposta anche lo sprite).
- Lotta selvatica di prova: `CreateScriptedWildMon` + `BattleSetup_StartScriptedWildBattle`.
  Un Unown in lotta ha lo sprite della A qualunque sia la lettera (la lettera
  sta nella personality).
- Una `static` inizializzata a un valore diverso da zero in `overworld.c` va
  in `.data`, che il linker scarta: errore di link. Usare 0 come "nessuno".
- Gli NPC del laboratorio delle Rovine vagano: nella ROM di prova
  `FreezeObjectEvent` su tutti a ogni frame (a controlli liberi).
- Un salvataggio in gioco seguito subito da `pkill mgba` può non arrivare sul
  `.sav`: aspettare qualche secondo dopo "SAVING..." e controllare l'ora del file.

## Meteo e animazioni di lotta (battle-messages fase 3, 07/12)

- **Meteo da GDB** al menu della lotta: `gBattleWeather` (u32, bit = `1 <<
  BATTLE_WEATHER_*`: sole 0x08, sabbia 0x20, grandine 0x40, neve 0x80, nebbia
  0x100) e `weatherDuration` a `gBattleStruct + 0xD0` (u8; con *n* si vedono
  *n*-1 turni "continua" e la fine al turno *n*).
- **Animazioni generali** (meteo, stato, aura): breakpoint su
  `BtlController_EmitBattleAnimation`, id in `r2`. Le mosse non passano da lì.
- **PS a 999** per tenere viva la lotta (`gBattleMons[i]` + 42) non reggono a
  una cura: torna al massimo vero. Il selvatico può anche essere il vagante
  (Entei), che scappa al primo turno.

## Teletrasporto a coordinate e lotte veloci via GDB (rocket-infiltrators fase 8, 10/12)

- **Teletrasporto a una casella qualsiasi**, anche su mappe senza `warp_events`:
  `break DoWarp`, poi dal debug `Utilities → Warp to map warp` con A fino in
  fondo; al breakpoint si sovrascrive `sWarpDestination` (`nm`: `mapGroup`,
  `mapNum`, `warpId` s8 a +0/+1/+2, `x`, `y` s16 a +4/+6; `warpId` -1 per usare
  le coordinate), `delete`, `continue &`. Coordinate di mappa, senza
  `MAP_OFFSET`. Con x/y fuori mappa si atterra in un punto a caso.
- **Lotta vinta in un colpo**: a lotta iniziata, in `gEnemyParty` (100 byte a
  Pokémon) PS a +86 = 1, PS massimi a +88 alti, velocità a +94 = 1; stesso per
  `gBattleMons[1]` (136 byte: PS +42, PS massimi +46, velocità +6). **I PS
  massimi vanno alzati**: con PS 1/1 Vigore (Steelix) tiene il Pokémon a 1 per
  sempre. Il PP della prima mossa del giocatore si esaurisce dopo una decina di
  KO: `gBattleMons[0].pp[0]` a +37.
- **Fine lotta senza guardare**: `gMain.callback2` (`gMain`+4) vale
  `BattleMainCB2` finché la lotta dura; fra un tasto e l'altro si confronta con
  `nm` e ci si ferma appena torna `CB2_Overworld`, così i tasti non mangiano i
  testi della scena dopo.
- **Un solo script alla volta sullo stub**: due script che mandano
  `interrupt`/`continue` in parallelo (uno in background rimasto vivo) si
  sfasano e GDB risponde "target is running" a tutto. Fermare il primo.
- **`gSaveBlock1Ptr` cambia a ogni cambio di mappa**: ricalcolare l'indirizzo dei
  flag a ogni lettura (`*(unsigned int*)gSaveBlock1Ptr + offsetof(flags)`).

## NPC che vagano fermati dalla RAM (side-quests, chiusura, 12/12)

- **Fermare un NPC che vaga senza ROM strumentata**: in `gObjectEvents[i]`
  (0x24 byte; grafica u16 a +4, `localId` a +8, coordinate a +0x10 con
  `MAP_OFFSET`) scrivere 1 nel bit 0 del byte +1 ferma l'NPC dov'è (provato:
  fermo per 8 s dopo la scrittura). Dopo un dialogo tornava a vagare:
  per riparlarci va rifermato (la causa, `release`, non è stata isolata).
- **R+START del debug è incostante** con tocchi corti: tenere R 0,6 s prima di
  START e guardare lo schermo prima dei tasti dopo, se no le frecce muovono il
  giocatore.
- Un passo sicuro: `keydown` finché `currentCoords` del giocatore (oggetto 0,
  +0x10) non cambia (`step.py` nella scratchpad della sessione), come sopra.

## ROM a scenari: nuova partita che salta l'intro (open-issues-2 fase 1-2, 19/12)

Per provare uno stato preciso (una scena, una mappa, un tema) senza i 4 minuti
dell'intro e senza `.sav`: una build **usa-e-getta**, mai nel commit
(`git checkout` dei due file e `rm include/dbg_cfg.h` prima di committare, poi
ricompila la ROM vera).

- `include/dbg_cfg.h` con `DBG_SCEN`, `DBG_THEME`, `DBG_DARK`, `DBG_STYLE`;
  cambiarlo ricompila solo i file che lo includono (~40 s a ROM).
- `StartNewGameSceneHns` (`oak_speech_hns.c`): `SetMainCallback2(CB2_NewGame);
  return;` in cima. In `CB2_NewGame` (`overworld.c`), dopo `NewGameInitData()`:
  una `DbgSetup()` che scrive nome, squadra, opzioni, var/flag, oggetti e chiude
  con `SetWarpDestination(MAP_GROUP(m), MAP_NUM(m), WARP_ID_NONE, x, y);
  WarpIntoMap();`.
- **Trappole trovate**: `CreateMon` lascia gli HP a 0 (squadra "KO", il follower
  non esce): `CalculateMonStats` + `SetMonData(MON_DATA_HP)`. L'icona Squadra
  della striscia compare solo con `FLAG_SYS_POKEMON_GET`. **`followerEnable ==
  1` spegne il follower** (polarità inversa, `save.md`): per averlo, 0. Un
  `ScriptGiveMon` in questo punto non ha lasciato nessun Pokémon in squadra.
- Pilotaggio: avvio `Xvfb :99` e `mgba rom.gba`, 25 s di attesa, 3×Invio, `x`
  per "Nuova partita"; poi i tasti come sopra. Una ROM per scenario, copiata
  su `rom.gba` prima di ogni avvio (il `.sav` accanto si cancella).
- **Misurare**: crop 240×160 a `+280+220` della finestra a 1× (`import` +
  `convert -crop`), confronto con `PIL.ImageChops.difference`. Le celle
  animate (cielo scorrevole, sprite) danno differenze: confrontare solo la
  regione che interessa.

## Raffiche e stub (open-issues-2 fase 3, 20/12)

- **Animazioni di lotta**: una "raffica" di `import -window root -crop
  240x160+280+220` ogni 0,08-0,12 s subito dopo il tasto, poi `montage` in un
  foglio; il fotogramma più scuro si misura (pixel non neri in una fascia
  senza sprite). Lucelunare a PS pieni **fallisce senza animazione** (consuma
  il PP): abbassare i PS del giocatore (`gBattleMons[0]` +42) prima.
- **Stub GDB a socket**: un demone Python tiene l'unica connessione e serve
  `r addr len` / `w addr hex`; la risposta a `M` è `OK`, che **non** va
  scartata come output della console (`O...`): il client restava appeso 10 s
  a ogni scrittura. Il demone si può chiudere e riaprire: mGBA accetta una
  nuova connessione.
- Il menu a strisce: un secondo START dentro il menu **salva** (sul `.sav`
  accanto alla ROM: usare sempre una copia del file dell'utente).
- La borsa in lotta riapre su Strumenti in ogni lotta nuova; la cattura con
  EASY CATCH: dopo "Gotcha!" cinque A arrivano a "Aggiungere alla squadra?",
  una sesta apre il menu squadra (squadra piena).
- Savestate (Shift+F1 / F1) per ripetere la stessa lotta: con la stessa ROM
  esce lo stesso Pokémon.

## Savestate e allenatori senza lotta (open-issues-2 fasi 11-12, 20/12)

- **Savestate con `mgba -g`**: Shift+F1 salva lo slot 1 (`rom.ss1` accanto
  alla ROM), F1 lo ricarica. Si scrive la RAM (tema: SB3 +47 bit 0x04, +96
  bit 3-4) **dopo** il caricamento e poi si apre il dialogo: la palette della
  box si ricarica a ogni messaggio. Un savestate vale solo per la ROM che l'ha
  fatto (indirizzi diversi): uno per ROM.
- **Passare davanti a un allenatore senza lotta**: `trainerType` a 0
  (`gObjectEvents[i]` +7). **Cambiare chi parla senza cercarlo**: `graphicsId`
  (+4) con l'aspetto di un personaggio con nome, poi A: lo sprite resta, la
  targhetta segue l'aspetto scritto.
- Una classe da provare senza trovarne l'allenatore: ROM usa-e-getta con una
  `volatile EWRAM_DATA u8` che la forza, scritta da GDB.

## libmgba senza finestra: 30 volte il tempo reale (dexnav-census fase 1, 22/12)

Per ciò che non è grafica in movimento conviene a `mgba` + Xvfb + `xdotool`.
`apt-get install libmgba-dev` e un programma C di 60 righe (`mCoreFind`,
`mCoreLoadFile`, `core->loadSave`, `runFrame`, `setKeys`, `busRead8`,
`busWrite8`, `setVideoBuffer` per gli screenshot, `mCoreSaveStateNamed`),
comandato da Python su stdin: 1200 fotogrammi in 0,66 s, partita nuova fino in
gioco in meno di un minuto.

- **Chiamare una funzione del gioco** (indirizzo da `nm`, anche `static`):
  fermarsi in modalità System e Thumb, salvare i registri, mettere argomenti in
  `r0`-`r2`, `lr` = punto di ritorno, `pc` = funzione, `ThumbWritePC`, avanzare
  con `core->step` fino al ritorno, ripristinare. Con `mTimingGlobalTime` prima
  e dopo si hanno i **cicli esatti** (interruzioni comprese).
- Così `FlagSet`, `VarSet`, `GetSetPokedexFlag`, `TrySavingData(SAVE_NORMAL)`,
  `SetWarpDestinationToMapWarp` + `DoWarp`, `CreateTask(Task_Open...)` e
  `ScriptContext_SetupScript` preparano uno stato in poche righe.
- **Una funzione che non ritorna** (un `assertf` che ferma il gioco) arriva al
  limite di passi e lascia in `r0` spazzatura: guardare anche i cicli, prima di
  credere al risultato.
- L'ora: `core->rtc.override = RTC_FAKE_EPOCH`, `core->rtc.value` in ms.
- Vuole `-DENABLE_VFS -DENABLE_DIRECTORIES -DM_CORE_GBA`, o le struct non
  combaciano con la libreria.

## Sonde C iniettate nella ROM (audit delle modalità, 22/12)

Per provare una funzione del gioco su migliaia di casi: un file C che include gli
header del gioco, compilato come il resto (`arm-none-eabi-cpp` | `tools/preproc/preproc
-i` | `cc1`, con le opzioni di `make -n hns`), collegato **alla ROM già fatta** con
`arm-none-eabi-ld -Ttext=0x09F80000 -Tbss=0x0203D800 -R pokehns.elf` e copiato
nei 32 MB, dove sono 0xFF. La ROM sotto prova resta identica, e la stessa
sonda gira su prima e dopo.

- Controllare che lo spazio in ROM sia davvero 0xFF e che la `.bss` stia oltre l'ultimo
  simbolo in EWRAM (`nm -n`).
- Una funzione `static` del gioco si passa **come argomento** (indirizzo + 1):
  con `--defsym` il linker crea un ponte ARM sbagliato. Se è stata resa inline
  non c'è in `nm`: si prova dalla schermata che la usa.
- **Un `assertf` si perde premendo A** (la schermata blu si chiude): scrivere `0xE7FE`
  (salto su sé stesso) all'inizio di `AssertfCrashScreen`; `r0` è l'indirizzo di
  chi ha chiamato, `r1` il messaggio.
- **Gli id degli allenatori validi vanno da 1 a `TRAINERS_COUNT` - 1**: oltre scatta `invalid trainer`.
- Un errore trovato va rivisto nella sonda prima che nel gioco: metà delle prime
  segnalazioni erano indici fuori tabella passati da me.

## `tools/smoke`: il driver pronto (polish-1, 22/12)

Il programma C descritto qui sopra ora è nel repo: `tools/smoke/driver.c`, con
`rom.py` (classe `Rom`: simboli dal `.elf`, `call`, `read`, `write`, `press`,
`callback`, `shot`, e `constants()` per i valori delle `#define`) e `smoke.py`.

- `smoke.new_game(rom)` fa l'intro vera in 2 s, `smoke.prepare(rom)` dà un
  Pokémon e porta a Violapoli: da lì `save FILE` / `load FILE` ripetono lo
  stato quante volte serve.
- **Provare un dialogo**: `rom.call("ScriptContext_SetupScript", "<etichetta>")`,
  90 fotogrammi, poi `gStringVar4` ha il testo mostrato. 35 dialoghi, prima e dopo
  un flag, in meno di un minuto.
- **Contare i fotogrammi di una transizione**: da quando `callback()` non è più
  `CB2_Overworld` a `BattleMainCB2`.
- Una schermata aperta dal menu ci **torna**: B lo richiude prima di andare avanti.
