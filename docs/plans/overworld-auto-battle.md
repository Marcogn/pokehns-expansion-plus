# Piano: lotta automatica nel campo

**Stato (23/12): chiuso, 5 fasi fatte (§5.1-§5.5)**, resta il merge della PR di
chiusura `plan/overworld-auto-battle` → `master`.

Nata da #170 (la modalità Pokémon di OVERWORLD CATCH, spenta con
`THROW_MON_MODE`). Ispirata alla modalità Vai di Scarlatto e Violetto (SV).

## 1. Cosa si fa

Con un tocco di L si passa dalla Ball al Pokémon che ti segue; R lo manda
contro il selvatico davanti, entro 5 caselle: il giocatore alza il
braccio e il Pokémon scatta. I due si scontrano sulla mappa
(due "saltelli" a testa), senza schermata di lotta:

- **vince**: il selvatico sparisce, il nostro torna e un banner dice quanta
  Esp. ha preso (un terzo della normale, solo a lui), con l'eventuale salita
  di livello; può aver perso qualche PS. Torna di corsa;
- **perde**: torna con metà dei PS massimi in meno (mai sotto 1) e la
  faccina triste; il selvatico resta dov'è.

## 2. Decisioni prese

Utente, 23/12.

| # | Decisione |
| --- | --- |
| D1 | **Si lancia sempre e solo chi ti segue**, cioè il primo della squadra che può lottare (`GetFirstLiveMon`): per mandarne un altro si cambia l'ordine della squadra (utente, 23/12). Niente scelta con L. |
| D2 | **Esclusi shiny, alfa, roamer e sciami**: il Pokémon rifiuta e non succede niente al selvatico. |
| D3 | **Nessuna evoluzione nel campo**, come in SV: arriva al primo livello preso in una lotta vera (o con una Caramella Rara). |
| D4 | **Mosse nuove**: non si imparano sul posto; il banner avvisa e si recuperano dal ricorda mosse. |
| D5 | **Nuzlocke: sconfiggere un selvatico così consuma la zona**, se no si eliminano gratis gli incontri sgraditi. Una sconfitta non la consuma. |
| D6 | **Esp.: un terzo** di quella della lotta vera, solo a chi ha combattuto. Niente EV, niente PP (come SV). |
| D7 | **Zona Safari protetta**: lì la modalità non si attiva. Vale per tutti i luoghi già vietati al lancio della Ball (`IsThrowDisabledHere`: Safari, Gara Pigliamosche, Pike, Piramide, Trainer Hill). |
| D8 | **ARCEUS FORMULAS non cambia la formula di questa lotta**: danno, STAB, tipi e riduzione dei selvatici di inizio gioco restano fuori. Le **statistiche** invece sono quelle vere del Pokémon, che con l'opzione accesa sono già quelle di Arceus: effetto indiretto, misurato nel §3.3. |
| D9 | **Niente Ball: braccio alzato e scatto.** Il giocatore fa la posa del lancio (`StartThrowPose`), il Pokémon corre dalla sua casella a quella accanto al selvatico **passando dietro al giocatore**, e torna di corsa al suo posto. (Prima versione, con la Ball in volo: scartata dall'utente dal mockup.) |
| D10 | **Il pannello in basso sparisce al lancio**: durante lo scontro ingombra. |
| D11 | **Testi dei banner**: `{nome} gained N Exp. Points!` + `HP x/y`; `{nome} grew to Lv. N!` + `It can now relearn {mossa}.` se c'è una mossa nuova; `{nome} lost and came back!` + `HP x/y`. |
| D12 | **Un altro selvatico tocca te o il Pokémon che sta lottando: lotta vera in doppio.** Dalla nostra parte chi stava lottando e il secondo della squadra che può lottare; dall'altra il selvatico dello scontro e quello che ha toccato. I due dello scontro entrano con i PS persi fin lì. Lo scontro automatico è annullato: niente Esp. sua, vale quella della lotta. |
| D13 | **Con due tipi conta solo il primo** (utente, 23/12, in fase 1), per chi attacca e per chi difende: niente ×4 né ×0,25. Sostituisce la parte di P4 sul tipo. |

D9-D12 dai mockup del 23/12 (motore vero in posa sul Percorso 29): posa,
pannello, corsa (`WALK_FAST`), salti, faccina e banner esistono già tutti.
La corsa attraverso la casella del giocatore, provata verso ovest, si legge
bene: la posa dura 16 fotogrammi, il passaggio circa altrettanti. **Verso nord
e sud non provata**: lì gli sprite si coprono in altezza.

**Scelte di implementazione** (proposte, non ancora dette dall'utente una per
una: si cambiano in fase se non piacciono). SV non le documenta:

- P1. Colpisce per primo il più veloce; a pari velocità, a caso.
- P2. La simulazione parte dai PS **massimi** di tutti e due; la perdita si
  toglie dai PS veri, minimo 1.
- P3. Con 1 PS il Pokémon non parte (tranne chi ha 1 PS massimo, Shedinja).
- P4. A = la più alta fra Attacco e Att. Speciale, D = la difesa
  corrispondente; tipo: vedi D13 (era il migliore fra quelli dell'attaccante).
- P5. CANDY JAR, catena DexNav, missioni e Pokédex non si muovono.
- P6. Tocco di L in un luogo vietato: la modalità resta su Ball; entrando in
  un luogo vietato con la modalità Pokémon accesa, torna su Ball.
- P7. **PS di D12**: si toglie la parte di perdita già mostrata (0-4 saltelli
  su 4), minimo 1 PS per tutti e due. Il nostro perde secondo le fasce di SV,
  il selvatico secondo la simulazione.
- P8. **Quando la doppia non si può fare** la lotta è singola col nuovo
  arrivato, e lo scontro si chiude prima con l'esito già deciso (PS, Esp.,
  livello, selvatico tolto se sconfitto; banner dopo la lotta):
  - un solo Pokémon in grado di lottare (sarebbe uno contro due);
  - il nuovo arrivato è un roamer o di uno sciame (li costruisce la lotta);
  - lo scontro è finito e il nostro sta tornando.

  Se il Pokémon sta ancora correndo verso il bersaglio il lancio è annullato
  senza effetti e la lotta è singola. Se tocchi **tu** l'avversario del tuo Pokémon non succede niente.
- P9. **Uno scontro per volta**: finché il Pokémon non è tornato R non lancia
  niente, nemmeno una Ball, e Start resta chiuso.
- P10. **Incontri fissi e avversari delle missioni non sono mai un bersaglio**
  (utente, 23/12): Gyarados rosso, Suicune, Snorlax, Gengar della Torre Sprout.
  Le loro lotte restano dei loro script e delle loro missioni
  (`side-quests-2.md`); qui si garantisce solo di non toccarle.
  - R usa lo stesso filtro della Ball (`OWE_GENERATED`): per lui sono un muro.
  - **Uno script che parte a metà scontro** (parlare con Gyarados, una scena, un
    allenatore) lo chiude prima, con l'esito già deciso come in P8; poi la
    lotta fissa parte **singola**. D12 vale solo per i selvatici generati.
  - Un avversario di missione resta un personaggio con script, **mai un OWE
    generato**, anche se alfa (Tauros e Dragonite): lo sprite grande si estende
    a quel personaggio, non il contrario.

## 3. Fatti verificati (23/12, `master` a98b712e)

### 3.1 Scarlatto e Violetto

Fonte: pagina *Let's Go!* di Bulbapedia (screenshot dell'utente: il sito
rifiuta la lettura automatica); esclusione degli shiny e assenza di EV
confermate da [Serebii](https://www.serebii.net/scarletviolet/letsgo.shtml).
La pagina si dichiara incompleta su Esp. e su che cosa voglia dire "vincere".

`danno = (2 × Livello / 5 + 2) × A × Potenza / (50 × D + 2) × rand × 1,5 × Tipo`

- Potenza 40; 30 se il tipo scelto è inefficace contro entrambi i tipi del
  difensore. `rand` 0,85-1. Tipo ×2 superefficace, ×0,5 poco efficace **o
  inefficace** (mai 0: la simulazione finisce sempre). La pagina non dice come si
  combinano due tipi: qui conta il primo (D13), e la potenza 30 vale quando non
  ha effetto su quello.
- Il `+2` sta **al denominatore**, come stampato. La formula classica lo
  somma fuori: può essere un errore della pagina, l'effetto è piccolo.
- PS persi, sul massimo: 0 con almeno il 75% di PS rimasti nella
  simulazione, 5% con 50-74, 10% con 25-49, 25% con 1-24, 50% se perde.

### 3.2 Codice

- `src/overworld_catch.c`: `THROW_MON_MODE` (`:62`), `CanMonBeThrown`,
  `ScrollMon`, `FindThrowTarget` (salta il follower: qui è lui a partire),
  ramo `monMode` di `OverworldCatch_TryThrow` che oggi avvia la lotta vera
  (D17 di `overworld-catch.md`): **lo sostituisce la lotta automatica**.
  `gOverworldThrowLeadSlot`, `ScrollMon` e `monSlot` **cadono** (D1): chi
  lotta è già il primo che la lotta vera manda in campo, anche in D12. In quella funzione il controllo
  `IsThrowDisabledHere` viene **prima** del ramo `monMode`: D7 è quasi già
  fatto, manca solo il tocco di L (P6).
- `CreateMonFromOWE` (`src/wild_encounter_ow.c`) crea il selvatico completo
  senza lotta. **Sullo stack, mai in `gEnemyParty`** (`overworld_catch.md`).
- `HoldOWEForThrow`, `RemoveCaughtOWE`, `ForceOWEToNoticePlayer`: tenere,
  togliere e allertare un selvatico, già usati dalla cattura.
- `GetTypeModifier` (`battle_util.h:269`) funziona fuori dalla lotta.
- **Esp.**: il conto sta dentro `Cmd_getexp`; `ApplyExperienceMultipliers`
  prende un battler e legge `gBattleMons` per il livello. Va separata una
  versione senza battler, usata da tutti e due. `B_SCALED_EXP` è GEN_3: base =
  `expYield × livello / 7`, niente scala col livello. Rispettare
  `tx_Challenges_ExpMultiplier` (0X = niente Esp.), `FLAG_DISABLE_EXP_GAIN`,
  il level cap (come in `Cmd_getexp`, **mai abbassare** chi è sopra) e il
  livello 100.
- `TryIncrementMonLevel` (`src/pokemon.c:8167`) sale di un livello e rispetta
  il cap, ma **non** ricalcola le statistiche: serve `CalculateMonStats`, e
  `AdjustFriendship(FRIENDSHIP_EVENT_GROW_LEVEL)`.
- **Zona Nuzlocke**: stesse condizioni di `GiveCaughtMon` (niente zona con
  Species Clause, One Type o regola sospesa).
- **Faccina triste già presente**: `FOLLOWER_EMOTION_SAD`, fotogrammi 4 e 5 di
  `graphics/misc/emotes.png` (HGSS); si mostra con `ObjectEventEmote`
  (`static`) → `FLDEFF_EMOTE`. Niente da prendere da Team Aqua.
- **Follower**: `MOVEMENT_TYPE_FOLLOW_PLAYER` copia i passi del giocatore, e
  `RemoveObjectEventsOutsideView` non lo toglie mai. Va sganciato per la
  durata della lotta e riagganciato. Manca (`UpdateFollowingPokemon`) con
  l'opzione spenta, NPC al seguito, PokeRide, sprite grandi al chiuso; in
  Surf è invisibile. È `GetFirstLiveMon()`, non per forza lo slot 0.
- **VRAM**: ogni oggetto tiene tutto il suo foglio (10 tile libere su 1024
  misurate nel Safari). Il follower è già caricato:
  mandare lui non costa niente.
- **Incontri fissi** (letti il 23/12): Gyarados (`LakeOfRage_hns`), Suicune
  (`Route25_hns`) e Gengar (ramo di `side-quests-2`) sono oggetti
  `TRAINER_TYPE_NONE` con `setwildbattle` o `seteventmon`: `IsOverworldWildEncounter`
  è falsa e `FindThrowTarget` dà `THROW_TARGET_BLOCKED`. Erranti di Johto: solo
  Raikou ed Entei (`InitRoamer`), OWE generati con `IsOWEBattleOnly`; oggi la
  Ball contro di loro apre la lotta, il Pokémon invece rifiuta (D2).
- **Contatto** (`TryTriggerOverworldWildEncounter`, `wild_encounter_ow.c:1552`):
  oggi fa partire la lotta sia se un selvatico tocca il giocatore sia se tocca
  **il follower** (`OBJ_EVENT_ID_FOLLOWER`). Il Pokémon in campo, lontano dal
  giocatore, la fa partire a distanza: è quello che vuole D12 (l'approccio
  dello script porta il selvatico dal giocatore). La guardia accanto a
  `OverworldCatch_IsOWEInBall` serve solo per il suo **avversario**.
- **Lotta doppia selvatica: c'è già** (`BattleSetup_StartDoubleWildBattle`,
  spenta da `B_DOUBLE_WILD_CHANCE` 0). Provata il 23/12 in emulatore, fino al
  menu dei comandi: due nostri e due selvatici, `gEnemyParty[1]` con metà PS e il
  nostro primo a 17/23, tutti entrati con i PS giusti. **Non provati** la fine
  della lotta e la cattura.
  - Il nuovo arrivato va in `gEnemyParty[0]`: lì `StartWildBattleWithOWE`
    crea già il selvatico e mette i +1 degli alfa (`OPPONENT_LEFT`).
  - `DespawnOWEOnBattleStart` toglie dalla mappa **solo** `LastTalked`: il
    secondo selvatico va tolto a mano.
  - La Ball si lancia solo con un selvatico rimasto
    (`BALL_THROW_UNABLE_TWO_MONS`).
  - La zona Nuzlocke **non** viene segnata dalle lotte in doppio
    (`battle_main.c:6046`): **questa la segna** (utente, 23/12).
  - Con un NPC al seguito la lotta diventa a squadre, ma lì il follower manca e
    lo scontro automatico non parte.
- **Fra il contatto e la lotta** c'è uno script (`lock`, avvicinamento, "!",
  verso): i controlli sono bloccati, quindi lo scontro sta fermo; si chiude in
  `OverworldCatch_OnBattleStart`, che gira **prima** che la lotta legga la
  squadra. L'esito va deciso all'impatto, come `ResolveImpact`.
- Tetto di 3 selvatici a terra (2 in grotta e in acqua): l'avversario conta,
  quindi in giro ce ne sono al massimo altri due.
- **Cose che possono succedere a metà**: lotta che parte
  (`OverworldCatch_OnBattleStart`), warp, script, cambio di mappa a piedi.
  Start è già bloccato con una Ball fuori (`OverworldCatch_IsBallOut`).

### 3.3 Bilanciamento (simulazione fuori dal gioco)

Formula di §3.1 con P1-P4, IV 15, niente EV, natura neutra, basi 70 contro
70, 8000 prove per caso. Perdita di PS tipica:

| Caso | Statistiche classiche | Statistiche di Arceus |
| --- | --- | --- |
| Pari livello | 50% sconfitta, 50% −25% | uguale |
| Lv 20, +2 livelli | −10% | −25% |
| Lv 20, +5 livelli | −5% | −10% |
| Lv 20, +10 livelli | 0 | −5% |
| Lv 20, −2 livelli | sconfitta | uguale |
| Pari livello, superefficace | −5% o −10% | uguale |
| Lv 10, −5 livelli, basi 80 contro 50 | sconfitta | −10% |

L'esito è quasi deterministico: contano livello e tipo, non la fortuna. Con le
statistiche di Arceus il **livello pesa meno e la specie di più**; chi vince
resta quasi sempre lo stesso. Niente da correggere a parte.

### 3.4 Tempi (23/12, in emulatore)

Cyndaquil Lv 7 contro Sentret Lv 2, un colpo solo, A premuto di continuo, da
quando parte la lotta a quando il giocatore si muove (4 prove per caso):

| Caso | Secondi |
| --- | --- |
| Lotta vera, opzioni di una partita nuova | 14-15 |
| FAST INTRO | 13-14 |
| FAST INTRO e FAST TRANSITION | 8-13, di solito 12 |
| Scontro automatico (mockup), dal tasto R al banner | circa 3, senza bloccare il giocatore |

**Per la taratura di D6**: a un terzo, l'Esp. al secondo è circa **1,5 volte**
quella della lotta vera (a un quarto 1,1, a un quinto 0,9). È un massimo: i
selvatici sono pochi e ricompaiono piano, vanno raggiunti a piedi, e gli scontri
persi non danno niente.

## 4. Spazio misurato

- **ROM**: `make hns` pulita, 32 260 324 byte, **96,14%**. Fino all'avviso del
  98% restano circa 620 KB: qui serve solo codice e qualche stringa.
- **Salvataggio: zero byte.** Modalità e lotta in corso stanno in EWRAM;
  l'interruttore è quello di OVERWORLD CATCH. Nessun passo di `saveVersion`.
- **EWRAM**: 95,36% (249 972 byte su 256 KB), restano circa 12 KB: basta un record
  di poche decine di byte, i due Pokémon della simulazione stanno sullo stack.
- **VRAM**: zero, il foglio del follower è già caricato.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Esito ed Esp.**: modulo `src/overworld_auto_battle.c` con formula, fasce di PS, Esp. e livelli; `ApplyExperienceMultipliers` separata dai battler. Niente grafica, modalità ancora spenta | **Opus** | build verde; test in `test/` su danno, fasce, minimo 1 PS, tipo inefficace, level cap, 0X; `make check BUILD=hns TEST_SCOPE=core` verde; in emulatore l'Esp. di una lotta vera è **identica** prima e dopo |
| 2 | **Andata, scontro e ritorno** del follower: posa e scatto senza Ball (D9), pannello giù (D10), due saltelli a testa, ritorno di corsa e riaggancio; guardia sull'avversario; il selvatico resta tenuto fino all'esito. `THROW_MON_MODE` acceso, D2 e D7 dentro | **Opus** | emulatore: vittoria e sconfitta fotografate; lo scatto guardato nelle **quattro direzioni**, col follower dietro e di lato; camminando durante lo scontro il follower si riaggancia; toccare l'avversario non fa partire niente; shiny, alfa ed erranti rifiutati; **R davanti a un incontro fisso non fa niente** (P10); **in Safari L non cambia modalità e R non manda nessuno**; OVERWORLD CATCH spenta = nulla cambia; il lancio della Ball funziona come prima |
| 3 | **Banner, faccina e casi limite**: Esp., livello, mossa nuova (D4), faccina triste; lotta che parte, warp, script, cambio mappa a metà; follower assente (messaggio); Nuzlocke (D5) | **Sonnet** | emulatore: banner nei due temi; ogni interruzione provata senza follower perso né selvatico congelato; **un secondo selvatico che tocca a metà scontro: lotta singola, PS ed Esp. giusti già in lotta, banner dopo** (P8); **parlare con un incontro fisso a metà scontro: PS ed Esp. già assegnati, lotta singola, follower al suo posto dopo** (P10); la zona Nuzlocke si segna solo con la vittoria; salva e ricarica dopo una lotta |
| 4 | **Lotta in doppio** (D12, P7): i PS persi fin lì, i due selvatici in `gEnemyParty`, tutti e due tolti dalla mappa, zona Nuzlocke, ripieghi di P8 | **Opus** | emulatore: contatto col giocatore **e** col Pokémon in campo; PS di tutti e quattro letti dalla memoria; lotta finita con vittoria, fuga, sconfitta e cattura dell'ultimo rimasto, e dopo ognuna nessun selvatico doppione né follower perso; con un solo Pokémon parte la singola; alfa come secondo: +1 a lui e non all'altro |
| 5 | **Documenti e revisione finale**: regola `overworld_auto_battle.md` e indice di `CLAUDE.md`, `overworld_catch.md` (D17 caduto), `game_modes.md`, FAQ, `OPTIONS.md` se cambia la descrizione, `CHANGELOG.md`; poi `/code-review` medium sull'intero diff, punti aperti, taratura della frazione di Esp. con l'utente (§3.4), ROM consegnata, PR di chiusura | **Opus** | ogni frase dei documenti riletta sul codice; CI e smoke test (`tools/smoke/smoke.py --maps`) verdi; ROM del branch provata |

**`.srm` dell'utente**: non serve per le fasi 1-4 (partita nuova più menu
debug); utile nella 5, per provare con una squadra vera.

### 5.1 Fase 1, com'è stata fatta (23/12)

- **`src/overworld_auto_battle.c`** (+ `.h`), non chiamato da nessuno finché la
  modalità è spenta. `AutoBattle_Decide` simula e **non tocca** i due Pokémon;
  `AutoBattle_Apply` toglie i PS (minimo 1), poi dà Esp., livelli e affetto, e
  torna i livelli saliti; `AutoBattle_CanMonFight` è P3.
- `AutoBattleOutcome`: `won`, `monStruckFirst` (chi fa il primo saltello),
  `hpLost` (PS nostri), `foeHpLost` (**percentuale** persa dal selvatico nella
  simulazione, per P7), `exp`.
- **`Cmd_getexp`**: ne escono `GetDefeatedMonExp`, `LimitExpToLevelCap` e
  `ApplyExperienceMultipliers`, che ora prendono il Pokémon e il livello, non un
  battler. Le usano la lotta vera e questa: non devono leggere `gBattleMons`.
- **`TryIncrementMonLevel` non serve**: `CalculateMonStats` ricava il livello
  dall'Esp., che il cap ha già limitato, e tiene i PS persi. Come in lotta.
- Scelte piccole: una perdita non si arrotonda mai a 0 (5% di 19 PS = 1); un
  terzo dell'Esp. si prende **dopo** i moltiplicatori e prima del cap, minimo 1
  (0X resta 0); troncatura del danno una volta sola, alla fine, minimo 1.
- **Condivisione Esp.**: il terzo di D6 è di quello che prende **chi combatte**
  nella lotta vera, che con la Condivisione accesa (o tenuta da un compagno)
  è meno dell'intero: 752 invece di 1128. `GetLoneParticipantExp` rifà quella
  divisione; la squadra qui non prende niente.
- Affetto una volta sola anche con più livelli insieme, come in lotta (+6 sia
  per uno sia per due, misurato).
- **Trovati dalla revisione della PR #269** e corretti: i due punti sopra, e il
  blocco con il randomizer CHAOS. Lì i tipi cambiano **a ogni lettura** e `min()`
  valuta due volte l'argomento: PS sotto zero e simulazione infinita. Il danno
  base si calcola una volta per lato prima dei colpi.
- **Test con la casualità**: `RNG_NONE` nei test vale sempre 0 (colpi da 1 PS).
  Servono etichette proprie (`RNG_AUTO_BATTLE_*`, `include/random.h`).
- **Verificato**: 14 test in `test/overworld_auto_battle.c` (danno, tipi, fasce,
  minimo 1 PS, Shedinja, moltiplicatori, 0X, cap raggiunto e superato, livello
  100, più livelli insieme); `make check BUILD=hns TEST_SCOPE=core` verde (155
  passati, 6 fallimenti attesi). **Esp. della lotta vera identica** fra la ROM
  di `ca83badd` e questa in 13 lotte giocate in emulatore (Typhlosion contro
  Chansey): normale, Fortunuovo, Exp. Charm, scambiato, 1,5X, 2X, 0X, tutti
  insieme, cap raggiunto a metà e superato, più livelli, Esp. spenta, Lv 100.
  Smoke test con tutte le mappe verde. ROM
  96,14%, come prima: **il linker scarta il modulo** (`--gc-sections`) finché
  nessuno lo chiama, quindi finora l'hanno eseguito solo i test.
- Il bilanciamento di §3.3 usava P4: il caso a tipi neutri non cambia, quelli
  con due tipi non erano misurati.

**Handoff per la fase 2 (Opus)**

- All'impatto: `CreateMonFromOWE` in un `struct Pokemon` **sullo stack**, poi
  `Decide` una volta sola e l'esito nel record in EWRAM. Il selvatico ha IV e
  natura a caso a ogni creazione: rifarlo darebbe un altro esito.
- `Apply` va chiamata **una volta**, alla chiusura dello scontro, sullo slot di
  `GetFirstLiveMon()` ricordato al lancio.
- `Decide` calcola l'Esp. già limitata dal cap: fra `Decide` e `Apply` il
  Pokémon non deve prendere altra Esp. (Start chiuso, P9; script e lotte
  chiudono prima, P8 e P10).
- Shiny, alfa, erranti e sciami (D2) **non** sono controllati qui: il filtro è
  del lancio.
- Per la fase 3: il nome della mossa nuova (D4) non c'è, `Apply` dà solo i
  livelli saliti.

### 5.2 Fase 2, com'è stata fatta (23/12)

- **`src/overworld_auto_battle_field.c`** (nuovo) muove i due; R, L e pannello
  restano in `overworld_catch.c`. Trappole: `.claude/rules/overworld_auto_battle.md`
  (creata ora, la fase 5 la completa).
- **Lo scontro**: braccio alzato, corsa fino alla casella prima del selvatico,
  due saltelli a testa (`SE_EFFECTIVE`), il selvatico sconfitto lampeggia e
  sparisce, ritorno di corsa. In tutto 160-220 frame, come in §3.4.
- **Selvatico subito davanti** (distanza 1): il follower gira da un lato; se
  sono chiusi tutti e due combatte dalla casella del giocatore.
- **Ritorno**: segue le caselle fatte dal giocatore, più veloce se è lontano;
  oltre 16 caselle, o cambiando mappa, rientra nella Ball e riesce al passo dopo.
- **Rifiuti**: shiny, alfa, erranti, sciami, 1 PS, strada chiusa (acqua,
  sporgenze, scale laterali, dislivelli), in bici. Per ora solo un suono (`SE_FAILURE`).
- Tolti `THROW_MON_MODE`, `ScrollMon`, `monSlot` e `gOverworldThrowLeadSlot` (D1).
- **Bug trovati provando**: correndo verso nord il follower copriva il
  giocatore; dopo una sconfitta il selvatico inseguiva il follower e apriva una
  lotta; il follower saliva su una casella a quota d'acqua (ferrovia della Route 32).
- **Verificato in emulatore** (mGBA, squadra Lv 60, Route 11 salvo dove detto):
  - quattro direzioni a distanza 1, 3 e 5, col follower dietro, di lato e
    davanti; vittoria e sconfitta fotografate (170 → 85 PS, +116 Esp. come
    `AutoBattle_GetExp`);
  - camminando durante lo scontro (via dritto, in tondo, avanti e indietro, 24
    caselle, contro il selvatico) il follower si riaggancia e non parte niente;
  - rifiutati shiny, alfa ed erranti; R davanti a Suicune (Route 25) non fa niente;
  - Safari di Fucsia: R dice che non si lancia e L non cambia modalità, mentre
    lì a flag spento lo scontro parte;
  - OVERWORLD CATCH spenta: niente; una Master Ball cattura come prima;
  - riva della Route 32: selvatico in acqua accanto si combatte, con acqua in mezzo no;
  - in anticipo sulla fase 3: lotta, warp, schermata intera, follower o selvatico
    tolti e bici a metà scontro, sempre con follower al suo posto, selvatico libero e PS ed
    Esp. dati una volta.
  - `make check BUILD=hns TEST_SCOPE=core` (155 passati, 6 fallimenti attesi) e
    `smoke.py --maps` (484 mappe) verdi. ROM 96,16%, EWRAM 95,40%.
- **Trovati da `/pr-review` sulla PR #270** e corretti, ognuno riprodotto in
  emulatore o letto sul codice: uno script metteva lo scontro in pausa e il suo
  `release` lo troncava (ora P10: si chiude prima, a controlli bloccati); con
  BUTTON MODE L=A si restava in modalità Pokémon senza poter lanciare Ball; L+R
  (ricerca DexNav) cambiava modalità; saltando una sporgenza il follower finiva
  sulla casella del giocatore; chiudendo a metà di un salto o dell'uscita dalla
  Ball lo sprite restava fuori posto.
- **Non provato**: Gara, Pike, Piramide e Trainer Hill (stesso controllo della
  Safari); un secondo selvatico naturale che tocca a metà scontro (fase 3); la
  console vera.

**Handoff per la fase 3 (Sonnet)**

- **Banner**: l'esito è in `sFight.outcome`; i livelli saliti li torna
  `AutoBattle_Apply`, che `ApplyOutcome` oggi ignora. È l'unico punto che
  applica, anche per `AutoBattle_Finish`: accoda da lì. Con una lotta che parte
  il banner va **dopo** (P8); `TryStartResults` aspetta già la fine dello scontro.
  Il nome della mossa nuova (D4) non c'è ancora.
- **Faccina triste**: al rientro in `FIGHT_RETURN` dopo una sconfitta.
- **Script a metà scontro (P10)**: fatto, `OverworldCatch_UpdatePanel` chiude lo
  scontro appena i controlli si bloccano. Resta da provare parlando davvero con
  un incontro fisso (qui lo script partiva da GDB).
- **Follower assente**: `AutoBattle_TryStart` torna FALSE per tutti i rifiuti;
  per il messaggio serve distinguere quello (`IsFollowerVisible`, `NULL`).
- **Nuzlocke (D5)**: niente ancora.
- Lotta, warp e schermate sono già chiuse da `AutoBattle_Finish`: provare con
  un secondo selvatico **naturale** (qui la lotta partiva da GDB).
- Per la fase 4: il contatto con un secondo selvatico avvia uno script, quindi
  oggi lo scontro è **già chiuso** quando la lotta parte: la doppia (D12) deve
  intercettare prima di quella chiusura. `hopsDone` (0-4) in `sFight` è la parte di perdita già mostrata (P7).

### 5.3 Fase 3, com'è stata fatta (23/12)

- **Banner** (`OverworldCatch_AddFightBanner`, chiamato da `ApplyOutcome`,
  quindi anche quando lo scontro è chiuso a metà): è un foglietto della pila
  delle catture (`CatchBanner.kind`). Font più stretto se il nome non ci sta.
- **Scelte di D11** (non dette dall'utente una per una, si cambiano se non
  piacciono): un **solo** foglietto per scontro (nella pila si legge solo
  quello sopra); con un livello la riga 1 è `grew to Lv. N!` **al posto**
  dell'Esp.; la riga 2 è `It can now relearn X.` al posto dei PS, con la
  **prima** mossa nuova se sono più d'una; con Esp. 0 (0X, cap) resta
  `gained 0 Exp. Points!`.
- **Faccina triste** all'inizio del ritorno (`ObjectEventEmote`, ora non più
  `static`). Guardando a sud il follower è in alto e il foglietto la copre in
  parte nei primi istanti.
- **Follower assente**: `Your POKéMON isn't following you!`, detto solo con un
  selvatico nel mirino. Gli altri rifiuti restano col solo suono.
- **Nuzlocke (D5)**: `NuzlockeUseZone` (`nuzlocke.c`), usata anche dalla
  cattura lanciata.
- **Trovato leggendo il codice**: il popup del nome mappa butta i foglietti,
  quindi dopo un warp a metà scontro l'esito non si vedeva mai. Ora quelli mai
  disegnati (`unseen`) restano e aspettano che il popup se ne vada.
- **Verificato** (libmgba, script usa-e-getta, Route 31, partita nuova):
  - banner di vittoria, livello, mossa nuova, sconfitta, nickname di 12 `W`,
    tema chiaro e scuro; faccina; PS 170 → 85;
  - secondo selvatico toccato a metà: nei saltelli lotta singola, Esp. data una
    volta, banner dopo; nella corsa di andata niente Esp. né banner;
  - script di Suicune su un personaggio accanto, premendo A a metà: lotta
    fissa singola, Esp. già data, banner dopo, follower al primo passo. Il
    Suicune vero non ha selvatici intorno e Gyarados si raggiunge solo in Surf;
  - warp a metà: banner dopo il nome della mappa;
  - Nuzlocke: zona segnata con la vittoria, non con la sconfitta;
  - salva, reset, Continue dopo uno scontro: PS, livello ed Esp. invariati;
  - test `core` (156 passati, 6 fallimenti attesi), `smoke.py --maps` (484).
    ROM 96,19%, EWRAM 95,43%.
- **Trovato dalla revisione della PR #272** e corretto: passando a piedi nella
  mappa accanto a metà scontro si segnava la zona Nuzlocke sbagliata. Riprodotto
  dal Percorso 30 al 31 (segnata la 78 invece della 77), poi giusto.
- **Non provato**: la console vera.

**Handoff per la fase 4 (Opus)**

- Il contatto col secondo selvatico apre uno script: oggi
  `OverworldCatch_UpdatePanel` chiude lo scontro (`AutoBattle_Finish`) prima
  della lotta. La doppia (D12) deve intercettare **prima**.
- `Finish` nei saltelli passa da `ApplyOutcome`, che ora fa anche zona
  Nuzlocke e banner: per la doppia non va chiamato (niente Esp. sua, niente
  banner). La zona la segna la lotta in doppio a parte (§3.2).
- `hopsDone` (0-4) resta la parte di perdita già mostrata (P7).
- Prove: `tools/smoke/rom.py` basta (selvatici spostati con
  `MoveObjectEventToMapCoords`); non camminare per farli nascere, ti toccano.

### 5.4 Fase 4, com'è stata fatta (23/12)

- **`AutoBattle_TryJoin`**, chiamata dal contatto (`TryTriggerOverworldWildEncounter`)
  e da A su un selvatico, prima che lo script blocchi i controlli: segna lo
  scontro come "raggiunto" solo durante i saltelli e se la doppia si può fare
  (P8). `OverworldCatch_UpdatePanel` allora non lo chiude.
- **`AutoBattle_TrySetUpDoubleBattle`** (da `StartWildBattleWithOWE`) mette il
  selvatico dello scontro in `gEnemyParty[1]` e toglie i PS
  (`AutoBattle_ApplyPartial`); **`AutoBattle_OnBattleLoaded`** (da
  `DespawnOWEOnBattleStart`, a schermo coperto) lo toglie dalla mappa e rimette
  il follower al suo posto. Niente Esp. sua né foglietto.
- Il selvatico della simulazione ora sta in `sFight.foeMon` (100 byte di EWRAM,
  non più sullo stack): in lotta entra **quello**, stessi IV e natura.
- **Scelte piccole**: un saltello già iniziato al contatto finisce durante lo
  script, quindi conta; la perdita si arrotonda per eccesso.
- **Nuzlocke, non previsto dal piano**: le regole (Species Clause, One Type,
  zona) guardavano solo `gEnemyParty[0]`. Nella doppia valgono **per ciascuno**
  (`SetNuzlockeChecksForDouble`): Ball rifiutata o no secondo chi è rimasto, icona
  giusta accanto a ogni barra. La zona si consuma, con qualunque esito, se
  almeno uno dei due contava.
- **Verificato** (libmgba, `tools/smoke/rom.py`, Percorso 31, Typhlosion e Furret
  Lv 20; PS letti da `gPlayerParty` e `gEnemyParty`):
  - contatto col giocatore, A su un selvatico, contatto col Pokémon in campo
    (anche **naturale**, da un inseguitore): doppia, nuovo arrivato in 0;
  - PS: 2 saltelli su 4 con vittoria decisa, selvatico 23/47 e nostro 63/63; 3 su
    4 con sconfitta decisa, 39/63 e 36/85; contatto a metà del primo, 55/63 e 68/85;
  - vittoria, fuga, sconfitta (Centro Pokémon) e cattura dell'ultimo rimasto, a
    sinistra e a destra: tutti e due spariti dalla mappa, follower che segue;
    con due selvatici la Ball è rifiutata;
  - singola con un solo Pokémon, col secondo esausto, col nuovo arrivato di
    uno sciame, durante la corsa di andata, dopo la sconfitta del selvatico e al ritorno;
  - alfa come nuovo arrivato: +1 alle cinque statistiche a lui, 0 all'altro;
  - Nuzlocke: zona segnata se almeno uno conta, non se le due specie sono già
    prese; Ball permessa sul nuovo e rifiutata su quello già preso.
  - test `core` (157 passati, 6 fallimenti attesi), `smoke.py --maps` (484).
    ROM 96,19%, EWRAM 95,47%.
- **Trovati dalla revisione della PR #275**, riprodotti e corretti:
  - **MIRROR MODE** copiava i selvatici al posto della squadra (e con MIRROR
    THIEF la perdeva): chiedeva `BATTLE_TYPE_DOUBLE`, ora solo un allenatore,
    come dice l'opzione. Prima nessuna doppia selvatica era raggiungibile;
  - passando nella mappa accanto a metà scontro, i due selvatici usavano la zona
    Nuzlocke del giocatore: ora quello dello scontro usa la sua (`mapSec`).
- **Non provato**: vagante come nuovo arrivato (stesso controllo dello sciame,
  `IsOWEBattleOnly`); la doppia con One Type accesa; la console vera.

**Handoff per la fase 5 (Opus)**

- Il codice è completo: restano documenti, revisione dell'intero diff, taratura
  di D6 (un terzo, §3.4) con l'utente, ROM e PR di chiusura.
- La regola `overworld_auto_battle.md` è già in pari; mancano l'indice di
  `CLAUDE.md`, `overworld_catch.md` (D17), FAQ e forse `OPTIONS.md`.
- Da dire all'utente per conferma: D11 come scelto in fase 3 (§5.3), saltello
  iniziato che conta, regole Nuzlocke per ciascuno dei due.
- Utile il suo `.srm` per provare con una squadra vera.

### 5.5 Fase 5, com'è stata fatta (23/12)

- **Documenti**: FAQ (sei domande in *Catching on the map*), README,
  `AT_A_GLANCE.md`, CHANGELOG riscritto a punti, rapporto dei port, regole
  `overworld_auto_battle.md` e `game_modes.md`. `overworld_catch.md` (D17) e
  l'indice di `CLAUDE.md` erano già in pari. La descrizione di OVERWORLD CATCH
  ora nomina il tocco di L: prima niente nel gioco lo diceva.
- **Trovato da `/code-review` sull'intero diff** e corretto: con SURVIVE POISON
  spento, il veleno che manda a 0 PS chi lotta a metà scontro chiudeva lo scontro
  come vinto. Il foglietto annunciava un'Esp. mai data, il selvatico spariva e la
  zona Nuzlocke era consumata. Ora lo scontro è nullo (`AutoBattle_Finish`).
- **Verificato** con libmgba e il `.srm` dell'utente (squadra Lv 57, Ampharos in
  testa, statistiche di Arceus, tema scuro; Percorso 31):
  - veleno a metà scontro, con un passo vero, SURVIVE POISON spento: prima
    `gained 24 Exp. Points!` con `HP 0/316` e selvatico sparito; dopo niente
    foglietto e selvatico al suo posto. Con SURVIVE POISON acceso l'esito resta;
  - vittoria (Lv 19, +24 Esp., nessun PS perso), sconfitta contro un Tyranitar Lv 100
    (316 → 158, faccina), ritorno del follower;
  - doppia contro Mareep Lv 45 e Pichu Lv 40 (45/91 PS all'ingresso), vinta: nessun
    selvatico rimasto, follower al suo posto, Esp. della sola lotta;
  - Start chiuso durante lo scontro; salva, reset, Continue: squadra identica;
  - la descrizione nuova sta nel riquadro;
  - test `core` (157 passati, 6 fallimenti attesi), `smoke.py --maps` (484),
    controlli Python della CI. ROM 96,19%, EWRAM 95,47%.
- **Segnalato dall'utente** e corretto (errore di prima del piano): pannello e
  foglietti blu su blu col tema scuro dopo una chiamata del Pokégear partita da
  uno script. Trappola in `dark_ui.md`; riprodotto con la chiamata di Elm a
  Violapoli: testo da `#AD9494` su `#394263` a `#E7FFFF` su `#102931`.
- **Non provato**: la console vera.
- **Da confermare con l'utente** (sono scelte già nel gioco, si cambiano con poco):
  - la frazione di Esp. (D6): lasciata a **un terzo** (`AUTO_BATTLE_EXP_DIVISOR`);
  - i testi dei banner (§5.3), il saltello già iniziato che conta e le regole
    Nuzlocke per ciascuno dei due selvatici (§5.4).

## 6. Scartato, e perché

- **Moltiplicatore per ogni tipo del difensore e tipo migliore di chi attacca**
  (prima versione della fase 1): l'utente vuole solo il primo tipo (D13).
- **Scelta di un altro della squadra** con L (era una fase a sé): la decide
  l'ordine della squadra (D1). Avrebbe voluto uno sprite in più in VRAM e un
  punto da cui farlo comparire, ora che non c'è la Ball (D9).
- **Statistiche tirate a caso** (prima idea): SV non fa così, e il selvatico
  vero si può già creare senza lotta. A caso, livello e tipo non conterebbero.
- **Formula di danno di Arceus**: pesata per la lotta a turni con mosse vere;
  le fasce di PS di SV sono tarate sulla formula di SV.
- **Esp. a tutta la squadra** (come SV): l'utente la vuole solo a chi combatte.
- **Evoluzione subito**: è una schermata intera, interromperebbe il campo.
- **Attacchi in autonomia** (in SV il Pokémon cerca da sé i selvatici) e
  raccolta di oggetti: fuori misura, e i selvatici ricompaiono di continuo.
- **Faccine di Team Aqua**: quella triste c'è già.
