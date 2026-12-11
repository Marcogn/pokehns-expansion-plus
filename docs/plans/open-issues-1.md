# Piano: issue aperte (dicembre)

**Stato (11/12): fasi 1-4 fatte (#150, #159, #149, #170); la 5 (#163) è sospesa (§5.5); la 6 (#175) si lascia com'è (scelta dell'utente, §5.6); la 7 (#169) e la 8 (#146, variante A scelta dall'utente) fatte (§5.7, §5.8); la 9 (#165, angolo sinistro scelto dall'utente) e la 10 (#177) fatte (§5.9, §5.10); la 11, revisione finale, fatta (§5.11). Resta la chiusura: PR `plan/open-issues-1` → `master`. Aggiunte il 11/12 le
issue #165, #169, #170, #175 (fasi 4, 6, 7, 9) e #177 (fase 10). **In coda**: l'utente
vuole prima [`story-quests.md`](story-quests.md), poi questo, poi
[`elite-four-quests.md`](elite-four-quests.md). Branch: `plan/open-issues-1`
(creato l'11/12 dalla fase 1).**

Raccoglie le issue aperte al 11/12 (ultima #177) **tranne** #160 (de-capitalizzazione,
esclusa dall'utente) e #7 (ha già il suo piano,
[`test-suite.md`](test-suite.md)). Ogni issue ha contesto, piano e criteri
di accettazione già scritti su GitHub: qui solo decisioni, ordine e modelli.
Ogni fase chiude la sua issue (`Closes #N` nella PR della fase verso
`plan/open-issues-1`; l'issue si chiude col merge finale in `master`).

## 1. Cosa si fa

| Issue | Cosa |
| --- | --- |
| #150 | Cattura critica: sempre possibile, più probabile col Catching Charm; l'animazione solo per le critiche vere |
| #159 | Opzioni e Sfide: ON sempre a sinistra, OFF a destra, senza cambiare cosa è salvato |
| #149 | Surf: tenere B = andatura lenta e silenziosa, come a terra |
| #163 | Alfa: mai su caselle che il giocatore non può raggiungere |
| #146 | Riquadro PS dello shiny nel tema scuro: di nuovo riconoscibile |
| #170 | Modalità Pokémon di OVERWORLD CATCH: **per ora spenta** (L non cambia più modalità); l'idea vera va in un piano futuro (D6) |
| #175 | Alfa molto grandi: lo sprite ingrandito non deve sembrare incastrato nelle caselle della mappa |
| #169 | Alfa a inizio lotta: **una** animazione di aumento delle statistiche, non cinque |
| #165 | Icona dell'alfa nel PC per il Pokémon sotto il cursore |
| #177 | TcloneR in una lotta con due allenatori: quello derubato ti rivede subito, quello battuto non conta come battuto |

## 2. Decisioni prese

Risposte dell'utente (11/12).

| # | Decisione |
| --- | --- |
| D1 | **#150: la cattura critica è sempre attiva, anche se rara**, e il **Catching Charm la rende molto più facile** (utente 11/12, esempio suo: 0,5 % senza, 10 % col Charm; numeri d'esempio, non decisi). Vale con EASY CATCH spenta (con EASY CATCH la cattura è già sicura). Oggi invece in HnS la critica esiste **solo** col Charm, che la moltiplica ×2 (`B_CATCHING_CHARM_BOOST` 100). **Quello che l'utente ha visto** (Victreebel alfa già catturato: la Ball trema una volta a mezz'aria e lo prende subito; Heracross e Aipom da Bottintesta, molte Ball) è la regola Gen 9 delle specie già catturate: un'animazione accesa **dopo** una cattura già riuscita, l'esito non cambia (§3). Secondo caso (11/12): Magikarp alfa con Ultra Ball, un tremolio a mezz'aria e preso subito; stessa regola (Magikarp già catturato), e con tasso 255 e Ultra Ball (`odds` 170 a PS pieni) la cattura riesce comunque circa 2 volte su 3: **niente di specifico degli alfa nel codice** (in lotta `isAlpha` pesa solo con ARCEUS FORMULAS, `battle_script_commands.c:11358`). Va tolta in HnS: l'animazione deve voler dire una critica vera. Lotta e lancio nel campo devono coincidere (già condividono `CriticalCapture`). **Le percentuali le sceglie l'utente in fase 1** da una tabella delle probabilità reali (dipendono anche dal tasso di cattura della specie, dalla Ball e dal Pokédex, §3). |
| D2 | **#159: ON / OFF**, ON a sinistra (la maggioranza delle righe di Opzioni). Cambia solo la posizione a schermo; il valore salvato e la polarità restano quelli di oggi. |
| D3 | **#149: B sul Surf = silenzioso**, come la camminata lenta a terra (`creeping`), se la verifica conferma che oggi non lo è. |
| D4 | **#163, #146**: nessuna scelta nuova; i punti aperti delle issue si decidono nella fase (per #146 l'utente sceglie fra i render). |
| D6 | **#170: spegnere il cambio di modalità con L** (utente 11/12). Toccare L non passa più alla modalità Pokémon: L resta solo per le Ball (tocco e scorrimento). Il codice della modalità **resta** dietro un interruttore spento (servirà al piano futuro), non si cancella. Cade con lui anche D17 di `overworld-catch.md` (lotta col Pokémon scelto in campo per primo): va scritto in `overworld_catch.md`. L'idea vera dell'utente, una lotta automatica in stile modalità Vai di Scarlatto e Violetto, è nel backlog: [`overworld-auto-battle.md`](overworld-auto-battle.md). |
| D7 | **#165: l'icona è uno sprite sul riquadro dell'immagine del Pokémon** (a sinistra nel PC), in un angolo in alto dove c'è spazio (utente 11/12): l'opzione 2 dell'issue. L'angolo (destro o sinistro) si sceglie dagli screenshot della fase. |
| D8 | **#175: si lascia com'è** (utente 11/12, dopo gli screenshot: §5.6). **#169**: nessuna scelta presa; le opzioni dell'issue si decidono nella fase dopo la riproduzione (per #175 l'utente sceglie fra gli screenshot se la correzione cambia l'aspetto dell'alfa). |
| D9 | **#177: l'allenatore battuto conta come battuto, quello derubato come un derubato singolo** (utente 11/12). Nella lotta con due allenatori finita con una cattura del TcloneR: chi ha tutta la squadra esausta prende il suo flag (niente più lotte, come una vittoria); chi è stato derubato non prende il flag e non ti rivede fino al cambio di mappa, come oggi da solo. |
| D5 | **Alfa: difficoltà di cattura normale** (utente 11/12, dopo il caso del Magikarp, preso in lotta senza Charm): né più difficili né più facili di un Pokémon normale dello stesso livello. È già così con la formula classica; con ARCEUS FORMULAS resta il +4 di rango di Arceus (`arceus.md`). Nessuna modifica. |

## 3. Fatti verificati (11/12, `master` 5aaefb67)

- **#150**: `CriticalCapture` (`src/battle_script_commands.c:11417`) in HnS
  esce subito senza Charm (`:11427`, `#if IS_HNS`); con il Charm il tiro
  vale solo da 30/650 del Pokédex ottenibile in su, in cinque fasce
  (`:11449-11460`: ×0,5 / 1 / 1,5 / 2 / 2,5 sul valore di cattura `odds`,
  0-255, che già contiene tasso della specie, Ball, PS e stato), poi
  `odds / 6`: probabilità della critica = `min(255, odds × fascia) / 6 / 256`.
  Con `odds` basso (specie difficile, PS pieni) la critica è rarissima
  anche col Charm: la tabella della fase 1 lo mostra in numeri. La critica vera lascia **una sola
  scossa** da superare (`maxShakes = BALL_1_SHAKE`, `:11539`).
  `FinalizeCapture` (`:10907`) accende `isCriticalCapture` anche per
  `B_CRITICAL_CAPTURE_IF_OWNED >= GEN_9` (oggi `GEN_LATEST`,
  `include/config/battle.h:367`) e specie già catturata: gira **dopo** che
  la cattura è riuscita, quindi è **solo animazione**. Il lancio nel campo
  chiama la stessa `CriticalCapture` (`src/overworld_catch.c:1136`).
  Testi che dicono "il Charm attiva le critiche": `Route36_hns/scripts.inc:478`
  ("makes critical captures likelier": resta giusto), `docs/plus/FAQ.md:91`
  (da riscrivere), descrizione dell'oggetto da controllare.
- **#159**: le due coppie `sChoices_OnOff`/`sChoices_OffOn` in
  `src/option_menu.c` (~234, ~280) e `src/challenge_menu.c` (~342, ~347);
  i confronti a indice grezzo da rivedere sono elencati nell'issue.
  `docs/plus/OPTIONS.md` è generato (`tools/gen_options_doc.py`, CI).
- **#149**: `PlayerNotOnBikeMoving` (`src/field_player_avatar.c` ~911-940)
  accende `creeping` sul Surf solo durante la ricerca DexNav;
  `GetPlayerNoiseDistance` (`src/wild_encounter_ow.c` ~2410). Il Surf ha
  due velocità, nessuna lenta.
- **#163**: `TrySelectTileForOWE` / `TryMakeOWEAlpha` (`src/wild_encounter_ow.c`);
  regole in `.claude/rules/alpha.md` e `overworld_encounters.md`.
- **#146**: `sDarkShinyHealthboxPalGen3`/`Gen4` (`src/battle_gfx_sfx_util.c`);
  regole in `.claude/rules/battle_ui.md`.

Aggiunte del 11/12 (`master` 9a71372c, lette nel codice, **non** riprodotte):

- **#170**: `OverworldCatch_HandleLButton` (`src/overworld_catch.c:362`):
  il tocco di L senza scorrimento inverte `sCatch.monMode` (`:399-404`); L
  tenuto + sinistra/destra chiama `ScrollMon` in modalità Pokémon (`:385`).
  `sCatch` non è nel salvataggio: spegnere il tocco basta perché `monMode`
  resti FALSE. Altri usi di `monMode`: lancio (`:811`), pannello (`:1519`,
  `:1583`). Chi ti segue è sempre `GetFirstLiveMon()`
  (`src/event_object_movement.c:2285`).
- **#175**: `ScaleAlphaSprite` (`src/wild_encounter_ow.c:3139`) alza lo
  sprite di un quarto dell'altezza (`centerToCornerVecY`, `:3160`) e spegne i
  subsprite; scala `OWE_ALPHA_MATRIX_SCALE` 0xAB (`:3135`). Le foto del
  segnalatore (commento dell'issue) mostrano lo strato "sopra" delle caselle
  della riga superiore disegnato sopra lo sprite: ipotesi della priorità,
  da verificare.
- **#169**: la coda dell'alfa è riempita in `StartWildBattleWithOWE`
  (`src/wild_encounter_ow.c:912`); `BS_GetTotemBoost`
  (`src/battle_script_commands.c:15365`) dà una statistica per giro;
  `statAnimPlayed` (`:8069-8078`) è il percorso dell'animazione multipla.
- **#165**: `PrintDisplayMonInfo` (`src/pokemon_storage_system.c:4807`);
  `isShiny` letto a `:7861` e `:10950`, dove va letto anche `isAlpha`.

- **#177** (11/12, letti nel codice): il ramo
  `B_OUTCOME_CAUGHT` di `CB2_EndTrainerBattle` (`src/battle_setup.c:1782`)
  salta `SetBattledTrainersFlags` (`:1609`, i flag di A e B) e sospende la
  vista del solo `opponentA` (`sSightSuspendedTrainer`, un `u16`);
  `IsTrainerSightSuspended` (`:1551`) confronta con l'`opponentA` dello
  script di ciascun allenatore, quindi il secondo non è mai sospeso.
  `RecordTrainerMonCaught` (`:1536`) sa già da chi viene il Pokémon
  (`sTrainerMonCaughtFrom`). Non riprodotto.

## 4. Spazio misurato

ROM 95,46 % (CI di `master` 5aaefb67, 1 523 052 byte liberi): nessuna
fase aggiunge più di qualche KB. **Salvataggio: nessuna fase lo tocca**
(#159 cambia solo la visualizzazione, di proposito).

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **#150 cattura critica** (D1): tabella delle probabilità reali (tassi di cattura tipici × Ball × fasce del Pokédex, con e senza Charm) e scelta dell'utente di base e moltiplicatore; poi togliere in HnS il blocco senza Charm e la regola Gen 9 delle specie possedute; FAQ e testi | **Sonnet 5.5** | build verde; ROM strumentata o GDB: senza Charm le critiche capitano con la frequenza scelta e col Charm con quella scelta, contate su molti lanci in lotta **e** nel campo; una specie già catturata senza tiro critico **non** mostra più l'animazione |
| 2 | **#159 ON / OFF** (D2): mappa posizione a schermo ↔ valore salvato, descrizioni in pari, confronti a indice grezzo, `OPTIONS.md` rigenerato | **Opus 5.5** | build e CI verdi; screenshot di ogni scheda di Opzioni e Sfide nei due temi; un `.sav` vecchio carica con **ogni** impostazione uguale (confronto dei byte di `ChallengeSettings` e delle opzioni prima/dopo); il blocco a senso unico delle Sfide dal PC segue il valore, non la posizione. **Serve il `.srm`** |
| 3 | **#149 Surf silenzioso** (D3): prima la riproduzione (suono o vista?), poi andatura lenta del Surf con `creeping` | **Sonnet 5.5** | riproduzione documentata (chi nota il giocatore e quando, B tenuto e no, `autorunSurf` acceso e spento); dopo la modifica un Pokémon d'acqua a 3 caselle non si accorge col B tenuto; a terra e DexNav invariati |
| 4 | **#170 modalità Pokémon spenta** (D6): interruttore spento (`#define` in `include/config/` o in testa a `overworld_catch.c`) che toglie il tocco di L; codice della modalità intatto; `overworld_catch.md` e D17 aggiornati | **Sonnet 5.5** | build verde; in emulatore il tocco di L non cambia più il pannello, L tenuto + sinistra/destra scorre ancora le Ball, R lancia la Ball; con OVERWORLD CATCH spenta e con BUTTON MODE L=A nulla cambia |
| 5 | **#163 alfa raggiungibili** (sospesa, §5.5): ricerca limitata al rettangolo di spawn, solo dopo il tiro dell'alfa riuscito | **Opus 5.5** | criteri dell'issue: decine di spawn forzati (`Toggle Force Alpha`) su una mappa con erba recintata, mai nella parte chiusa; spawn normali su terra e Surf; nessun picco di frame misurato su un percorso grande |
| 6 | **#175 alfa grandi incastrati** (D8): riproduzione nel posto delle foto (Ebanopoli, Centro Pokémon; un negozio), confronto 1× / 1,5× per confermare la causa, poi correzione (sprite abbassato, priorità diversa o scala limitata per i fogli 64×64) | **Opus 5.5** | screenshot prima/dopo negli stessi punti, giorno e sera; pixel coperti misurati; alfa normali, follower, Surf e alfa d'acqua invariati |
| 7 | **#169 una sola animazione** (D8): contare le animazioni (ROM strumentata: chi le emette), controllare i totem e come fa SG, poi una sola `STAT_ANIM_MULTIPLE_PLUS1` per la coda | **Opus 5.5** | in emulatore un'animazione e un messaggio con l'alfa; +1 su tutte e cinque le statistiche (stadi letti); Danza Spada e Dragodanza invariate; Opportunista ed Erbaspecchio copiano ancora tutto |
| 8 | **#146 riquadro shiny scuro**: render dei riquadri veri (Gen 3 e 4), due o tre proposte, scelta dell'utente, contrasto misurato | **Sonnet 5.5** | screenshot shiny e non shiny, tema scuro, Gen 3 e 4, singola e doppia; contrasto del testo misurato sui pixel; tema chiaro invariato |
| 9 | **#165 icona alfa nel PC** (D7): sprite nell'angolo del riquadro dell'immagine, tag che non collide con quelli del box, palette contata sui `.4bpp` (§2 di CLAUDE.md); nascosto per uova, caselle vuote e non alfa; segue il cursore, il cambio di box e il Pokémon tenuto | **Sonnet 5.5** | screenshot dei due angoli e scelta dell'utente; alfa, non alfa, uovo, casella vuota, Pokémon tenuto, vista squadra, `OPTION_MOVE_ITEMS`; temi chiaro e scuro |
| 10 | **#177 TcloneR con due allenatori** (D9): riproduzione (chi è A e chi B, cattura da A e da B), poi flag a chi ha la squadra esausta e vista sospesa per il derubato; missione K (`SideQuests_OnTrainerDefeated`) vede il battuto | **Opus 5.5** | in emulatore, cattura da A e da B: il derubato non ti rivede prima del cambio di mappa, il battuto non lotta più (parlargli dà il testo di dopo la lotta); TcloneR con un allenatore solo e vittorie normali in doppio invariate |
| 11 | **Revisione finale**: `/code-review` medio sull'intero diff, `CHANGELOG.md`, regole toccate (`alpha.md`, `overworld_catch.md`, `battle_ui.md`, `battle_messages.md`, `pc_box.md`, `trainer_catch.md`, `save.md` se serve), ROM consegnata | **Opus 5.5** | CI verde; ROM provata in emulatore col `.srm` dell'utente (opzioni invariate, una cattura, un alfa). **Serve il `.srm`** |

L'ordine mette prima le decisioni già prese e le fasi piccole, poi le tre
fasi sugli alfa vicine (5-7: stesse regole e stessa ROM di prova), poi le
due grafiche (8-9), poi il TcloneR (10, aggiunto dopo). Dalla 5 alla 10 sono indipendenti e si possono scambiare.

### 5.1 Fase 1, com'è stata fatta (11/12)

- **Scelta dell'utente** (D1, dalla tabella sotto): **probabilità fissa, 1%
  dei lanci senza Catching Charm, 10% con**, uguale per ogni specie, Ball,
  PS e Pokédex. La formula dei giochi (tiro su `odds`, fasce del Pokédex)
  dava circa 10% su uno Swinub con Ultra Ball e 0% su un leggendario anche
  col Charm: l'opposto di "rara". Bulbapedia (*Catch rate*) da qui risponde
  403: le formule sono quelle del codice di expansion.
- Tabella mostrata all'utente (formula classica, PS pieni, Ultra Ball;
  cattura normale → con la critica, che lascia una scossa su quattro):
  leggendario (tasso 3) 0,8% → 30%; tasso 45 12% → 59%; tasso 120 34% →
  76%; Swinub (225) 62% → 89%. Con 1% / 10% la probabilità per lancio del
  leggendario va da 0,8% a 1,1% senza Charm e 3,8% col Charm.
- Codice: `CriticalCapture` (`src/battle_script_commands.c`) ha in HnS un
  corpo suo (`CRITICAL_CAPTURE_CHANCE` 1, `_CHARM` 10, `RandomUniform` su
  0-99); il ramo non HnS è tornato quello di expansion. Il lancio nel campo
  usa la stessa funzione (`RollShakes`, `src/overworld_catch.c`).
  `B_CRITICAL_CAPTURE_IF_OWNED` da `GEN_LATEST` a **`GEN_8`**
  (`include/config/battle.h`): era la regola Gen 9 che accendeva
  l'animazione in `FinalizeCapture` dopo ogni cattura di una specie
  posseduta. FAQ, `CHANGELOG.md` (2.0.6.PLUS.16), `quest_book.md`. Testi
  invariati e ancora giusti: descrizione del Charm ("raises the chance"),
  `Route36_hns/scripts.inc:478` ("likelier").
- **Verifica** (ROM strumentata usa-e-getta, partita nuova, dati in EWRAM
  letti dallo stub GDB di mGBA): 10 000 tiri di `CriticalCapture` dal punto
  di chiamata in `Cmd_handleballthrow`, in una lotta vera contro uno Swinub
  già catturato: **106** senza Charm, **1 032** col Charm; 10 000
  `RollShakes` del campo chiamate da un trucco: **110** senza, **1 014**
  con (attesi 100 e 1 000, scarto di una deviazione standard). Il lancio
  fisico nel campo non è stato rifatto: passa da `RollShakes`, come il
  trucco. Animazione: `isCriticalCapture` letto in `FinalizeCapture` dopo
  la cattura dello Swinub posseduto, **0** in 3 catture (una col Charm, due
  senza); **ROM di controllo** con `GEN_LATEST` e stesso salvataggio: **1**
  in 2 catture su 2 senza Charm (a 1% una critica vera vale 1 volta su 100).
- ROM: `make hns` verde, nessun avviso nei file toccati.
- Review (#179, punto opzionale accolto dall'utente): niente critica con
  `odds` 0, il lancio impossibile di ARCEUS FORMULAS (fallirebbe comunque
  la sua scossa, ma mostrava l'animazione).

**Handoff per la fase 2 (Opus 5.5)**: niente da questa fase. Serve il
`.srm` dell'utente (cancello della fase 2). Il trucco usato qui (byte in
EWRAM letto da `OverworldCatch_Update` che dà Charm, Ball, Pokémon e avvia
una lotta con `CreateScriptedWildMon` + `BattleSetup_StartScriptedWildBattle`)
funziona anche durante la scena iniziale nella camera: non serve finire
l'intro. `quest_book.md` è sopra gli 8 KB (8,3): da sfoltire alla prossima
modifica.

### 5.2 Fase 2, com'è stata fatta (11/12)

- **Solo il disegno**: `GetDisplayedChoices` (`src/option_menu.c`,
  `src/challenge_menu.c`) disegna le righe `sChoices_OffOn` con i nomi di
  `sChoices_OnOff` e l'evidenziazione sull'altro lato (`1 - sel`). Valore
  salvato, polarità e salvataggio invariati.
- **Fatti che hanno tolto lavoro** rispetto al piano dell'issue: le
  descrizioni sono indicizzate per **valore** (restano giuste da sole);
  sinistra e destra su una riga a due scelte scambiano comunque (nessuna
  direzione da invertire); i confronti a indice grezzo (`= 1; // OFF`,
  preset, Nuzlocke) e i blocchi a senso unico del PC (`*sel > prev`)
  lavorano sul valore, non sulla posizione: nessuna modifica.
- `OFF / RANDOM` e `OFF / CHAOS` restano con OFF prima: non sono righe
  ON/OFF (punto aperto dell'issue).
- `tools/gen_options_doc.py`: stesso scambio per le righe `sChoices_OffOn`
  (ordine, default in grassetto, descrizioni) e direzione del blocco del PC
  invertita su quelle righe (LEGENDARIES, LESS ESCAPES, MIRROR MODE e
  MIRROR THIEF: "only rightwards", da ON a OFF); `OPTIONS.md` rigenerato,
  `--check` verde. `save.md` (Polarità), `CHANGELOG.md`.
- **Verifica** (mGBA, `.sav` dell'utente di PLUS.11, ROM della fase):
  screenshot di tutte le righe delle 4 schede di Opzioni e delle 5 di Sfide
  (dal PC, debug → PC/Bag → Access PC → CHALLENGES): ogni riga ON/OFF ha ON
  a sinistra. Valore mostrato = valore salvato: EASY CATCH ON (noto dal
  `.sav`), ALT SHINY ON con la descrizione di ON; ALT SHINY scambiato con
  Sinistra mostra OFF e la descrizione di OFF, poi tornato. MIRROR MODE
  (OFF, dal PC "solo da ON a OFF") non passa a ON con nessuno dei due tasti.
  **Byte**: SaveBlock3 (116 byte) e opzioni di SaveBlock2 letti dallo stub
  GDB prima e dopo l'uscita dalle Opzioni (B, `Task_Save`) e dalle Sfide
  (SAVE, YES): identici tranne `candyJarExp` (SB3 +52), cifrato con la
  chiave di SaveBlock2 che cambia quando i blocchi si spostano; decifrato
  vale 72 297 prima e dopo, nei due casi. In SaveBlock2 cambia solo il
  tempo di gioco.
- **Tema scuro**: i due menu non ne hanno uno (nessun `IsDarkUiEnabled` nei
  due file; il `.sav` ha DARK UI su DARK e i menu sono chiari): gli
  screenshot valgono per i due temi.
- Non rifatto: la partita nuova sopra un salvataggio esistente (criterio
  dell'issue). La fase non tocca `oak_speech_hns.c`, `NewGameInitData` né
  il caricamento.

**Handoff per la fase 3 (Sonnet 5.5)**: il `.sav` dell'utente (PLUS.11, sei
medaglie, Percorso 43) ha AUTORUN e AUTORUN (SURF) su ON e OVERWORLD CATCH
ON: va bene per la riproduzione del Surf. Il debug ha "PC/Bag → Access PC".

### 5.3 Fase 3, com'è stata fatta (11/12)

- **Riproduzione** (ROM prima della modifica, `.sav` dell'utente: AUTORUN
  (SURF) ON, OVERWORLD CATCH ON, warp di debug Route 40 → in Surf): letto
  `gPlayerAvatar` (`0x020018cc`) durante il movimento. B tenuto: `flags` =
  `0x0008` (Surf), byte 2 = `0x02` (`creeping` **spento**); senza B uguale.
  Quindi `GetPlayerNoiseDistance` dava 2 (`OWE_HEARING_WALK`): la
  segnalazione è confermata ed è **udito**, non per forza vista.
- **Modifica**: in `PlayerNotOnBikeMoving` il ramo Surf accende `creeping` e
  usa `PlayerWalkSlow` con B tenuto se `autorunSurf == 0` e OWC acceso,
  oppure durante la ricerca DexNav (come a terra con `autoRun`). Con AUTORUN
  (SURF) spento B resta la velocità alta (P20). A terra e DexNav: righe non
  toccate. Regola: `overworld_catch.md` (Andature).
- **Dopo la modifica** (stessa riproduzione): B tenuto → byte 2 = `0x82`
  (`creeping` acceso) in 6 campioni su 6, e in ogni direzione provata
  (destra, giù); senza B `0x02`.
- **Non verificato**: il caso "Pokémon d'acqua a 3 caselle non si accorge"
  in una prova vera. Lo sprite si è fermato contro gli scogli e non ho
  osservato un "!" né prima né dopo. La parte "udito → 0" è la funzione
  condivisa con la terraferma (verificata nelle fasi di `overworld-catch`).
  La vista resta: un Pokémon col giocatore nel cono lo nota comunque.

**Handoff per la fase 4 (Sonnet 5.5)**: serve solo la modifica in
`OverworldCatch_HandleLButton` (`src/overworld_catch.c:362`, tocco di L,
`:399-404`) dietro un interruttore, senza cancellare il codice (D6). Non serve
il `.sav`.

### 5.4 Fase 4, com'è stata fatta (11/12)

- **Modifica**: `THROW_MON_MODE` FALSE in testa a `src/overworld_catch.c`;
  in `OverworldCatch_HandleLButton` il cambio di modalità al rilascio di L
  è dentro `if (THROW_MON_MODE && ...)`. Il codice della modalità (lancio
  del Pokémon, pannello, `ScrollMon`) compila ancora e resta intatto.
  `sCatch` non è salvato: `monMode` resta FALSE. D17 spento scritto in
  `overworld_catch.md` (Pannello). FAQ, README e CHANGELOG senza più "L
  cambia modalità".
- **Verifica** (`.sav` dell'utente, Route 43, OVERWORLD CATCH ON):
  `sCatch` (`0x02033bc8`, 200 byte) letto prima e dopo **tre tocchi di L**:
  identico. L tenuto: pannello "POKé BALL ×37"; L + destra: "PREMIER BALL
  ×14" (byte +0xC3 cambia); R lancia la Premier Ball.
- **Controllo** (stessa build con `THROW_MON_MODE` TRUE, stesso `.sav`): un
  tocco di L mette a 1 il bit 0 del byte +0xC3 (`monMode`) e il pannello
  diventa "VILEPLUME Lv. 38".
- **Non rifatto in emulatore**: OVERWORLD CATCH spenta e BUTTON MODE L=A.
  Entrambi escono da `OverworldCatch_HandleLButton` prima della riga
  cambiata.

**Handoff per la fase 5 (Opus 5.5)**: fatta nella stessa sessione.

### 5.5 Fase 5 (#163), sospesa (11/12)

**L'utente l'ha messa da parte** (11/12: "più tosta di quanto pensassimo").
Niente codice in `plan/open-issues-1`; il lavoro fatto è in
[`open-issues-1-163/`](open-issues-1-163/) per ripartire da qui:
`reachability-wip.patch` (ultima versione della ricerca, applicabile su
`src/wild_encounter_ow.c`), `unreach.py` (analisi offline delle mappe) e
`instr_lag.py` (strumentazione usa e getta).

**Cosa funziona già**
- Dove: in `TryMakeOWEAlpha`, **dopo** il tiro 1 su 20 e prima della scelta
  della specie: se la casella non è raggiungibile, `return` e lo spawn resta
  un Pokémon normale; `sOWEAlphaVisitMap` non si alza, la visita non è
  consumata.
- Regole del cammino (dalla griglia, come il movimento): collisione,
  terra/acqua secondo il tipo (`MetatileBehavior_IsSurfableWaterOrUnderwater`),
  sporgenze solo nella direzione del salto atterrando oltre,
  `IsElevationMismatchAt` e l'aggiornamento di `ObjectEventUpdateElevation`
  (il livello multiplo tiene quello di prima). Oggetti ignorati (si muovono o
  si tolgono). Riquadro: quello di spawn (15×9) + 2 per lato, 19×13 = 247
  caselle (indici in `u8`).
- **La classificazione è giusta.** Route 34, recinto sotto la Pensione (in
  mappa (24-26, 42-48), in gioco +7 per `MAP_OFFSET`): 40 tiri con Force
  Alpha, **13 rifiutati, tutti dentro il recinto; 27 accettati, tutti
  fuori**; 40 su 40 d'accordo con `unreach.py` sulla mappa intera (che
  parte da warp e bordi di connessione). Route 43: 22 su 22 accettati
  (l'erba si collega in alto, giusto). Acqua: **non provata**.

**Cosa blocca: il costo**
- Misure in mGBA (ROM strumentate, `REG_VCOUNT`, 1 linea = 1232 cicli; un
  frame = 228 linee). Funzioni della griglia, per chiamata:
  `MapGridGetMetatileBehaviorAt` ~370 cicli, `AreCoordsInsidePlayerMap` ~250,
  `MapGridGetCollisionAt` ~120, `MapGridGetElevationAt` ~135; un ciclo vuoto
  da ROM ~25 cicli per iterazione.
- v1 (BFS che rilegge la griglia per ogni vicino): fino a ~200 linee.
- v2 (ogni casella letta una volta dal blocco di `gBackupMapLayout`, limiti
  della mappa calcolati una volta, cache del comportamento per metatile): ~115-130
  linee a interruzioni spente. In un'area aperta la BFS visita quasi tutto il
  riquadro (max misurato 123 caselle lette, 81 estratte) e il costo è il ciclo
  stesso, non le letture.
- Salto di frame (v2, Route 43, 25 ricerche): **0 frame in ritardo** dopo una
  ricerca (contatore `gMain.vblankCounter1` fra due `OverworldBasic`).
  Passa solo perché la ricerca parte subito dopo la VBlank: margine troppo
  sottile per una mappa più carica.
- v3 (nella patch): prima un riempimento dal lato dell'alfa, limitato a 32
  caselle, che accetta le sporgenze nei due sensi (sovrastima): se si chiude
  senza toccare il giocatore è una tasca chiusa e si risponde subito. Poi la
  ricerca dal giocatore espande prima i vicini più vicini all'alfa (deque) e
  si ferma dopo 96 caselle (= irraggiungibile per questo tiro). Route 43,
  20 tiri: **29-74 linee** (interruzioni accese, quindi una sovrastima;
  v2 nelle stesse condizioni arrivava a 213), 20 su 20 accettati, 0 frame
  in ritardo. **Non ancora misurata sul recinto della Route 34** né
  confrontata coi 40 tiri.

**Da fare quando si riprende**
1. Misurare v3 sul recinto della Route 34 (warp di debug 0/16 warp 4,
   porta della Pensione, poi sinistra e giù fino a (35,53) in gioco) con
   `instr_lag.py`: linee e frame in ritardo; rifare il confronto dei 40 tiri
   con `unreach.py` (`DUMP=Route34_hns`).
2. Se resta cara: funzione in IWRAM come ARM (`ARM_FUNC`, sezione
   `.iwram`; IWRAM usata ~25,8 KB su 32, lo stack sta in cima: controllare
   il margine), oppure la ricerca a più frame (lo spawn oggi è sincrono).
3. Acqua (Surf), caso "dietro una sporgenza", e una mappa con livelli
   multipli (ponti).
4. Poi i criteri dell'issue, `alpha.md` e CHANGELOG.

**Trappole trovate**
- Coordinate: il gioco aggiunge `MAP_OFFSET` (7) a quelle di `map.bin`.
- `make hns` non accetta inizializzatori non zero in EWRAM (`.sbss`), né
  `EWRAM_DATA` su un `extern` locale.
- Su Route 43, camminando, un allenatore vede il giocatore e fa partire la
  lotta: per le misure stare fermi al punto di partenza del `.sav`.
- `unreach.py` segna come irraggiungibili molte caselle delle grotte: il
  modello di elevazione offline è grezzo lì; sulle rotte all'aperto torna.

### 5.6 Fase 6 (#175), com'è stata fatta (11/12): **si lascia com'è**

- **Riprodotto** (`.sav` dell'utente; bit alfa messo con GDB sul primo della
  squadra, `gPlayerParty` + 0x13 bit 7, in chiaro: Vileplume, foglio 32×32;
  warp di debug 0/10 warp 6, porta del Centro di Ebanopoli). Seguace in
  (30,55) in gioco, a sinistra della base della cassetta del Centro (31,55):
  da alfa (48 px, alzato di 8) il petalo destro entra nella colonna della
  cassetta e **la cassetta è disegnata sopra lo sprite**, coperchio e corpo,
  come nelle foto. Da normale (32 px) non ci arriva.
- **Causa**: è la regola dei livelli del GBA, non un errore di
  `ScaleAlphaSprite`. Le caselle dello strato "sopra" della mappa (BG1,
  priorità 1) coprono gli oggetti (priorità 2, da elevazione): un alfa più
  largo e più alto sconfina nelle caselle vicine e lì viene tagliato. Non
  servono fogli 64×64: qui sono solo mega e leggendari (Steelix mega,
  Exeggutor di Alola, Lugia, Ho-Oh...); Gyarados è 32×32.
- Misura in sabbia libera e sotto la cassetta: l'alfa occupa le righe y 42-68
  dello schermo in entrambi i casi, quindi in (31,56) non arriva al coperchio
  (y 24-40). Serve la colonna accanto.
- **Varianti** (ROM usa e getta, stesso punto;
  [`open-issues-1-175/mailbox.png`](open-issues-1-175/mailbox.png), da
  sinistra: normale, alfa oggi, A, B):
  - **A, priorità 1 per lo sprite dell'alfa** (in `ScaleAlphaSprite`): l'alfa
    è sopra la cassetta. Il prezzo: sarebbe sopra **ogni** casella dello
    strato "sopra", anche chiome degli alberi e tetti quando ci passa dietro
    (non fotografato).
  - **B, scala 1,25× (`0xCD`, alzato di 1/8)**: sconfina meno ma la cassetta
    taglia ancora il bordo.
  - C, lasciare com'è (è come il motore disegna ogni oggetto).
  - Non provata: priorità 1 solo se nelle caselle coperte dallo sprite non
    c'è un tetto o una chioma (costa una lettura della mappa per frame).

- **Decisione dell'utente (11/12): C, lasciare com'è.** Nessuna modifica
  al codice; scritto in `alpha.md` (Sprite più grande). Se un giorno si
  riprende: la modifica sarebbe in `ScaleAlphaSprite`
  (`src/wild_encounter_ow.c`, alfa sulla mappa e seguace); la cavalcatura del
  Surf ha la sua (`UpdateAlphaSurfMonSprites`).

**Handoff per la fase 7 (Opus 5.5)**: fatta nella stessa sessione.

### 5.7 Fase 7 (#169), com'è stata fatta (11/12)

- **Riprodotto** con una ROM strumentata (contatore e id di ogni
  `B_ANIM_STATS_CHANGE` emesso da `TryPlayStatChangeAnimation`), `.sav`
  dell'utente, alfa forzato con `gOWEDebugForceAlpha` sulla Route 43:
  Skarmory alfa, **5 animazioni**, id 0x0e-0x12 (`STAT_ANIM_PLUS1` + Atk,
  Def, Vel, AtkSp, DifSp), poi il messaggio unico del batch.
- **Causa**: `BS_GetTotemBoost` dà una statistica per giro e il
  `statbuffchange` di `BattleScript_ApplyTotemVarBoost` non ha l'argomento
  `stats`, quindi `TryPlayStatChangeAnimation` non sa che ne seguono altre e
  sceglie l'animazione della singola statistica. Totem e alfa passano di
  lì; Erbaspecchio e Opportunista no (`copyfoesstatincrease`, animazione già
  unica con `setbyte sSTAT_ANIM_PLAYED, TRUE`): non toccati.
- **Correzione** (`src/battle_script_commands.c`): `BS_GetTotemBoost` scrive
  in `sTotemBoostSameChangeStats` (EWRAM) le statistiche ancora in coda con
  lo **stesso** valore, come bit `1 << statId`; `Cmd_statbuffchange` le usa
  se il suo `stats` è 0 e le azzera sempre, così nessun altro
  `statbuffchange` le vede (il prossimo dopo `gettotemboost` è sempre quello
  del boost, anche via `BattleScript_TotemFlaredToLife`). Azzerata anche in
  `ResetStatBuffBatch` (inizio lotta). Valori diversi in coda (totem con +1
  e +2) restano gruppi separati, un'animazione per gruppo.
- **Verifica** (stessa ROM strumentata col fix, due lotte con alfa:
  Flaaffy e Skarmory): **1 animazione, id 0x37 = `STAT_ANIM_MULTIPLE_PLUS1`**;
  stadi del Flaaffy letti in `gBattleMons` (+0x18): PS 6, Atk-DifSp 7,
  precisione ed elusione 6, cioè +1 sulle cinque; messaggio "The wild
  SKARMORY's all stats rose!" dopo "aura flared to life" (screenshot).
- **Provati dopo** (ROM strumentata da `7e86daca6d`, lotta selvatica; mosse,
  strumento e abilità scritti in `gBattleMons`): Dragodanza +1/+1, **una**
  animazione 0x37; Danza Spada Atk +2, una animazione 0x25; avversario con
  Erbaspecchio: copia Atk e Vel +1, erba consumata, una animazione (0x0e,
  com'era: il suo script non è toccato); avversario con Opportunista: copia
  Atk +2. Contatori strumentati in `ChangeStatBuffs`, `MoveEndMirrorHerb` e
  `TryConsumeMirrorHerb` per escludere che un primo "non copia" venisse dal
  gioco: veniva dall'offset sbagliato dello strumento (sotto).
- **Erbaspecchio e Opportunista non copiano il boost dell'alfa** a inizio
  lotta: `FIRST_TURN_EVENTS_TOTEM_BOOST` azzera la coda di proposito
  (`battle_main.c`, "erase all totem boosts for Mirror Herb and
  Opportunist"). È di expansion, non di questo fix.
- **Trappola per chi scrive in `gBattleMons`**: i commenti con gli offset di
  `struct BattlePokemon` (`pokemon.h`) sono sfasati dopo `pp[]`: i `u16` sono
  allineati, `item` sta a **+0x30** (letto in `GetBattlerHoldEffectInternal`,
  `ldrh [r4, #48]`), non a +0x2F; `ability` a +0x20, mosse a +0x0C, stadi a
  +0x18 sono giusti. Passo fra battler 0x88.

### 5.8 Fase 8 (#146), com'è stata fatta (11/12)

- **Riprodotto** sul `.sav` dell'utente (tema scuro e UI Gen 4 già accesi:
  `gSaveblock3` +0x2F bit 2 e +0x11 bit 5, letti disassemblando
  `IsDarkUiEnabled`/`UseGen4BattleUI`), `FLAG_FORCE_SHINY` (0x2E2) acceso in
  RAM (SaveBlock1 +0x19E8 bit 2; **il SaveBlock1 si sposta**, il puntatore
  va riletto), shiny dall'erba della Route 43: Furret (Gen 4) e Girafarig
  (Gen 3). In Gen 4 il box è nero con le due righe sottili d'oro (entry 4),
  come nella segnalazione; in Gen 3 si vede l'anello d'oro ma il corpo è
  nero come un box normale e la coda diagonale (entry 6) resta grigio-verde.
- **Indici**: Gen 4 1 contorno + ombra del testo, 2/3 corpo alto/basso, 4
  righe, 6 bianco del testo e del riflesso; Gen 3 1 testo, 3 ombra e anello
  interno, 2/4 corpo, 5/7/8 anello e angoli, 6 coda. Singola e doppia usano
  gli stessi indici (contati sui `.4bpp` di `gen4/` e `hns/`).
- **Render**: VRAM degli oggetti, OAM e palette scaricati in lotta e
  ridisegnati con la palette da provare; il render con la palette vera
  coincide con lo screenshot su tutti i box (le sole differenze sono nello
  sprite animato del Vileplume). Tre proposte in
  [`open-issues-1-146/`](open-issues-1-146/) (`proposals_gen4.png`,
  `proposals_gen3.png`): A bronzo, B minimo (fascia ambra / sola coda), C
  bronzo forte; contrasto del testo bianco 9,1, 7,7 e 6,9:1.
- **Scelta dell'utente (11/12): A.** Corpo `RGB(12,8,2)` / `(10,6,1)`, in
  Gen 3 coda `RGB(20,15,0)`; righe e anello d'oro com'erano.
- **Verifica** (ROM di questo commit, shiny Skarmory in Gen 4, Farfetch'd in
  Gen 3; [`open-issues-1-146/result.png`](open-issues-1-146/result.png)):
  palette 7 in VRAM con i valori nuovi, palette 4 (box normale) invariata;
  pixel del corpo shiny `(99,66,16)`, testo bianco 9,1:1; box normale del
  giocatore `(41,41,41)` come prima.
- **Provati dopo**: tema chiaro, Gen 4, Raticate shiny: corpo `(239,206,16)`
  e `(222,181,0)`, cioè la palette chiara di sempre. Doppia (debug Trainers,
  Double Battle, tema scuro, Gen 4): nessuno shiny in campo, e la palette
  shiny si carica solo quando serve; quindi dump della lotta e render dei
  quattro riquadri con la palette shiny scura di HEAD al posto della 4 (il
  render con la palette vera coincide con lo screenshot su tutti i riquadri):
  [`open-issues-1-146/doubles.png`](open-issues-1-146/doubles.png). Gen 3
  chiaro e Gen 3 in doppia non provati (stesse palette, stessi indici).
- **Perché #78 l'aveva rotto** (per la storia): fino a PLUS.12 lo shiny scuro
  era oro pieno col testo bianco (2,2:1). #78 lo segnalava come "sfondo
  chiaro" e lo ha scurito, ma in Gen 4 l'unica entry libera per l'oro senza
  toccare l'ombra del testo (la 1) era la 4, due righe sottili: col corpo
  quasi nero restava un rettangolo nero. Il bronzo (A) l'ho raccomandato io
  e l'utente l'ha tenuto "per ora". L'alternativa D, giallo col testo scuro
  come nel tema chiaro (6,5:1), è renderizzata e scartata per ora.

### 5.9 Fase 9 (#165), com'è stata fatta (11/12)

- **Angolo**: render dei due angoli in
  [`open-issues-1-165/corners.png`](open-issues-1-165/corners.png); scelta
  dell'utente: **sinistra**, (14,22) in coordinate dello sprite.
- **Codice** (`pokemon_storage_system.c`): `CreateAlphaMarkSprite` carica
  `summary_screen/alpha_icon.4bpp` col tag `GFXTAG_ALPHA_MARK` (era
  `GFXTAG_17`, mai usato). Palette: **nessuna nuova**. Il box ne ha 11 a
  riposo (contate in `sSpritePaletteTags`), +3 con MOVE ITEMS e +1 col menu
  dei segni; il segno usa la palette 1 delle icone, sempre caricata, con gli
  indici del `.4bpp` (4 rosso, 5 ombra, contati) rimappati su 13
  `RGB(230,74,41)` e 15 `(65,65,65)` di `pal1.pal`. Il bit si legge in
  `SetDisplayMonData` (squadra e box); `LoadDisplayMonGfx` lo copia in
  `shownMonIsAlpha`, così il segno segue l'immagine (anche col Pokémon
  tenuto) ed è spento per uova e caselle vuote; la callback lo nasconde
  anche quando è nascosta l'immagine.
- **Verifica** (ROM di questo commit sul `.sav` dell'utente, bit alfa
  acceso in RAM: byte +0x13 = 0x82 di NATU box 4 casella 0 e del VILEPLUME
  in squadra): NATU segno visibile; TENTACRUEL non alfa e casella vuota del
  box 10 senza; NATU tenuto e portato sopra altri: resta; cambio di box:
  sparisce; vista squadra: VILEPLUME sì, QUILAVA no; MOVE ITEMS (icone
  sbiadite tranne chi ha un oggetto): NATU sì. **Uovo** (debug Give Egg, bit alfa
  acceso: +0x13 = 0x86): nessun segno. Il PC non ha codice del tema scuro
  (`IsDarkUiEnabled` assente nel file): un solo caso, provato col tema
  scuro acceso.

### 5.10 Fase 10 (#177), com'è stata fatta (11/12)

- **Riproduzione** (ROM di `HEAD` senza la correzione, `.sav` dell'utente,
  Route 43): flag di BEN (111) e RON (113) spenti in RAM (flag
  `0x500 + id`, SaveBlock1 +0x198C), i due spostati ai lati della casella
  sotto il giocatore, rivolti verso di lui, e il TcloneR messo in borsa
  (tasca strumenti chiave, `ITEM_TCLONER` = 903). Un passo: due frasi
  d'ingresso, lotta doppia con `opponentA` = BEN (SLOWBRO, WARTORTLE) e
  `opponentB` = RON (NIDOKING, CHARMELEON). Riserve a 0 PS, SLOWBRO KO,
  NIDOKING catturato: **RON ci rivede subito** (frase e nuova lotta) e il
  flag di BEN resta spento. Come nell'issue.
- **Causa** (confermata): la sospensione guardava `opponentA` della lotta,
  ma la vista confronta l'`opponentA` dello script di ogni allenatore; e il
  ramo `B_OUTCOME_CAUGHT` saltava tutti i flag.
- **Correzione** (`battle_setup.c`): `HandleTrainerMonCaughtEnd` per le due
  uscite (lotta normale e rematch). Derubato = `sTrainerMonCaughtFrom`
  (letto prima che `CountTrainerMonCaught` lo azzeri), vista sospesa. L'altro,
  con la sua metà di `gEnemyParty` tutta esausta, prende flag, Match Call e
  `SideQuests_OnTrainerDefeated(other, TRAINER_NONE)`; altrimenti, e sempre
  nei rematch (la loro contabilità copre solo `opponentA`), vista sospesa
  anche lui: `sSightSuspendedTrainers[2]`.
- **Verifica** (ROM di questo commit, stessa preparazione):
  - cattura da B (NIDOKING di RON): nessuno ci rivede; flag di BEN acceso,
    di RON no, sospeso `0x71`; parlando, BEN dà la frase di dopo la lotta,
    RON sfida;
  - cattura da A (SLOWBRO di BEN, NIDOKING KO): flag di RON acceso, di BEN
    no, sospeso `0x6f`; RON frase di dopo, BEN sfida;
  - vittoria normale in doppio (tutti KO): entrambi i flag, nessuna
    sospensione;
  - un allenatore solo (BEN parlandogli, SLOWBRO catturato): niente flag,
    sospeso `0x6f`, come prima.
- **Non provati**: rematch a due allenatori per vista (raro; il codice
  sospende entrambi) e il caso in cui l'altro allenatore ha ancora Pokémon
  (con due Pokémon avversari in campo la Ball non parte,
  `BALL_THROW_UNABLE_TWO_MONS`, quindi non dovrebbe capitare). Il cambio di
  mappa azzera ancora tutto in `ClearTrainerSightSuspension` (stesso
  chiamante, `event_data.c`). Il salvataggio non cambia.

### 5.11 Fase 11, revisione finale (11/12)

- **`/code-review` medio** su `origin/master...HEAD` (33 file). Tre
  segnalazioni, tutte verificate sul codice:
  1. **#169, coda con valori alternati** (vera, latente): con Atk +1, Def +2,
     SpAtk +1 il raggruppamento saltava il +2, quindi la Difesa restava senza
     animazione e SpAtk ne aveva una in più. Nessun `settotemboost` di HnS ha
     valori alternati (letti tutti: Teatro di Ecruteak, Ula'ula, New Sinjoh,
     Route 50), e l'alfa è sempre +1. Corretto: si raggruppano solo le
     statistiche consecutive con lo stesso valore. ROM strumentata, alfa
     forzato con Def +2: prima `0x37 0x37` (Def senza animazione), dopo
     `0x0e 0x26 0x37` (Atk +1, Def +2, multipla +1); stadi giusti.
  2. **#177, soldi dell'allenatore battuto** (vera): col flag acceso non si
     poteva più rilottarci, e la vittoria non pagava. **Scelta dell'utente:
     pagare in lotta.** `trypaybeatentraineroncatch` in coda a
     `BattleScript_SuccessBallThrow`: stessa `GetTrainerMoneyToGive` e
     risparmi della mamma di `getmoneyreward`, poi "You got ₽X for
     winning!". Verificato: cattura da RON con BEN KO dà ₽1560
     (4 × Lv 26 × 15 del Pokémaniaco), flag di BEN acceso, RON sospeso; una
     cattura selvatica non mostra nulla. Logica comune in
     `GetTrainerBeatenBesideCatch` (`battle_setup.c`), usata anche a fine
     lotta.
  3. **Rematch: sospensione con l'id del rematch** (preesistente, innocua):
     lo script ha l'id base, quindi non combacia; ma con
     `I_VS_SEEKER_CHARGING` 0 un allenatore col flag non vede mai. Annotato
     in `trainer_catch.md`, non toccato.
- **Notato, preesistente**: con la squadra piena, rispondendo Sì a "Add X to
  your party?" e poi annullando, il riquadro Sì/No resta disegnato durante
  "BOX was full" (e ora durante il messaggio dei soldi). Non toccato.
- **Col `.srm` dell'utente** (lo stesso usato in tutte le fasi, MD5
  `f02fc3e1`): alfa forzato su Route 43, comparso grande nell'erba; cattura
  in lotta di un GIRAFARIG con una Ultra Ball, finita nel PC, lotta chiusa
  normalmente. **Opzioni invariate**: ROM di `master` (`369c4a32`) e di
  questo commit sullo stesso `.sav`, dump di SaveBlock2 (0xF00 byte) e
  SaveBlock3 (116) dopo il Continue. Differiscono solo `playTimeVBlanks`,
  `lastBerryTreeUpdate` (l'ora), `encryptionKey` (nuova a ogni avvio) e i
  due campi cifrati con lei (SB2 +0x1F4, `candyJarExp` a SB3 +0x34), che
  decifrati coincidono (0 e `0x00011a69`). `ChallengeSettings`, opzioni,
  `ExtraOptions`: identici byte per byte.
- **Issue chiuse** (11/12, su richiesta dell'utente): #150, #159, #149, #146
  con un commento; #165, #169, #170, #175, #177 erano già chiuse. Aperte:
  #163 (sospesa), #160 e #7 (fuori dal piano).

## 6. Scartato, e perché

- **#159 invertendo gli array**: capovolgerebbe il significato di ogni
  impostazione nei salvataggi esistenti (polarità, `save.md`).
- **#150 tenendo la regola Gen 9 anche nel lancio**: l'utente vuole che la
  critica sia un evento vero, non un'animazione.
- **#170: R senza bersaglio cambia chi ti segue, o un messaggio "nessun
  bersaglio"**: l'utente vuole un'altra cosa (lotta automatica,
  `overworld-auto-battle.md`); finché non c'è, la modalità si spegne.
- **#165 sull'icona piccola nella griglia del box**: 30 icone per box, e
  si vedrebbe anche per i Pokémon non selezionati.
- **#7 qui**: ha già un piano aperto con le sue fasi (`test-suite.md`).
