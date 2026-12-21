# Piano: missioni secondarie (13 missioni del quest book)

**Stato (12/12): chiuso.** Tutte le fasi fatte (10 e 11 insieme, §5.11); gli ultimi punti aperti di K provati in emulatore il 12/12 (§5.11, "Chiusura").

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
| K | ~~Rivincite al telefono~~ → **The strongest of all** (Ace Trainers, §5.8, §5.10) | Ace Trainer Cody a Cherrygrove e la collega Cara a Vermilion, che ti chiamano | battere tutti gli allenatori di un percorso (38) | un oggetto competitivo per percorso |
| L | **Censimento DexNav** (14) | "uomo sul campo" di Elm, nuovo, all'aperto a Borgo Foglianova vicino al Percorso 29 | 18 percorsi di Johto (29-46) **senza ordine**: tutte le specie del DexNav del percorso catturate (D9) | Exp Candy per percorso, alla fine **Eviolite** |
| M | **Il custode del Safari** (15) | Zona Safari, Fucsiapoli | una specie per area: Beldum, Castform, Bagon, Absol (fase 7) | **Tappo d'Oro** (29/11; l'Assault Vest passa ai premi di K) |
| N | **Alpha Hunter** (piano `overworld-catch`, fase 14) | campeggiatore, Violapoli | alfa catturati: 1/5/10/30 (anche prima di parlargli) | 10 Ultra Ball, Tappo d'Oro, 2 Pepite Grandi, **Master Ball** |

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
| D8 | **(superata dal piano `ev-editor`, D6: con PLAYER IVs attivo il Tizio non rifiuta più, offre l'editor solo EV)** **Allenamento Hyper solo con PLAYER IVs normali** (`tx_Challenges_MaxPartyIVs == 0`, `include/global.h:316`; 1 = tutti 31, 2 = 30-31, `src/pokemon.c:3277`). L'opzione è `LOCK_FREE` (`src/challenge_menu.c:218`): la condizione si legge **ogni volta** (missione bloccata e NPC che rifiuta se l'opzione è diversa da 0), non una volta sola. |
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
Spaccaroccia; le specie "nascoste" del DexNav escluse, utente 29/11).

**Quest book**: `struct QuestInfo` in `include/quest_log.h`. Fonti VAR, FUNC,
OWN; id in coda, mai in mezzo (`include/constants/quests.h`).

## 4. Spazio (29/11, fine fase 6)

- ROM 95,21% (avviso al 98%; fine fase 7), 95,23% a fine fase 8, 95,25% a
  fine fase 9 e 11.
- Quest book: 17 missioni su 48; slot propri 0 su 16; sottomissioni proprie 0
  su 32 (E, M, L e K usano sottomissioni FUNC; K ne ha 38, il massimo).
- SaveBlock3: 104 byte su 116. Flag 0x498-0x4CE usati, 0x4CF-0x4FF liberi e
  azzerati dal passo 17; var libere 0x40C6, 0x40B4.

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
| 9 | **K Fantallenatori**: Ace Trainer a Cherrygrove, chiamata, 38 percorsi, flag con migrazione, premi (§5.8) | **Opus 5.5** | build verde; il `.srm` dell'utente carica e i flag nuovi leggono 0; tabella percorso → allenatori generata e controllata; battuto l'ultimo allenatore di un percorso → chiamata con quel percorso, libro aggiornato, premio una volta; un percorso con un allenatore non battuto non chiama. **Serve il `.srm`** |
| 10 | **Documentazione**: CHANGELOG, `quest_book.md` (missioni e id), `README`, `SOULGOLD_PORT_REPORT.md` se serve, CLAUDE.md §7 solo se nasce una regola nuova | **Haiku 5.5** | ogni affermazione della regola controllata sul codice; `/doc-sync` pulito |
| 11 | **Revisione finale**: `/code-review` medio sul diff delle fasi 1-10, punti aperti provati in emulatore, ROM consegnata, **punti esclamativi sugli NPC (§5.7)** | **Opus 5.5** | build e CI verdi, ROM sotto il 98%; tutte le 13 missioni (K compresa) aperte nel quest book in tutti e due i temi. **Serve il `.srm`** |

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
| 8 (29/11) | L Censimento DexNav (Al, a Borgo Foglianova): 18 percorsi, chiamate, Pokégear, starter finale | `quest_book.md` §L, §5.9 |
| 9 (30/11) | K The strongest of all (Cody a Cherrygrove, Cara a Vermilion): 38 percorsi, tabella generata, chiamata dopo la lotta, `SAVE_VERSION 17` | `quest_book.md` §K, §5.10 |
| 10-11 (30/11) | Documentazione; punti esclamativi sugli NPC; revisione finale e punti aperti | `quest_book.md` "Punti esclamativi", §5.11 |

**Scelte della fase 7 (utente, 29/11)**: I con un ragazzo nuovo (youngster)
apribile appena si entra nella pensione, **Tappo a 1, 3, 5, 7 uova** e
Ovalcromamuleto a 10; M con un custode nuovo nell'ingresso del Safari dopo la
medaglia di Fucsiapoli, **Beldum** (spiaggia), **Castform** (boscaglia),
**Bagon** (caverna) e **Absol** (montagna), un Tappo d'Oro; l'**Exp Charm resta
fuori**. Verifiche e trappole: `docs/claude/side-quests-history.md`.

**Handoff per la fase 8 (Sonnet 5.5): L Censimento DexNav**

- **Punto aperto per la fase 11** (utente, 29/11): la battuta "non ancora" di I
  comincia con "Let me see... Hmm, good!" anche a 0 uova; non piace, per ora
  resta così. Da rivedere nella revisione finale (thread sulla PR #94).

- **Scelte dell'utente (29/11)**: NPC nuovo, l'"uomo sul campo" di Elm,
  **all'aperto a Borgo Foglianova vicino al Percorso 29** (non nel laboratorio),
  che **cammina liberamente** (`MOVEMENT_TYPE_WANDER_AROUND`); ci parli,
  accetti e **registri il suo numero**: solo da lì chiama;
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
- **Registrare il numero**: il gioco ha la lista dei contatti del Pokégear
  (`src/pokenav_match_call_data.c`, blocco `#if IS_HNS`: voci con un flag
  `FLAG_ENABLE_*_MATCH_CALL` e i testi da chiamata). Il minimo è un flag e il
  messaggio "Registered ... in the POKéGEAR"; **deciso (utente 29/11): anche
  nella lista**, per chiamarlo da lì (una voce in più in quella tabella). Lo
  stesso per il fantallenatore di K (fase 9).
- **Quando lo chiami tu** (utente 29/11), due risposte secondo lo stato: premi
  da ritirare → "Hai dei premi da ritirare! Vieni qua a <luogo>. Ti aspetto!";
  nessun premio → "Non hai ancora catturato abbastanza Pokémon! Dacci dentro!
  Io ti aspetto qua!" (K: "sconfitto abbastanza allenatori"). Testi da
  rifinire nei dialoghi della fase (D1).
- **Specie per percorso**: lette a runtime da `gWildMonHeaders` (tutte le fasce
  orarie, `landMonsInfo` e `waterMonsInfo`, come `src/dexnav.c` ~1969-2030;
  le specie **nascoste** del DexNav **escluse**, utente 29/11),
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

### 5.8 K ricostruita: fantallenatori (29/11, utente), fase 9

Le rivincite al telefono restano **inutilizzate** (`VAR_SQ_REMATCHES` è passata
a M). **Deciso con l'utente (29/11)**:

- **Un solo NPC fisso**, un **fantallenatore a Cherrygrove** (poi due Ace
  Trainer, §5.10), che **cammina liberamente** nella mappa
  (`MOVEMENT_TYPE_WANDER_AROUND`). Ci parli, accetti la sfida e **registri il
  suo numero**. Da lì, quando batti **l'ultimo allenatore di un percorso**, ti
  **chiama** con l'elenco dei percorsi completati da quella lotta (di solito
  uno) e il libro si aggiorna; il premio, un **oggetto competitivo** per
  percorso, si ritira da lui (più premi insieme). Punto esclamativo blu (§5.7)
  su di lui quando c'è un premio da ritirare.
- Niente NPC per percorso: era il costo vero (38 mappe, caselle libere, VRAM).
- Sblocco: da decidere nei dialoghi della fase (il Percorso 30, il primo con
  allenatori, parte proprio da Cherrygrove).

**Fatti verificati sul codice (29/11, review di #94)**:

- **Percorsi e allenatori** (contati dagli oggetti con `trainer_type` nei
  `map.json` `Route*_hns` e dal `trainerbattle` del loro script): **39 mappe,
  176 allenatori**, ma `Route26North_hns` usa gli script del Percorso 26, quindi
  **38 percorsi** (1, 3, 4, 6, 8-15, 17-21, 25-27, 30-47; da 1 a 10
  allenatori ciascuno). Casi da sapere: tre allenatori solo di notte
  (`FLAG_NIGHT_POKEMON`: Keith al 34, Dirk al 35, Jamie al 39), Joey al 30
  nascosto finché `FLAG_HIDE_ROUTE_30_NPCS`; percorsi solo d'acqua o quasi
  (19, 20, 21, 40, 41: nuotatori).
- **"Battuto"** = `HasTrainerBeenFought(id)` (`src/battle_setup.c`, flag
  `TRAINER_FLAGS_START + id`): nessun contatore nuovo. Serve la tabella
  percorso → id degli allenatori, **generata** da uno script Python che legge
  `map.json` + `scripts.inc` (non scritta a mano), con il controllo che ogni
  allenatore abbia un id. Le rivincite non contano (il flag è dell'id base).
- **La chiamata**: come L (handoff della fase 8, §5): la lotta che batte un
  allenatore segna il suo id; al passo successivo in campo i percorsi appena
  completati sono quelli che contengono quell'id e ora sono tutti battuti.
- **Stato salvato**: "premio ritirato", un bit per percorso, **nei flag
  0x4A8-0x4FF** (88 liberi, `flags_hns.h`; ne servono 38) più accettata e
  numero registrato. Non garantiti a zero nei salvataggi vecchi: **passo di
  migrazione** (`saveVersion < N`) che li azzera, provato col `.srm`.
- **Libro**: una missione con **38 sottomissioni FUNC** (una per percorso);
  `numSubquests` è `u8` e le righe del libro si allocano sul massimo
  (`GetMaxRows`, `src/quest_book.c`).
- **Premi**: specchietto da fare con l'utente (oggi non ottenibili: Choice
  Band, Assault Vest, Eviolite, Rocky Helmet, Weakness Policy, Heavy-Duty
  Boots; poi ripetizioni o altri oggetti competitivi: Air Balloon, Avanzi,
  Tappi).

### 5.9 Fase 8, com'è stata fatta (29/11)

**Decisioni dell'utente (29/11)**, che sostituiscono la bozza di D10 per L:

- **Premi di step**: per ogni percorso (indice 0-17 = percorso − 29) un
  **Exp Candy** di taglia `indice / 4` (XS, S, M, L, XL: 4+4+4+4+2 percorsi) e
  un **Tappo Bottiglia**; ogni 6 premi ritirati anche un **Tappo d'Oro**.
- **Premio finale**: **non più l'Eviolite**: il **terzo starter di Elm** (quello
  che Silver non ha preso, Lv 5, IV e natura casuali, può essere cromatico), la
  sua Ball sparisce dal laboratorio, più un **Tappo d'Oro** (in tutto 4).
  L'Eviolite resta tra gli oggetti non ottenibili.
- Si apre con il Pokédex (e `LABSTATE` ≥ 6, come F). Conta la specie catturata
  come il DexNav; nessun caso speciale. Testi del libro scritti dalla sessione.
- **Al** = "Elm's aide Al", nel Pokégear come `ELM'S AIDE / AL`. Dialoghi
  dell'utente (tradotti qui); mie le righe "dopo", "borsa piena finale", "niente
  posto" e i testi delle chiamate.

**Cosa è stato fatto** (dettagli e trappole in `quest_book.md` §L):

- `src/side_quests.c`: blocco "L: DexNav Census"; costanti in
  `constants/side_quests.h`; `QUEST_DEXNAV_CENSUS` = 15 (`QUEST_COUNT` 16, le
  due `QUEST_TEST_*` slittano a 16-17).
- Specie lette a runtime da `gWildMonHeaders` (tutte le fasce, erba e acqua).
- **Chiamata** al passo successivo a una cattura che è una **nuova voce di
  Pokédex** (`SideQuestCatch.newDexEntry`), con l'elenco dei percorsi finiti
  ("Route 30, Route 31 and Route 44"; oltre tre, "4 routes"). Nessuna chiamata
  per evoluzioni/scambi (il premio e il libro però sì).
- Pokégear: voce `MC_HEADER_CENSUS_AIDE` con due messaggi (premi in attesa o no).
- Ritiro "tutto o niente" (`AddBagItem` + `RemoveBagItem` di prova).
- Flag 0x4A2-0x4A6 (accettata, premio 16, premio 17, finale, "premi in attesa");
  var `VAR_SQ_DEXNAV_CENSUS` e `VAR_SQ_DEXNAV_CALL` (0x40C9). **Nessuna
  migrazione**: una chiamata con una var sporca esce muta (nessun percorso).

**Verifica (ROM di prova usa-e-getta, nuova partita senza `.srm`)**:

- Elenco delle specie del runtime = `wild_encounters.json` (erba+acqua, tutte le
  fasce) su **tutti i 18 percorsi** (da 3 a 12 specie, 0 differenze).
- DexNav in emulatore sul **Percorso 29**: di notte 2/2 (Hoothoot, Rattata), di
  giorno (ora finta) 5/5 (Pidgey, Sentret, Hoppip, Rattata, Hoothoot): l'unione
  è la lista del censimento. Gli altri due percorsi previsti **non** si sono
  potuti controllare a schermo (il teletrasporto della prova finiva in mappe
  sbagliate); per loro vale il confronto con i dati.
- Casi che falliscono senza la modifica: cattura **non** nuova → nessuna
  chiamata; cattura di una specie di un percorso ancora incompleto → nessuna
  chiamata; borsa piena → "bag is full", **nulla** dato e niente segnato
  (la prova con la borsa "piena" di oggetti già presenti li impilava: serve la
  tasca piena senza l'oggetto).
- Ritiro di 17 percorsi insieme: Tappo ×18 e d'Oro ×4 (3 + finale), candy
  4/4/4/4/2; libro 18/18 e "Done"; starter Totodile (con Chikorita scelto),
  poi la battuta "dopo". Pokégear: voce in lista, entrambi i messaggi.
- **Nome del giocatore vuoto** nella prova: i `{PLAYER}` mostrano glifi
  spazzatura, è la prova, non il gioco.

**Review di #96 (29/11, Opus 5.5)**: corretti testo del Pokégear a tre righe,
controllo dello spazio sugli oggetti **randomizzati** (`RandomizeFoundItem`,
deterministico), chiamata a vuoto che rubava il passo, confronto per numero di
Pokédex, "ecco il premio" prima di "borsa piena". **Randomizer dei selvatici,
opzione A dell'utente**: con MAP BASED la lista usa `RandomizeWildEncounter`
per slot (ROM di prova: 4 incontri veri sul Percorso 29 = la lista); senza MAP
BASED `CENSUS_STATE_RANDOM`, Al spiega e la missione non parte (riga mia).

**Handoff per la fase 9 (Opus 5.5): K Fantallenatori**

- **Riuso**: la macchina delle chiamate di L è la stessa che serve a K. Una
  cattura/battaglia segna un dato in una var; al passo (`field_control_avatar.c`,
  accanto a `Census_ShouldCall`) parte una chiamata con elenco di percorsi;
  voce Pokégear = una riga in `sMatchCallHeaders` (enum in `pokenav.h`) con il
  flag di "premi in attesa" ricalcolato in `MatchCall_GetMessage_NPC`.
  Il "ritira tutto o niente" è `DoesBagTakeAll` (in `side_quests.c`).
- **Visibilità dell'NPC**: oggetto con `FLAG_TEMP_n` impostato da
  `OnTransition` (come Al); nessun flag salvato.
- **Flag liberi**: 0x4A7, poi 0x4A8-0x4FF (§5.8: ne servono 38 + accettata);
  vars libere verificate: 0x40CA, 0x40C6, 0x40B4 (`vars_hns.h`). Per K il
  piano chiede una migrazione `saveVersion < N` sui flag 0x4A8+ (**serve il
  `.srm`**): L non ne ha avuto bisogno.
- **ROM** 95,23%; quest book 16 missioni su 48 (K sarà la 17ª: id 16, prima
  delle `QUEST_TEST_*`); righe del libro = massimo delle sottomissioni (38).
- **Trappola dei test**: nella prova senza `.srm` `challengeSettings` va a
  `OneTypeChallenge = 31`; un NPC che vaga non si aggancia (per i testi, build
  con `MOVEMENT_TYPE_FACE_DOWN`); Select nel campo mostra il messaggio "registra
  un oggetto" (chiuderlo con B prima di camminare); `DisableWildEncounters`
  non basta dopo un `DoWarp`.
- Punto aperto per la fase 11: vedi sopra (battuta "non ancora" di I); in più,
  **evoluzioni e scambi non fanno partire la chiamata di L** (solo catture).

### 5.10 Fase 9, com'è stata fatta (30/11)

**Decisioni dell'utente (30/11)**: Ace Trainer, nome della missione **"The
strongest of all"**; **due NPC** (dialogo 1: "da me o dalla mia collega"), lui a
Cherrygrove, lei a **Vermilion**, stessa missione e stessi premi; visibile col
Pokégear; **retroattiva**; ritiro un percorso alla volta; premi come proposti
(29 oggetti non ottenibili + 9 doppioni, Tappo ogni 5 premi, Tappo d'Oro con
l'ultimo). Dialoghi dell'utente tradotti; miei "1 allenatore", "dopo",
chiamata e Pokégear (CODY).

**Cosa è stato fatto** (trappole in `quest_book.md` §K):

- Tabella percorso → allenatori **generata** (`tools/gen_ace_trainer_routes.py`
  → `src/data/ace_trainer_routes.h`, controllo `--check` in CI): 38 percorsi,
  176 oggetti, **171 id** (Jake e Joyce del 26 Nord contati nel 26; Ann & Anne,
  Thom & Kae, Duff & Eda un id per coppia). Lo script si ferma se un oggetto
  allenatore non ha id.
- `src/side_quests.c` blocco "K: Ace Trainers"; `QUEST_ACE_TRAINERS` = 16
  (`QUEST_COUNT` 17); voce Pokégear `MC_HEADER_ACE_TRAINER`; script condiviso in
  `CherrygroveCity_hns/scripts.inc`; Cody (52,10) e Cara (34,18) vagano.
- Flag 0x4A7 accettata, 0x4A8 "premi in attesa", 0x4A9-0x4CE premi; var
  0x40CA chiamata. **`SAVE_VERSION 17`**: azzera 0x4A7-0x4FF e la var.

**Verifica** (diario in `docs/claude/side-quests-history.md` §9):

- `.srm` dell'utente (era a versione 8): carica, salvato è a **17**, flag e
  var a 0. Caso che fallisce senza il passo: stesso file portato a 16 con
  0x4A7-0x4FF e la var a 1 → dopo carica e salva tutto a 0.
- ROM di prova (Script 7 = parlare all'Ace Trainer, Script 8 = lotte vere
  `trainerbattle_no_intro` con Jenn e Brent): accettata, ritirati gli 11
  percorsi già completi nell'ordine giusto (30...47), Tappo al 5° e al 10°;
  "109 TRAINERS left" (171 − 62 battuti, conto a mano dal `.sav`).
- **Jenn** (Percorso 34, ne restano altri due): nessuna chiamata ai passi
  dopo. **Brent** (ultimo del 43): chiamata al primo passo, "Route 43"; libro
  12/38, missione "Reward" con il testo giusto; Pokégear: CODY in rubrica,
  messaggio "prizes to collect"; ritiro della Protective Pads **una volta**,
  poi "107 TRAINERS left". Flag sul `.sav` = indici attesi.
- Non provati: borsa piena (stessa `DoesBagTakeAll` di L, provata in fase 8),
  dialogo con Cara sull'oggetto (vaga, non si aggancia: lo script è quello di
  Cody; la vedo a Vermilion), NPC nascosto senza Pokégear, l'ultimo premio col
  Tappo d'Oro.

**Review di #97 (30/11, `/pr-review`)**: una bloccante e quattro
opzionali. Corrette: la chiamata si **accoda** (una lotta col primo passo
dopo l'altra la cancellava; provato: Brent e Jamie di fila senza passi →
"Route 43 and Route 39"), premio segnato appena dato l'oggetto (prima dei
Tappi), visibilità di Cody col solo flag del Pokégear (lo special sporcava le
var all'ingresso in città), commenti dei flag liberi (0x4CF-0x4FF). Lasciata:
le tre liste di percorsi e premi allineate a mano.

**Vermilion nominata solo dopo la visita (utente, 30/11)**: chiamata, messaggio
del Pokégear (riga del luogo in `STR_VAR_3`, scritta da
`AceTrainers_RefreshDueFlag`) e passo "Reward" del libro (passo
`ACE_BOOK_REWARD_KANTO`, con Cara) leggono `FLAG_VISITED_VERMILION_CITY`.
Provato sul `.sav` dell'utente (Vermilion mai visitata): Brent → "Come to
CHERRYGROVE", Pokégear e libro uguali; teletrasporto a Vermilion, Jamie →
"CHERRYGROVE or VERMILION" in tutti e tre.

**Handoff per la fase 10 (Haiku 5.5): documentazione**

- CHANGELOG e README hanno già K (questa fase). Da fare: `quest_book.md`
  ricontrollata sul codice (è a 8,1 KB: sfoltire, non allungare), il port
  report se serve (K non è un port), `/doc-sync`.
- Punti aperti per la fase 11: i "non provati" qui sopra (l'ultimo premio si
  prova con i flag 0x4A9-0x4CD scritti sul `.sav` e un percorso completo);
  evoluzioni e scambi non chiamano per L; battuta "non ancora" di I.

### 5.11 Fasi 10 e 11, com'è stata fatta (30/11)

Fatte insieme su richiesta dell'utente, in una sessione Opus 5.5 (la 10 era
assegnata a Haiku).

**Punti esclamativi (§5.7)**, dettagli e trappole in `quest_book.md`:

- `src/side_quest_marks.c`: tabella NPC (mappa, `localId`) → segno, letto
  dallo stesso `*_GetState` dello script. Rosso = da accettare, blu = premio.
  C è blu con un Umbreon in squadra, J con un Lv 100 (è il premio pronto); F
  non ha nulla da accettare, Elm è solo blu.
- **Grafica (utente, 30/11)**: il fumetto "!" degli allenatori, fisso,
  **riempito di rosso o blu con il "!" bianco** (scelto fra due prove; la
  prima versione della sessione era un "!" senza fumetto, scartata).
  `quest_mark.png` ha la forma di `emotion_exclamation.png` e nero e bianco
  di `may.pal` 15 e 14; ~5 px sopra la testa.
- Stato riletto solo quando può cambiare (mappa nuova, ritorno da lotta o
  menu, fine di uno script, cattura, schiusa). VRAM: 4 tile per NPC.
- `localId` nominati in sei `map.json`.

**Revisione finale** (`/code-review` medio su `6d56acd3^..HEAD`): cinque
punti. Corretti: lettura dei segni che poteva ripetersi a ogni frame (il
frame si segna dopo la lettura), visibilità di Al senza lo special (18
percorsi a ogni ingresso, var sporcate), chiamate di L e K rimandate a fine
Safari/Gara (saltavano il passo del contatore). Lasciati: chiamata di L persa
con due catture senza passi (già accettato in §5, handoff fase 8), ritiro di L
segnato dopo i Tappi (`DoesBagTakeAll` controlla prima).

**Punti aperti delle fasi prima**:

- Battuta "non ancora" di I: tolto "Hmm, good!" ("Let me see..." e il
  conteggio). Confermato dall'utente (30/11).
- K: provato l'ultimo premio col Tappo d'Oro; borsa piena, Cara e Cody senza
  Pokégear provati il 12/12 (sotto, "Chiusura").
- Evoluzioni e scambi non fanno chiamare Al (il premio e il libro sì):
  lasciato così, scritto in `quest_book.md` §L.

**Documentazione (fase 10)**: CHANGELOG (punti esclamativi), README ("fifteen
side quests", erano "nine", e il segno), `quest_book.md` ricontrollata sul
codice (simboli citati tutti presenti, flag e var confrontati con
`flags_hns.h`) e riportata sotto gli 8 KB (8,1 → 7,99), diario in
`docs/claude/side-quests-history.md` §10-11. Port report: niente (non è un
port). CLAUDE.md §7: nessuna regola nuova.

**Verifica** (diario §10-11): segni su tutti i 14 NPC con il `.sav`
dell'utente, prima e dopo aver accettato tutto; rosso che sparisce
all'accettazione, blu che compare e sparisce col ritiro; quest book con le 13
missioni nei due temi; ultimo premio di K. ROM 95,25%.

**Chiusura (12/12, emulatore, ROM di `master` a271c6b4, partita nuova)**:
stato messo con flag scritti in RAM (stub GDB) e il menu debug.

- **Cody senza Pokégear**: a Ciliegiopoli con `FLAG_SYS_POKENAV_GET` (0x892) a
  0 nessun oggetto con la grafica di Cody (414) fra quelli attivi; acceso il
  flag e rientrati dal Centro, Cody c'è a (52,10) con il "!" rosso.
- **Borsa piena**: Wade battuto (0x5A8, unico allenatore del Percorso 31),
  tasca Strumenti riempita (debug *Fill Pocket Items*). Accettata la missione:
  dopo la registrazione il premio arretrato parte da solo e Cody dice "Oh, looks
  like your BAG is full. / Come back later, I'll be waiting right here!"; il
  flag del premio (0x4AC) resta a 0 e il segno diventa blu. Riparlato: stesso
  esito. Svuotata la borsa (*Clear Bag*): "Here's the prize for Route 31", Wide
  Lens, 0x4AC a 1, segno sparito, "You still have 170 TRAINERS left".
- **Cara** (Aranciopoli, (34,18), stesso script): Anthony battuto (0x602,
  Percorso 33): "!" blu, "Here's the prize for Route 33", Binding Band, 0x4AE a
  1, "169 TRAINERS left".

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
