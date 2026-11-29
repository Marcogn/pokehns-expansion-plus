# Piano: missioni secondarie (13 missioni del quest book)

**Stato (29/11): fasi 1-7 fatte; prossima: fase 8, L (Sonnet 5.5). K (fantallenatori) è nelle fasi 9-10, prima di documentazione e revisione finale (§5.8; utente 29/11).**

Missioni scelte dall'utente il 27/11 da una proposta di 15 (numeri della
proposta tra parentesi, tenuti per riferimento). Il "giardino di Bill"
(`docs/plans/new_quests.md` §1) **non** è in questo piano: chiede una mappa
nuova e resta a parte. Lo sciame (proposta 10) è scartato (§6).

Prima di toccare il codice leggere `.claude/rules/quest_book.md`, la ricetta
`/add-quest` e `docs/plans/quest-log.md` §6.

## 1. Cosa si fa

| Id | Missione (proposta) | Chi / dove | Obiettivo (a step dove indicato) | Premio finale |
| --- | --- | --- | --- | --- |
| A | **Maestro del lancio** (4) | Camper, Percorso 36 | 3 sottomissioni: 10 catture senza essere notato, 5 catture da 5 caselle, 3 catture in acqua (da riva o dal Surf, fase 2) | **Cromamuleto Cattura** (`ITEM_CATCHING_CHARM`) |
| B | **La scuola ninja** (5) | allieva di Janine, Fucsiapoli | iniziare 5 lotte toccando un selvatico che non ti ha notato | **Focus Sash** |
| C | **Eevee al sole** (3) | signora della Villa, Azzurropoli | dopo Red's Path: mostrarle un Umbreon (`new_quests.md` §3) | Eevee Lv 5 con amicizia vicina alla soglia |
| D | **Gli starter di Oak** (2) | Oak, Biancavilla | 3 step a 3, 5 e 7 sfide vinte di Red's Path (`new_quests.md` §2) | Bulbasaur Lv 5, Squirtle Lv 10, Charmander Lv 5, OT OAK, ID **15196** |
| E | **Le Ball di Kurt** (6) | Kurt, Azalina | a step: una cattura con ognuna delle 7 Ball ghicocca | **Dream Ball ×5** |
| F | **Il Pokédex di Johto** (7) | Elm | a step: 50/100/150/200/250/282 catturati | **Cromamuleto** (`ITEM_SHINY_CHARM`) |
| G | **Collezionista di tipi** (8) | aiutante **nuovo** nel laboratorio di Elm | per ogni tipo 5 specie catturate (doppio tipo conta per entrambi; utente 29/11, era "6/12/18 tipi") | 18 Tappi Bottiglia, alla fine **4 Tappi d'Oro** (era l'Exp Charm) |
| H | **Rapporto Unown** (9) | laboratorio delle Rovine d'Alfa | a step: 7/14/21/28 forme diverse catturate | **Choice Scarf** |
| I | **La pensione** (11) | pensione, Percorso 34 | 10 uova schiuse | **Ovalcromamuleto** (`ITEM_OVAL_CHARM`) |
| J | **Allenamento Hyper** (12) | NPC nuovo (luogo da scegliere in fase) | portargli un Pokémon al Lv 100; **solo con PLAYER IVs normali** | **Tappo d'Oro**; poi l'NPC fa l'Hyper Training e vende Tappi |
| K | ~~Rivincite al telefono~~ → **Fantallenatori** (29/11, §5.8, fasi 9-10) | un fantallenatore per percorso con allenatori | battere tutti gli allenatori del percorso | un oggetto competitivo per percorso |
| L | **Censimento DexNav** (14) | "uomo sul campo" di Elm, nuovo, all'aperto a Borgo Foglianova vicino al Percorso 29 | 18 percorsi di Johto (29-46) **senza ordine**: tutte le specie del DexNav del percorso catturate (D9) | Exp Candy per percorso, alla fine **Eviolite** |
| M | **Il custode del Safari** (15) | Zona Safari, Fucsiapoli | una specie per area: Beldum, Castform, Bagon, Absol (fase 7) | **Tappo d'Oro** (29/11; l'Assault Vest passa ai premi di K) |

Premi intermedi (step) e Tappi Bottiglia: tabella in §2, D9.

## 2. Decisioni prese

Risposte dell'utente (27/11).

| # | Decisione |
| --- | --- |
| D1 | **Dialoghi li scrive l'utente in sessione.** All'inizio di ogni fase la sessione elenca i dialoghi che servono, ognuno con: NPC (grafica, mappa, posizione), **situazione completa** (stato della missione, cosa sa il giocatore, cosa succede prima e dopo), condizione che lo fa partire e domande sì/no. L'utente li scrive; la sessione li sistema (a capo `\n`/`\l`/`\p`, larghezza della finestra, `{PLAYER}`, `{STR_VAR_*}`), li mette negli script e mostra il risultato prima del commit. I testi del gioco sono in inglese: se l'utente scrive in italiano la sessione propone la traduzione e la fa approvare. Anche i testi del quest book (nome, step, sottomissioni) seguono questa regola. |
| D2 | **Missioni che usano la cattura OW** (A, sottomissione "non visto"): a OVERWORLD CATCH accesa conta il lancio su un Pokémon che non ti ha notato; **spenta**, conta una cattura in lotta **al primo turno** con Poké, Mega o Ultra Ball (nessun'altra Ball). Le sottomissioni "lancio lungo" e "in acqua da terra" esistono solo a cattura accesa: spenta, il quest book le mostra con "richiede OVERWORLD CATCH". In futuro le lotte normali spariranno: allora l'alternativa si toglie. |
| D3 | **Cattura critica solo col Cromamuleto Cattura.** Oggi `B_CRITICAL_CAPTURE` è `FALSE` (`include/config/battle.h:365`): senza amuleto il gioco resta com'è. Con l'amuleto in borsa la critica è attiva con la formula di expansion (`CriticalCapture`, `src/battle_script_commands.c:11126`, ×2 di `B_CATCHING_CHARM_BOOST` 100) **in lotta e nel lancio OW** (una sola scossa, esito deciso in `ResolveImpact`). |
| D4 | **Unown: step a numero** 7/14/21/28 forme diverse catturate. Gli incontri non si toccano (i puzzle non sbloccano lettere, §3). Le lettere prese stanno in una maschera di 28 bit in SaveBlock3. |
| D5 | **Tappi Bottiglia**: premio di alcuni step. L'NPC della J **non vende tappi** (utente, 28/11). **Deciso (29/11)**: si vendono da un montanaro a Via Vittoria (1F, prima dell'uscita verso l'Altopiano), Tappo 20.000 e Tappo d'Oro 60.000 (i prezzi degli oggetti), che li raccoglie per il mondo e vuole andare a Galar dal Digging Duo; oltre a essere premi di step. |
| D6 | **Eevee**: Lv 5 con **amicizia 200** (utente, 28/11: non basta un livello per Espeon, soglia 220; era "vicina alla soglia"). Niente Pietra Splendore: in questo repo Espeon si ottiene solo con l'amicizia di giorno (`src/data/pokemon/species_info/gen_1_families.h:18871`). Valore esatto di amicizia da proporre nella fase. |
| D7 | **ID allenatore**: Oak **15196** (era 151096, 15/10/96, la data di Blu in Giappone secondo i siti ufficiali giapponesi; Bulbapedia la indica come data dell'annuncio su CoroCoro), Red **28998** (era 280998, 28/09/98, uscita di Rosso e Blu in Nord America). Il riassunto stampa `(u16)OTID` su 5 cifre (`src/pokemon_summary_screen.c:3985`): i numeri a 6 cifre sarebbero apparsi come 20024 e 18854. Fonti: [Bulbapedia, Red and Blue](https://bulbapedia.bulbagarden.net/wiki/Pok%C3%A9mon_Red_and_Blue_Versions), [Bulbapedia, Blue (Japanese)](https://bulbapedia.bulbagarden.net/wiki/Pok%C3%A9mon_Blue_Version_(Japanese)). |
| D8 | **Allenamento Hyper solo con PLAYER IVs normali** (`tx_Challenges_MaxPartyIVs == 0`, `include/global.h:316`; 1 = tutti 31, 2 = 30-31, `src/pokemon.c:3277`). L'opzione è `LOCK_FREE` (`src/challenge_menu.c:218`): la condizione si legge **ogni volta** (missione bloccata e NPC che rifiuta se l'opzione è diversa da 0), non una volta sola. |
| D9 | **Censimento DexNav (L): tutti i percorsi di Johto**, 29-46, **senza ordine** (utente 29/11, era "in ordine di numero"): una sottomissione per percorso. Un percorso è completo quando ogni specie selvatica che il DexNav mostra lì (erba e acqua, **giorno e notte**) è **catturata nel Pokédex**: valgono anche le catture di prima. Alla cattura dell'ultima specie l'NPC **chiama il giocatore** ("hai catturato tutti i Pokémon del Percorso X? Vieni a ritirare la ricompensa!"). |
| D10 | Premi finali come in §1 (proposta accettata). **Premi degli step**: proposta da confermare nella fase di ogni missione, con questi vincoli: solo oggetti che oggi non si ottengono (§3) o consumabili (Exp Candy, Ball), almeno un Tappo Bottiglia negli step di E, F, G, H, K, L, M. |

## 3. Fatti verificati (27/11; quelli delle fasi fatte sono nel diario)

**Premi che oggi non si ottengono** (cercati in `data/maps/*_hns/scripts.inc`,
`map.json` e `src/shop.c`): Exp Charm, Choice Band, Assault Vest, Eviolite,
Rocky Helmet, Weakness Policy, Heavy-Duty Boots.
Già usati come premio: Shiny/Oval/Catching Charm, Choice Scarf, Focus Sash, Exp Candy XL, Dream Ball.
**Si comprano** (non usarli come premio): Cerotto/Capsula Abilità (Mart di
Violapoli), Mente (fiori di Fiordoropoli), Ball ghicocca (Kurt e i Mart),
Tappi (montanaro di Via Vittoria).

**Amuleti**: Oval Charm `src/daycare.c`; Exp Charm
`src/battle_script_commands.c` (premio dell'esperienza).

**Sciami**: in HnS non c'è un sistema di sciami (solo gli "outbreak" di Smeraldo
nati dalla TV, `SetUpMassOutbreakEncounter`).

**Uova, rivincite, Safari**: nell'handoff della fase 7 (§5).

**Percorsi di Johto 29-46** (fase 8): tutti hanno incontri in
`src/data/wild_encounters.json` (quasi tutti giorno e notte). "Tutte le specie
della mappa" = D9: erba e acqua del DexNav, tutte le fasce orarie (non pesca né
Spaccaroccia; le specie "nascoste" del DexNav solo se l'utente le vuole).

**Quest book**: `struct QuestInfo` in `include/quest_log.h`. Fonti VAR, FUNC,
OWN; id in coda, mai in mezzo (`include/constants/quests.h`).

## 4. Spazio (29/11, fine fase 6)

- ROM 95,21% (avviso al 98%; fine fase 7).
- Quest book: 15 missioni su 48; slot propri 0 su 16; sottomissioni proprie 0
  su 32 (E e M usano sottomissioni FUNC).
- SaveBlock3: 104 byte su 116. Var `VAR_SQ_*`: riservata solo L; flag
  liberi 0x4A2-0x4A7.

## 5. Fasi

Una fase per sessione (`/next-phase side-quests`). Ogni fase con missioni
comincia dall'elenco dei dialoghi (D1) e aspetta i testi dell'utente prima
di scrivere gli script. Ogni missione nuova: id in coda, voce in
`src/data/quests.h`, `CHANGELOG.md`, verifica in emulatore con un caso che
fallisce prima della condizione.

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Fondamenta**: aggancio comune di cattura (lotta e lancio, §3) con Ball, forma, "non notato", primo turno; maschera Unown in SaveBlock3 con passo 16; var e flag scelti e dimostrati a zero; ROM rimisurata | **Opus 5.5** | build verde; il `.srm` dell'utente carica, maschera e var nuove leggono 0, checksum regge; con una ROM strumentata l'aggancio scatta una volta per cattura in lotta e una per lancio, mai per un lancio a vuoto. **Serve il `.srm`** |
| 2 | **A Maestro del lancio + cattura critica col Cromamuleto** (D2, D3) | **Opus 5.5** | build verde; senza amuleto mai critica (lotta e OW, 50 prove via debug); con l'amuleto la critica compare, in OW con una scossa; le tre sottomissioni si contano solo nei casi giusti (lancio notato non conta, Quick Ball al primo turno a cattura spenta non conta); premio ritirato una volta. **Serve il `.srm`** |
| 3 | **B ninja, C Eevee, J Hyper Training** (D6, D8, D5) | **Sonnet 5.5** | build verde; B: lotta da selvatico che ti ha notato non conta; C: Eevee con l'amicizia scelta, Espeon di giorno dopo un livello; J: con PLAYER IVs ≠ 0 bloccata e NPC che rifiuta, con 0 un Lv 100 riceve il Tappo d'Oro e l'Hyper Training cambia l'IV nel riassunto; Tappi in vendita. Screenshot del quest book |
| 4 | **D Gli starter di Oak** (D7) | **Sonnet 5.5** | build verde; con 2, 3, 5, 7 sfide vinte via debug lo step giusto e un solo starter per step; riassunto con OT OAK e ID 15196; squadra piena gestita (PC o attesa, da decidere con l'utente) |
| 5 | **F Pokédex di Johto, G Collezionista di tipi** | **Sonnet 5.5** | build verde; contatori portati a soglia e oltre via debug: stato, "NEW" e premi giusti, nessun premio doppio; G conta i tipi delle specie catturate (forme regionali comprese: da decidere in fase) |
| 6 | **E Le Ball di Kurt, H Rapporto Unown** | **Sonnet 5.5** | build verde; E: Ball giusta contata in lotta e nel lancio, Ball ghicocca comprata non basta senza cattura; H: due Unown della stessa lettera contano uno; step 7/14/21/28 |
| 7 | **I pensione, M Safari** (K spostata: §5.8) | **Sonnet 5.5** | build verde; I conta dall'accettazione, step 1/3/5/7 = Tappo e 10 = Ovalcromamuleto; M: una specie per area, Absol nella boscaglia non conta, Tappo d'Oro una volta |
| 8 | **L Censimento DexNav** (D9) | **Sonnet 5.5** | build verde; lista delle specie per percorso generata dai dati degli incontri (non scritta a mano) e confrontata con il DexNav in emulatore su 3 percorsi; step che avanza solo a percorso completo |
| 9 | **K Fantallenatori, motore e 3 percorsi pilota** (§5.8) | **Opus 5.5** | §5.8; **serve il `.srm`** (migrazione dei flag) |
| 10 | **K Fantallenatori, gli altri 35 percorsi e i premi** (§5.8) | **Sonnet 5.5** | §5.8 |
| 11 | **Documentazione**: CHANGELOG, `quest_book.md` (missioni e id), `README`, `SOULGOLD_PORT_REPORT.md` se serve, CLAUDE.md §7 solo se nasce una regola nuova | **Haiku 5.5** | ogni affermazione della regola controllata sul codice; `/doc-sync` pulito |
| 12 | **Revisione finale**: `/code-review` medio sul diff delle fasi 1-11, punti aperti provati in emulatore, ROM consegnata, **punti esclamativi sugli NPC (§5.7)** | **Opus 5.5** | build e CI verdi, ROM sotto il 98%; tutte le 13 missioni (K compresa) aperte nel quest book in tutti e due i temi. **Serve il `.srm`** |

### 5.1-5.6 Fasi fatte (riassunto; diario in `docs/claude/side-quests-history.md`)

| Fase | Cosa | Dove sta il dettaglio |
| --- | --- | --- |
| 1 (28/11) | `SideQuests_OnCatch` in lotta e nel lancio; maschera Unown a SB3 +100, `SAVE_VERSION 16` (riempita da squadra e PC); 10 var `VAR_SQ_*` e 16 flag da 0x498 | `quest_book.md` "fondamenta"; `save-history.md` |
| 2 (28/11) | A Maestro del lancio (Camper, Percorso 36); critica solo col Cromamuleto Cattura | `quest_book.md` §A |
| 3 (28/11) | B ninja (fuori dalla palestra di Fucsiapoli), C Eevee (Villa, amicizia 200), J Hyper Training (fuori dal Dojo, non vende tappi) | `quest_book.md` §B, C, J |
| 4 (28/11) | D starter di Oak (3/5/7 sfide di Red's Path, OT OAK, ID 15196) | `quest_book.md` §D |
| 5 (29/11) | F Pokédex di Johto (Elm), G Collezionista di tipi (aiutante nuovo), montanaro dei Tappi a Via Vittoria | `quest_book.md` §F, G |
| 6 (29/11) | E Ball di Kurt (dopo il pozzo), H Rapporto Unown (scienziato del laboratorio, dopo la medaglia di Violapoli); review di #93: premio finale di H con la borsa piena | `quest_book.md` §E, H |
| 7 (29/11) | I Egg Survey (ragazzo nuovo nella pensione), M Safari Challenge (custode nuovo nell'ingresso del Safari); K tolta | `quest_book.md` §I, M |

**Scelte della fase 7 (utente, 29/11)**: I con un ragazzo nuovo (youngster)
apribile appena si entra nella pensione, **Tappo a 1, 3, 5, 7 uova** e
Ovalcromamuleto a 10; M con un custode nuovo nell'ingresso del Safari dopo la
medaglia di Fucsiapoli, **Beldum** (spiaggia), **Castform** (boscaglia),
**Bagon** (caverna) e **Absol** (montagna), un Tappo d'Oro; l'**Exp Charm resta
fuori**. Verifiche e trappole: `docs/claude/side-quests-history.md`.

**Handoff per la fase 8 (Sonnet 5.5): L Censimento DexNav**

- **Punto aperto per la fase 12** (utente, 29/11): la battuta "non ancora" di I
  comincia con "Let me see... Hmm, good!" anche a 0 uova; non piace, per ora
  resta così. Da rivedere nella revisione finale (thread sulla PR #94).

- **Scelte dell'utente (29/11)**: NPC nuovo, l'"uomo sul campo" di Elm,
  **all'aperto a Borgo Foglianova vicino al Percorso 29** (non nel laboratorio);
  18 percorsi senza ordine (sottomissioni FUNC, come M); completo = tutte le
  specie di erba e acqua di giorno e di notte **catturate nel Pokédex**
  (retroattivo); premio da ritirare dall'NPC.
- **La chiamata** (fattibile, verificato sul codice 29/11): il gioco ha già le
  chiamate scriptate (`setspeaker` + `pokenavcall`, es.
  `GoldenrodCity_Elm_Togepi_Call`), e il Pokégear c'è da inizio partita
  (`FLAG_HAS_MATCH_CALL`, casa del giocatore). In lotta non si può chiamare:
  la cattura (in `SideQuests_OnCatch`) segna "percorso appena completato" in
  una var, e la chiamata parte **al passo successivo in campo**, nello stesso
  punto di `ShouldEggHatch` in `field_control_avatar.c` (vale anche per il
  lancio OW). **Una chiamata elenca tutti i percorsi completati da quella
  cattura** (utente 29/11): basta salvare la **specie** catturata (una var);
  al passo i percorsi appena completati sono quelli che contengono quella
  specie e ora sono completi (prima non potevano esserlo, la specie mancava),
  messi in fila nel testo ("Percorso 30 e Percorso 31"). Due specie nuove
  catturate col lancio senza fare un passo: la prima chiamata si perde, ma il
  premio no (dipende dal Pokédex) e il libro mostra "Done" e "premio in
  attesa"; la chiamata è solo un avviso.
- **Specie per percorso**: lette a runtime da `gWildMonHeaders` (tutte le fasce
  orarie, `landMonsInfo` e `waterMonsInfo`, come `src/dexnav.c` ~1969-2030),
  non scritte a mano; nel cancello il confronto col DexNav su 3 percorsi.
- **Stato**: 18 bit "premio ritirato" non stanno in una var da 16:
  `VAR_SQ_DEXNAV_CENSUS` (16) + 2 flag di 0x4A2-0x4A7 (come G); id libro **15**
  (`QUEST_COUNT` 15 → 16, seguono le due missioni di prova `QUEST_TEST_*`).
- Prima del codice i dialoghi (D1) e la proposta dei premi di step (Exp Candy
  per percorso, Tappo in almeno uno, alla fine l'Eviolite).
- **Spazio**: ROM 95,21%; quest book 15 missioni su 48; SaveBlock3 104 su 116
  byte; flag liberi 0x4A2-0x4A7 (nessuno usato da I e M).
- Ricetta della ROM di prova (a mano, `emulator.md` e il diario): in
  `StartNewGameSceneHns()` salta al `CB2_NewGame`, in `CB2_NewGame` imposta
  `challengeSettings.tx_Challenges_OneTypeChallenge = 31`, flag e `SetWarpDestination`
  + `WarpIntoMap()`, e in `OverworldBasic` i trucchi su L/R (non con A: apre il
  dialogo). `DoWarp()` serve per spostarsi a gioco avviato.

### 5.7 Aggiunta dell'utente (29/11): punti esclamativi sugli NPC

Da fare nell'**ultima fase**, a missioni implementate. Ogni NPC che fa partire
una missione ha un **punto esclamativo rosso fisso** sopra la testa, che sparisce
quando la missione è accettata; a missione completata (premio da ritirare) ne
resta uno **blu fisso**, che sparisce a missione chiusa del tutto. Per ogni NPC
che avvia una missione di questo piano (Camper, studentessa, vecchia della
Villa, cintura nera, Oak, Elm, aiutante, Kurt, scienziato, ecc.). Da decidere
in fase: sprite nuovo o riuso del `Common_Movement_ExclamationMark`, dove si
disegna sopra un OWE, e il costo in VRAM (10 tile libere nel Safari).

### 5.8 K ricostruita: fantallenatori (29/11, utente), fasi 9-10

**Solo a piano**: le rivincite al telefono restano **inutilizzate** (`VAR_SQ_REMATCHES`
è passata a M). La missione si rifà da zero:

- **Idea**: in ogni percorso con allenatori c'è un **fantallenatore** (mai in
  grotta, anche in acqua; **maschio** se il numero del percorso è pari,
  **femmina** se dispari) che dà un **oggetto competitivo** solo se si sono
  battuti **tutti** gli allenatori di quel percorso. Ogni percorso è una
  **fase della sfida** nel libro. Si apre al **primo percorso con allenatori**
  (l'utente aveva detto anche "dopo la medaglia di Surge": da scegliere). A
  percorso completo il fantallenatore ha il **punto esclamativo blu** (§5.7) e,
  parlandogli, si complimenta e dà l'oggetto.

**Quanto è complessa davvero (verificato sul codice, 29/11, review di #94)**:
meno di quanto scritto in fase 7. Nessuna parte è difficile; il costo è il
numero di mappe.

- **Percorsi e allenatori** (contati dagli oggetti con `trainer_type` nei
  `map.json` `Route*_hns` e dal `trainerbattle` del loro script): **39 mappe,
  176 allenatori**, ma `Route26North_hns` usa gli script del Percorso 26, quindi
  **38 percorsi** (1, 3, 4, 6, 8-15, 17-21, 25-27, 30-47; da 1 a 10
  allenatori ciascuno). Casi da sapere: tre allenatori solo di notte
  (`FLAG_NIGHT_POKEMON`: Keith al 34, Dirk al 35, Jamie al 39), Joey al 30
  nascosto finché `FLAG_HIDE_ROUTE_30_NPCS`; percorsi solo d'acqua o quasi
  (19: 4/4 nuotatori, 20: 3/3, 21: 2/3, 40: 4/4, 41: 10/10).
- **"Battuto"** = `HasTrainerBeenFought(id)` (`src/battle_setup.c`, flag
  `TRAINER_FLAGS_START + id`): nessun contatore nuovo. Serve solo la tabella
  percorso → id degli allenatori, **generata** da uno script Python che legge
  `map.json` + `scripts.inc` (non scritta a mano), con il controllo che ogni
  allenatore abbia un id. Le rivincite non contano (il flag è dell'id base).
- **Stato salvato**: solo "premio ritirato", un bit per percorso. **Ci sta nei
  flag**: 0x4A8-0x4FF sono 88 flag liberi (`flags_hns.h`, "reserved for future
  expansion"); 38 servono. Come per 0x498, non sono garantiti a zero nei
  salvataggi vecchi: **passo di migrazione** (`saveVersion < N`) che li azzera e
  prova col `.srm` dell'utente. Era sbagliata la nota di fase 7 su SaveBlock3:
  non serve.
- **Libro**: una missione con **38 sottomissioni FUNC** (una per percorso);
  `numSubquests` è `u8` e le righe del libro si allocano sul massimo
  (`GetMaxRows`, `src/quest_book.c`), già oltre le 18 di G. Nessuno slot proprio.
- **Script**: **uno solo** per tutti i fantallenatori, con uno special che
  ricava il percorso dalla mappa corrente: ogni mappa riceve solo un oggetto con
  quello script (sprite `COOLTRAINER_M/F_HNS` per pari/dispari; sui percorsi
  d'acqua da decidere: un nuotatore o un isolotto).
- **Il vero costo**: 38 `map.json` da toccare, ognuno con una casella libera
  che non blocchi un passaggio, guardata in emulatore; la VRAM dei percorsi con
  molti OWE (41) da controllare; lo specchietto dei 38 premi con l'utente (oggi
  non ottenibili: Choice Band, Assault Vest, Eviolite, Rocky Helmet, Weakness
  Policy, Heavy-Duty Boots; poi ripetizioni o altri oggetti competitivi).

**Alternativa proposta dall'utente (29/11), da decidere a inizio fase 9**:
nessun NPC per percorso; **la stessa chiamata di L** ("hai battuto tutti gli
allenatori del Percorso X, vieni a ritirare la ricompensa") e **un solo NPC**
che consegna i premi. Toglie il costo vero di K (38 mappe, caselle libere,
VRAM): restano il generatore della tabella, i 38 flag "premio ritirato" con la
migrazione e il libro, cioè una fase sola. La chiamata parte alla fine della
lotta che batte l'ultimo allenatore del percorso, al passo successivo in campo.
Il punto esclamativo blu (§5.7) va allora sull'NPC unico.

**Divisione** (decisa dall'utente il 29/11: prima della documentazione e della revisione finale, che diventano 11 e 12):

| # | Fase | Modello | Cancello |
| --- | --- | --- | --- |
| 9 | **K, motore**: generatore della tabella percorso → allenatori, 38 flag da 0x4A8 con passo di migrazione, special e script unico, voce del libro con 38 sottomissioni, fantallenatori su **3 percorsi pilota** (30, 32, 41) | **Opus 5.5** | build verde; il `.srm` dell'utente carica e i 38 flag leggono 0; sul 30: un allenatore non battuto → niente premio, tutti battuti → premio una volta; libro coerente. **Serve il `.srm`** |
| 10 | **K, gli altri 35 percorsi** e i premi definitivi | **Sonnet 5.5** | build verde; ogni fantallenatore visto in emulatore (screenshot), nessun passaggio bloccato, VRAM ok sul 41; ROM sotto il 98% |

## 6. Scartato, e perché

- **Sciame (proposta 10)**: in HnS non ci sono sciami (§3); andrebbero
  costruiti da zero. Si rivede se arrivano.
- **Giardino di Bill** (`new_quests.md` §1): non scelto per questo piano
  (mappa nuova, lotte di livello 80). Resta in `new_quests.md`.
- **Pietra Splendore per Espeon**: non fa evolvere Eevee in questo repo (D6).
- **ID a 6 cifre**: il riassunto ne mostra 5 (D7); un'altra base numerica
  non aiuta, perché la cifra stampata è sempre il decimale dei 16 bit bassi.
- **Lettere Unown legate ai puzzle**: più lavoro sugli incontri (lotta e OW),
  per un risultato che lo step a numero dà già (D4).
- **Critica per tutti**: cambierebbe il gioco a chi non fa la missione (D3).
