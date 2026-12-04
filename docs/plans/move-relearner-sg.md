# Piano: ricorda mosse come Soulgold (categorie nella schermata, liste limitate)

**Stato (04/12): chiuso, fasi 1-3 fatte (la 3 con in più la scheda gare su SELECT, richiesta dall'utente).**

Prima di toccare il codice leggere `.claude/rules/relearner.md` (flag di
uovo e tutor, ordine del ciclo, learnset gen 7) e, per la verifica,
`docs/claude/emulator.md`.

## 1. Cosa si fa

La schermata del ricorda mosse di Hasep (`src/move_relearner.c`) è quella di
expansion 1.15.2: la categoria (LIVELLO, TUTOR, UOVO, MT) si sceglie **solo**
nel riassunto, con L/R sul tag della pagina mosse; dentro la schermata ←/→
alternano la scheda lotta e la **scheda gare con i cuori**, che in Hasep non
serve. Soulgold (`Marcogn/soulgold` `310bf6a9`, uguale a `Eemeliri/soulgold`
`3f4d90aa8` su questi file) l'ha già sistemata:

- **dentro la schermata** L/R e ←/→ cambiano categoria, saltando quelle vuote o
  chiuse; le frecce laterali compaiono solo se c'è un'altra categoria;
- la scheda gare non si apre più;
- le **mosse uovo** sono l'unione di tutti gli stadi della linea, da quello
  attuale in giù (oggi: solo la forma base);
- ogni lista è **limitata** a `MAX_RELEARNER_MOVES`, con `STATIC_ASSERT` sulle
  dimensioni. Da noi no, ed è un **bug di memoria raggiungibile** (§3.4).

## 2. Decisioni prese (utente, 30/11)

- **Categorie: come SG.** Si cambia categoria dentro la schermata, la scheda
  gare sparisce; il ciclo L/R nel riassunto resta com'è.
- **Mosse uovo: come SG**, unione su tutta la linea evolutiva, senza doppioni.
- **Cosa è "janky" oggi** (la misura dei cancelli): dover uscire nel
  riassunto per cambiare categoria; i cuori delle gare su ←/→.
- Il tema scuro della schermata **non** fa parte di questo piano: oggi è
  chiara come il resto della schermata (`dark_ui.md`), e in SG l'opzione non
  la copre.

## 3. Fatti verificati (30/11, Hasep `559f3b03`, SG `310bf6a9`)

### 3.1 Le differenze, file per file

`diff` di `src/move_relearner.c` (SG 1573 righe, Hasep 1444):

| Cosa | Hasep | SG |
| --- | --- | --- |
| ←/→ nella lista | `HandleInput(bool8 showContest)` (`move_relearner.c:916`) passa a `MENU_STATE_SETUP_CONTEST_MODE` / `_BATTLE_MODE` | `HandleInput(void)` → `GetRelearnerPageCycleDirection` → `TryCycleRelearnerPage`, che ricostruisce la lista (`RebuildMoveRelearnerMoveList`) |
| Categoria di partenza | nessuna memoria | `sMoveRelearnerMenuState.primaryState`, rimessa da `RestorePrimaryRelearnerPage()` dopo aver insegnato o rinunciato |
| Ciclo | — | `sExtraRelearnerPages[] = { TUTOR, EGG, TM }` dopo la primaria, saltando dove `CanBoxMonRelearnMoves` è falso |
| Frecce laterali | sempre (`AddScrollArrows`, `:1015`) | solo se `CanCycleRelearnerPage(1) \|\| CanCycleRelearnerPage(-1)` |
| Apertura | `InitMoveRelearnerWindows(gRelearnMode == RELEARN_MODE_PSS_PAGE_CONTEST_MOVES)` (`:430`) | sempre `FALSE`; `showContestInfo = FALSE` |
| Testo della categoria (`gStringVar3`) | `switch` dentro `CB2_InitLearnMove` (`:434-461`) | `BufferCurrentRelearnerMoveType()`, chiamata anche al cambio |
| Mosse uovo | `GetRelearnerEggMoves` (`:1215`) e `HasRelearnerEggMoves` (`:1364`): risalgono alla base e leggono solo le sue. In `src/data/pokemon/egg_moves.h` hanno mosse uovo proprie anche stadi non base: Snorlax (base Munchlax), Chansey (Happiny), Marill (Azurill), Sudowoodo (Bonsly), Roselia (Budew) | `GetBoxMonRelearnableEggMoves` (esportata): `do { ... } while (pre-evoluzione)`, senza doppioni |
| Limiti | nessun controllo in livello (`:1203`), uovo (`:1237`), MT (`:1273`), tutor (`:1302`) | `&& numMoves < MAX_RELEARNER_MOVES` in tutti e quattro |
| `MAX_RELEARNER_MOVES` | **60** (`include/constants/move_relearner.h:7`) | 160, più `STATIC_ASSERT(NUM_ALL_MACHINES <= ...)` e `STATIC_ASSERT(ARRAY_COUNT(gTutorMoves) - 1 <= ...)` |
| Flag | `FlagGet(P_FLAG_EGG_MOVES)` / `P_FLAG_TUTOR_MOVES` | `AreEggMovesUnlocked()` / `AreTutorMovesUnlocked()` sui `FLAG_*_UNLOCKED`: **stessi flag** da noi (`relearner.md`), da non portare |

Da **non** portare: il commento in `move_relearner.c:534-539` e
`!GetItemImportance(item)` sono un fix di Hasep (MT infinite), SG non ce l'ha.
`data/scripts/move_relearner.inc` cambia solo nei nomi dei flag e nell'ordine
dei `call_if_set`: niente da fare. `graphics/interface/ui_learn_move.png` è
identico (`cmp`).

### 3.2 Riassunto (`src/pokemon_summary_screen.c`)

Il ciclo L/R del tag (`TryUpdateRelearnType`, `:2329`) e l'apertura
(`OpenMoveRelearnerFromSummary`, `:2147`, da START a `:2090`) restano. SG
scrive i tag come `{START} RELEARN LEVEL`, noi `{L}{R} LEVEL {START}`
(`:795-798`): non si cambia (stessa finestra, il nostro dice già che L/R
servono). Il riassunto di SG ha altre differenze (pagine, `gRelearnMode =
currPageIndex - 1`): **non si porta il riassunto**, solo la schermata.

### 3.3 Chi apre la schermata

`RELEARN_MODE_PSS_PAGE_BATTLE_MOVES` / `_BOX_...` (riassunto, squadra e PC),
`RELEARN_MODE_SCRIPT` (il ricorda mosse di Blackthorn, che spinge gli stati
da `move_relearner.inc`), `RELEARN_MODE_PARTY_MENU`. La categoria primaria è
quella con cui si entra: dal NPC di Blackthorn è LIVELLO. In SG il ciclo
**non guarda `gRelearnMode`**: `TryGetNextRelearnerPage` chiede solo
`CanBoxMonRelearnMoves(boxMon, state)` (`310bf6a9`,
`move_relearner.c:1460`), che controlla i flag pagati. Quindi anche dal NPC
si vedono MT (libere) e, se pagati, uovo e tutor: nulla che il riassunto non
dia già. Raccomandazione: tenerlo così; la fase 2 lo fa confermare
all'utente con uno screenshot.

## 4. Spazio misurato (30/11, `make hns` su `559f3b03`)

- **ROM**: 31 961 252 byte usati su 33 554 432 (**95,25 %**), 1 593 180
  liberi, contati come `build.yml`. Il piano aggiunge solo codice (qualche
  centinaio di byte) e ne toglie un po' (scheda gare).
- **Salvataggio**: nessun campo nuovo.
- **Heap**: la struttura passa da ~0,65 KB (60) a ~1,6 KB con 160 (`u16` +
  `ListMenuItem` da 8 byte per voce) su `HEAP_SIZE` 0x1C500. Il valore va
  scelto sul massimo vero (100 MT), non copiato: SG ha 160 perché ha più MT.
- **VRAM**: nessuna grafica nuova; i cuori delle gare (sprite) smettono di
  servire, `numMenuChoices` è `u8` (basta fino a 255).

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Liste limitate e mosse uovo sulla linea.** Prima la prova del bug: con il menu debug, Mew (o Mewtwo) e più di 60 MT compatibili in borsa, pagina MT; screenshot o lettura GDB oltre la struttura. Poi `MAX_RELEARNER_MOVES` dal massimo misurato (MT 100), i due `STATIC_ASSERT` di SG, `numMoves < MAX_RELEARNER_MOVES` nelle quattro liste, uovo come SG in lista **e** in `HasRelearnerEggMoves` (stessa risposta, o il tag del riassunto mente). `relearner.md` aggiornata | **Sonnet 5.5** | build verde, ROM ≤ 95,3 %. In emulatore (nuova partita + debug, il `.srm` **non serve**): **prima** della modifica il caso di Mew si rompe in modo visibile o misurabile, **dopo** la lista MT di Mew ha 100 voci, scorre fino in fondo e si esce senza danni; uno Snorlax mostra nella pagina UOVO le sue mosse uovo **e** quelle di Munchlax (oggi solo quelle di Munchlax), senza doppioni; idem un Marill con Azurill; un Pokémon senza mosse uovo non mostra UOVO nel ciclo del riassunto |
| 2 | **Categorie nella schermata, via le gare.** Port di `HandleInput`, `primaryState`, `TryCycleRelearnerPage`, `RebuildMoveRelearnerMoveList`, `RestorePrimaryRelearnerPage`, `BufferCurrentRelearnerMoveType`, frecce condizionate; apertura sempre in modalità lotta. Firme confrontate con quelle di Hasep (CLAUDE.md §6). Decidere con l'utente il caso del NPC di Blackthorn (§3.3) | **Sonnet 5.5** | build verde. Screenshot dopo ogni tasto: dal riassunto START su LIVELLO, R → MT → (dopo aver pagato) TUTOR e UOVO, L all'indietro; categorie vuote saltate; con una sola categoria nessuna freccia laterale; titolo della schermata giusto in ogni categoria; nessun cuore su ←/→; insegnata una mossa da MT e una da UOVO, rinuncia con B, ritorno al riassunto sulla categoria di partenza; dal PC e dal NPC di Blackthorn funziona ancora. Il `.srm` **serve**: la squadra vera, con egg e tutor già pagati |
| 3 | **Documentazione e revisione finale.** `/code-review` medio su tutto il diff del piano; CHANGELOG (prossima versione), `relearner.md`, `SOULGOLD_PORT_REPORT.md` (la riga "Relearner solo dalla pagina mosse" diventa il port della schermata), README (una riga in *Menus*), indice `docs/plans/README.md`; ROM consegnata zippata | **Opus 5.5** | review senza blocchi aperti, build e CI verdi, `/doc-sync` pulito, punti aperti provati in emulatore, ROM `pokemonHnS_relearner_<sha>.zip` in chat. Il `.srm` **serve** |

### 5.1 Fase 1, com'è stata fatta (30/11)

Nuova partita (gioco Gen 7 "Recommended") e menu debug, senza `.srm`. Regola
aggiornata: `relearner.md`.

- **Prova del bug, ROM di `bbea0053`**: Mew Lv1 (debug `Give X → Pokémon`,
  `Fill → Pocket TMHM`), riassunto, START: **schermata blu `INCLUDE/MOVE.H:213:
  INVALID MOVE: 63872`**, chiamata da `CreateLearnableMovesList`. Oltre la 60ª
  voce la lista scrive su `partyMon`, `moveSlot` e `menuItems`.
- **Modifica**: `MAX_RELEARNER_MOVES` 100 (massimo misurato: `NUM_ALL_MACHINES`
  100, `gTutorMoves` 60+1 da `nm -S`, `MAX_LEVEL_UP_MOVES` 40), tre
  `STATIC_ASSERT`, tetto nelle quattro liste, uovo sulla linea in lista e in
  `HasRelearnerEggMoves`. ROM 31 961 380 byte (**95,25 %**, +128).
- **Dopo**: stesso salvataggio, Mew non si rompe e la lista MT ha **100 voci**
  (da Whirlpool, ultima, 98 Su arrivano a Dragon Claw, la 99ª a Focus Punch).
  Snorlax Lv1, flag uova (0x304): **14 voci**, con Fissure e Power-Up Punch
  (solo suoi) e Zen Headbutt e Self-Destruct (solo di Munchlax); con la ROM
  vecchia, stesso salvataggio, **12** (solo Munchlax). Marill: **20** (13 sue
  + 7 di Azurill, Copycat ultima). Mew con il flag acceso: il tag resta TM,
  R non aggiunge UOVO. Rinuncia con B/Sì: ritorno al riassunto intatto.
- Non verificato: Sudowoodo, Chansey, Roselia (stessa logica di Marill).
  Confronto con SG `310bf6a9` (clone letto a fase chiusa): stessa logica
  (do/while sugli stadi, doppioni, tetto, `HasRelearnerEggMoves` allineata).
  Differenze volute: limite 100 invece di 160, un terzo `STATIC_ASSERT` (livello),
  controllo `sNoneEggMoveLearnset` ridondante, funzione `static` (in SG è
  esportata ma nessun altro file la usa).

**Handoff per la fase 2 (Sonnet 5.5)**: serve il `.srm` (squadra vera, egg e
tutor pagati). In emulatore: attese di 2-3 s per tasto; il debug è R+START,
`Fill → Pocket TMHM` per le MT; il tag del riassunto dà la categoria di
partenza. Lo START del riassunto di un Pokémon senza LIVELLO parte da TM.

### 5.2 Fase 2, com'è stata fatta (30/11)

Salvataggio dell'utente (`.sav`, v2.0.6.plus.11) in mGBA; i flag 0x304 e
0x305 (uovo, tutor) sono chiusi in quel file e si alzano/abbassano dal debug
(`Flags & Vars → Set Flag XYZ`, 772 e 773). Regola: `relearner.md`.

- **Codice** (`src/move_relearner.c`): `HandleInput(void)`, `primaryState`,
  `TryCycleRelearnerPage`, `RebuildMoveRelearnerMoveList`,
  `RestorePrimaryRelearnerPage`, `BufferCurrentRelearnerMoveType`, frecce
  laterali condizionate, apertura sempre in modalità lotta. Flag di Hasep
  (`P_FLAG_*`), non quelli di SG. Firme confrontate con SG `310bf6a9`:
  `CanBoxMonRelearnMoves(boxMon, state)` e `GetSelectedBoxMonFromPcOrParty()`
  sono già uguali. ROM 31 961 492 byte (**95,25 %**, +112 sulla base).
- **Differenza voluta da SG**: `sExtraRelearnerPages` ha anche LEVEL. In SG
  da UOVO o MT non si arriva mai a LIVELLO (la tabella è `{TUTOR, EGG, TM}`).
  Letto sul codice; la prova in emulatore è solo "dopo": Slugma Lv15, primaria
  MT, ciclo MT → LIVELLO (Yawn, Smog) → TUTOR → UOVO → MT. Il "prima" non è
  stato mostrato (il Natu usato per provarlo non ha mosse di livello, quindi
  non prova niente).
- **Verificato** (Togetic Lv38 dalla squadra, Slugma Lv15 e Natu Lv6 dal PC,
  screenshot dopo ogni tasto): dal riassunto START su LEVEL, →: TUTOR → UOVO →
  MT → LEVEL; ←: MT → UOVO → TUTOR; titolo giusto in ogni categoria; nessun
  cuore; frecce laterali presenti con più categorie; con flag chiusi e Natu
  c'è solo MT: nessuna freccia laterale, → non fa niente. Insegnata una mossa
  da MT (Focus Punch) e una da UOVO (Present): ritorno al riassunto con il tag
  su LEVEL. Rinuncia con B da TUTOR: stesso ritorno. Annullo del "Teach X?"
  con B: lista intatta e ciclo ancora vivo. Da script (`Common_EventScript_MoveRelearner`
  dal debug, selettore del PC): categorie, rinuncia e ritorno al menu del
  NPC ok.
- **Non verificato**: la casa vera di Blackthorn (Squama Cuore: ha uno script
  suo, ma stessa `TeachMoveRelearnerMove`); la ROM di base (prima) in
  emulatore: i cuori su ←/→ sono dedotti dal codice tolto; L/R fisici (con il
  `.sav` dell'utente R non cambiava categoria; `GetLRKeysPressed` risponde solo
  in modalità tasti L/R, ma non ho letto l'opzione dal salvataggio); il ciclo L/R del tag del
  riassunto non è stato toccato.
- **Caso NPC di Blackthorn** (§3.3): il ciclo non guarda `gRelearnMode`, come
  SG; da scelta script "Egg Moves" si arriva anche a MT/tutor/livello. Da
  confermare con l'utente.

**Handoff per la fase 3 (Opus 5.5)**: serve il `.srm`. Debug: R+START con il
menu a strisce **chiuso** (aperto, R apre il Pokégear); `Party… → Move
Relearner` dà lo script con selettore del PC. `/code-review` medio sul diff
del piano; il codice delle gare (`CONTEST_MODE`, cuori, `RELEARN_MODE_*_CONTEST_MOVES`)
è morto ma resta (§6): la review decide. CHANGELOG già scritto (2.0.6.PLUS.13,
Added); restano `SOULGOLD_PORT_REPORT.md`, README (*Menus*) e `docs/plans/README.md`.

### 5.3 Fase 3, com'è stata fatta (04/12)

Salvataggio dell'utente (v2.0.6.plus.11) in mGBA, squadra al Lv38 e PC.
Regola aggiornata: `relearner.md`. ROM 31 961 908 byte (**95,25 %**).

- **`/code-review` medio** su `bbea0053..45f1ed72`, cinque rilievi, tutti
  controllati sul codice e corretti:
  1. **Scaglia Cuore spesa per mosse che il NPC non insegna** (importante):
     Blackthorn e Fallarbor fissano LEVEL e tolgono la scaglia per qualunque
     mossa; con il ciclo si arrivava a MT, uovo e tutor. Ora niente ciclo se
     apre uno script. **La prima correzione (solo `RELEARN_MODE_SCRIPT`) in
     emulatore non bastava**: scegliendo dal PC `chooseboxmon` lascia
     `RELEARN_MODE_NONE`, e → portava ancora a MT. Ora `SCRIPT || NONE`, e
     l'uscita verso il menu squadra rimette `NONE` (restava `PARTY_MENU`).
     Questo chiude anche il "caso NPC di Blackthorn" lasciato aperto in §5.2:
     un NPC insegna solo la categoria che ha offerto.
  2. **Uova in modalità Gen 3** (importante secondo la review, nei dati di
     Hasep è un caso solo): uno stadio intermedio senza voce in
     `gEggMoves_Gen3` ripiegava sulla lista moderna. Cercato su tutte le specie:
     l'unico è **Mr. Mime di Galar** (Mime Jr. ha la voce Gen 3, lui no), che
     avrebbe aggiunto 4 mosse moderne. Gli altri risultati dello script
     (Karrablast, Shelmet, Pangoro, Talonflame) hanno la base senza voce Gen 3,
     come prima. Corretto con `GetRelearnerStageEggMoves`.
  3. `STATIC_ASSERT` del livello: ora vale anche con `P_PRE_EVO_MOVES` (tre stadi).
  4. Frecce laterali: una sola chiamata a `CanCycleRelearnerPage` (il ciclo è
     circolare).
  5. `STR_VAR_3` dopo il riassunto: **non riprodotto** (vedi sotto), la riga
     aggiunta è stata tolta.
- **L/R fisici** (punto aperto di §5.2): non andavano perché
  `GetLRKeysPressed` risponde solo con l'opzione tasti L/R (come in SG). Ora
  letti grezzi, come il tag del riassunto. Visto: R e L alternano LIVELLO/MT.
- **Scheda gare su SELECT** (richiesta dell'utente in questa sessione, decide
  anche il "codice gare morto" di §6): SELECT alterna lotta e gare, la vista
  resta cambiando categoria, dopo "Teach?" → No e dopo il giro nel riassunto
  (dimentica mossa → B → "Stop trying" → Sì). Legenda "SELECT / Contest" o
  "Battle" in un riquadro in basso a sinistra: l'utente la chiedeva in alto,
  ma lì non c'è spazio (le due finestre partono dalla riga 0); la finestra
  dei messaggi è stata spostata a destra di 3 caselle, allineata alla lista,
  senza cambiarne la larghezza.
- **Verificato in emulatore** (screenshot dopo ogni tasto): dal riassunto ←/→
  e L/R su LIVELLO ↔ MT (flag uovo/tutor chiusi nel salvataggio); SELECT con
  cuori aggiornati scorrendo; dal debug (`Party… → Move Relearner`, stesso
  `special TeachMoveRelearnerMove` del NPC di Blackthorn) con Tentacool dal PC
  e Vileplume dalla squadra del PC: nessuna freccia laterale, ←/→ fermi,
  SELECT funziona. **Caso che fallisce senza la correzione**: stessa prova
  con la build intermedia, → passava a MT.
- **Verifiche aggiunte su richiesta dell'utente (04/12)**, con due ROM
  strumentate usa-e-getta che forzano `tx_Mode_Modern_Moves = 0` all'apertura
  (A con le correzioni, B senza), Mr. Mime di Galar Lv1 dal debug e flag 772:
  - **Mr. Mime di Galar, pagina UOVO**: B **11 mosse**, con Power Split e
    Tickle (lista moderna di Galar) in mezzo a quelle Gen 3 di Mime Jr.; A
    **9**, Charm → Trick, esattamente `sMimeJrEggMoveLearnset_Gen3`.
  - **`STR_VAR_3`** in B (senza la riga): MT → Bullet Seed → dimentica →
    riassunto → B → "Stop trying" → Sì: il messaggio resta "Teach which TM
    move to VILEPLUME?". Il rilievo non si riproduce, riga tolta.
  - **Casa vera di Blackthorn** (warp di debug 10/5/0, Scaglia Cuore dal
    debug), ROM definitiva: niente frecce laterali, → e R fermi, SELECT va;
    insegnata Moonblast al posto di Venoshock, "Mark handed over one HEART
    SCALE", lo script prosegue.
  - CI della PR #103 verde.
  - Visto di passaggio: nel salvataggio dell'utente la modalità tasti è
    NORMAL, quindi prima di questa fase L/R nella schermata non facevano nulla.

- **NPC a Scaglia Cuore di Blackthorn** (decisione dell'utente, 04/12, dopo
  questa fase): "a pagamento uovo e tutor, livello gratis, più il tizio di
  Blackthorn non ha senso". Le mosse di livello restano gratis; il NPC non
  insegna più e spiega che si ricordano dal riassunto (START sulla pagina
  mosse) e che per le uova c'è l'Egg Move Master. Visto in emulatore: cinque
  pagine di dialogo, nessuna riga tagliata, controllo restituito. Il blocco
  del ciclo da script resta (script generico del debug, Fallarbor, Two Island).

- **Ritocchi dopo la chiusura** (utente, 04/12): nel riassunto via la scelta
  della categoria con L/R (START apre sulla prima categoria con mosse, nell'ordine
  del ciclo); titolo della schermata = categoria ("LEVEL-UP MOVES" ecc.) invece di
  BATTLE/CONTEST MOVES; tipo e categoria gare come icone del riassunto. Visto in
  emulatore: tag "START RELEARN" intero, R senza effetto, titolo e icone su
  LEVEL e TM in lotta e gare, CANCEL senza icona, icona ricreata dopo il giro
  "dimentica mossa", da script titolo giusto e niente frecce. Trovato di
  passaggio: il tag compariva anche nel riassunto "dimentica mossa", dove START
  non fa niente; ora segue `IsOnRelearnerMovesPage`.

- **CHANGELOG spostato nella 2.0.6.PLUS.14** (04/12, l'utente se n'è
  accorto): la 2.0.6.PLUS.13 era uscita il 30/11 su `559f3b03`, prima della
  fase 1, e le voci di questo piano erano finite nella sua sezione. Le note
  pubblicate della .13 non le contenevano (`release_notes.yml` è manuale e
  l'ultimo giro è del 30/11).

Piano chiuso: niente handoff. Se un giorno servisse il ciclo anche dai NPC
gratuiti, va distinto lo script che lo vuole (oggi lo script generico
`Common_EventScript_MoveRelearner` è usato solo dal debug).

## 6. Scartato, e perché

- **Il riassunto di SG**: ha pagine diverse (niente pagina gare,
  `gRelearnMode = currPageIndex - 1`) e testi del tag diversi; il nostro
  funziona e l'utente non lo trova "janky".
- **`MAX_RELEARNER_MOVES` 160 copiato da SG**: §2 di CLAUDE.md, si deriva dal
  massimo di questo repo.
- **Rimuovere il codice delle gare da `move_relearner.c`**: resta raggiungibile
  solo con `RELEARN_MODE_PSS_PAGE_CONTEST_MOVES`, che dopo la fase 2 nessuno
  usa; toglierlo allarga il diff con expansion (sync futuri) per pochi byte.
  Se la fase 2 lo lascia morto, la review lo segnala e si decide lì. Deciso in fase 3: resta, e torna vivo con SELECT.
