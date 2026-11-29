# Piano: missioni secondarie (13 missioni del quest book)

**Stato (29/11): fasi 1-6 fatte; prossima: fase 7 (Sonnet 5.5).**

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
| K | **Rivincite al telefono** (13) | Pokégear / NPC da scegliere | vincere 10 rivincite | **Choice Band** |
| L | **Censimento DexNav** (14) | aiutante di Oak | 18 step, uno per percorso di Johto (29-46): catturare tutte le specie della mappa | Exp Candy per percorso, alla fine **Eviolite** |
| M | **Il custode del Safari** (15) | Zona Safari, Fucsiapoli | una specie rara per ognuna delle 4 aree | **Assault Vest** |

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
| D9 | **Censimento DexNav (L): tutti i percorsi di Johto**, 29-46, 18 step in ordine di numero. |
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
della mappa" va definito in fase (erba, acqua, pesca, Spaccaroccia; fasce orarie).

**Quest book**: `struct QuestInfo` in `include/quest_log.h`. Fonti VAR, FUNC,
OWN; id in coda, mai in mezzo (`include/constants/quests.h`).

## 4. Spazio (29/11, fine fase 6)

- ROM 95,20% (avviso al 98%).
- Quest book: 13 missioni su 48; slot propri 0 su 16; sottomissioni proprie 0
  su 32 (E usa sottomissioni FUNC; M ne avrà 4).
- SaveBlock3: 104 byte su 116. Var `VAR_SQ_*` riservate per I, K, L; flag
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
| 7 | **I pensione, K rivincite, M Safari** | **Sonnet 5.5** | build verde; I conta dall'accettazione; K: verificato che la rivincita alza il flag della colonna giusta, 10 vittorie; M: una specie per area, Safari Ball |
| 8 | **L Censimento DexNav** (D9) | **Sonnet 5.5** | build verde; lista delle specie per percorso generata dai dati degli incontri (non scritta a mano) e confrontata con il DexNav in emulatore su 3 percorsi; step che avanza solo a percorso completo |
| 9 | **Documentazione**: CHANGELOG, `quest_book.md` (missioni e id), `README`, `SOULGOLD_PORT_REPORT.md` se serve, CLAUDE.md §7 solo se nasce una regola nuova | **Haiku 5.5** | ogni affermazione della regola controllata sul codice; `/doc-sync` pulito |
| 10 | **Revisione finale**: `/code-review` medio sul diff delle fasi 1-9, punti aperti provati in emulatore, ROM consegnata, **punti esclamativi sugli NPC (§5.7)** | **Opus 5.5** | build e CI verdi, ROM sotto il 98%; tutte le 13 missioni aperte nel quest book in tutti e due i temi. **Serve il `.srm`** |

### 5.1-5.6 Fasi fatte (riassunto; diario in `docs/claude/side-quests-history.md`)

| Fase | Cosa | Dove sta il dettaglio |
| --- | --- | --- |
| 1 (28/11) | `SideQuests_OnCatch` in lotta e nel lancio; maschera Unown a SB3 +100, `SAVE_VERSION 16` (riempita da squadra e PC); 10 var `VAR_SQ_*` e 16 flag da 0x498 | `quest_book.md` "fondamenta"; `save-history.md` |
| 2 (28/11) | A Maestro del lancio (Camper, Percorso 36); critica solo col Cromamuleto Cattura | `quest_book.md` §A |
| 3 (28/11) | B ninja (fuori dalla palestra di Fucsiapoli), C Eevee (Villa, amicizia 200), J Hyper Training (fuori dal Dojo, non vende tappi) | `quest_book.md` §B, C, J |
| 4 (28/11) | D starter di Oak (3/5/7 sfide di Red's Path, OT OAK, ID 15196) | `quest_book.md` §D |
| 5 (29/11) | F Pokédex di Johto (Elm), G Collezionista di tipi (aiutante nuovo), montanaro dei Tappi a Via Vittoria | `quest_book.md` §F, G |
| 6 (29/11) | E Ball di Kurt (dopo il pozzo), H Rapporto Unown (scienziato del laboratorio, dopo la medaglia di Violapoli); review di #93: premio finale di H con la borsa piena | `quest_book.md` §E, H |

**Scelte della fase 6 ancora da approvare dall'utente**: la 3ª Ball di Kurt dà un
Tappo (lettura di "anche questi"); a 28 forme H dà Tappo d'Oro **e** Choice
Scarf (il Choice Scarf è il premio del piano §1).

**Handoff per la fase 7 (Sonnet 5.5): I pensione, K rivincite, M Safari**

- **Prima del codice, i dialoghi (D1)**: per ogni NPC situazione completa,
  condizione, sì/no. L'utente scrive solo le battute: step del libro, righe
  "non ancora" e "dopo" chiederle comunque, poi le scrive la sessione. Premi
  degli step da proporre (D10: almeno un Tappo in K e M; l'**Exp Charm** non ha
  fonte: chiedere se va in una di queste).
- **I**: `GAME_STAT_HATCHED_EGGS` (`include/constants/game_stat.h`, alzata in
  `src/field_control_avatar.c`) conta dall'inizio: alla risposta sì salvare la
  base in `VAR_SQ_DAY_CARE_BASE` e contare la differenza.
- **K**: rivincite in `gRematchTable` (`src/battle_setup.c`, sotto `#if IS_HNS`),
  id propri per ogni rivincita (`TRAINER_JOEY_2_HNS`...), script con
  `trainerbattle_rematch`. **Da verificare per primo** che la vittoria in
  rivincita alzi il flag dell'id della rivincita; contatore in `VAR_SQ_REMATCHES`.
- **M**: 4 aree `MAP_FUCHSIA_CITY_SAFARI_ZONE_{BEACH,BRUSH,CAVE,MOUNTAIN}_HNS`;
  lancio OW spento nel Safari, quindi lotta con le Safari Ball. Specie rare
  per area da scegliere dai dati degli incontri (non a mano). Da verificare
  che una cattura del Safari passi da `Cmd_givecaughtmon` (e quindi da
  `SideQuests_OnCatch`); la mappa si legge da `gSaveBlock1Ptr->location`.
  M è senza var: 4 sottomissioni (una per area), stato in flag.
- **Spazio**: flag liberi 0x4A2-0x4A7 (6 su 16); var di I e K già riservate e
  azzerate (passo 16); 13 missioni su 48; ROM 95,20%.
- **Prove senza `.srm`**: ricetta della ROM di prova (avvio in mappa,
  tasti con Select, lotte selvatiche, OWE davanti, borsa piena) in
  `docs/claude/emulator.md`, ultime due sezioni. Toolchain: in un container
  nuovo `apt-get update` e i pacchetti di `emulator.md`.
- **Lezione della review di #93**: un premio di due oggetti va dato con
  `giveitem` controllati uno per uno e il primo segnato appena dato;
  `checkitemspace` non vede l'oggetto randomizzato né due oggetti nella stessa
  tasca.

### 5.7 Aggiunta dell'utente (29/11): punti esclamativi sugli NPC

Da fare nell'**ultima fase**, a missioni implementate. Ogni NPC che fa partire
una missione ha un **punto esclamativo rosso fisso** sopra la testa, che sparisce
quando la missione è accettata; a missione completata (premio da ritirare) ne
resta uno **blu fisso**, che sparisce a missione chiusa del tutto. Per ogni NPC
che avvia una missione di questo piano (Camper, studentessa, vecchia della
Villa, cintura nera, Oak, Elm, aiutante, Kurt, scienziato, ecc.). Da decidere
in fase: sprite nuovo o riuso del `Common_Movement_ExclamationMark`, dove si
disegna sopra un OWE, e il costo in VRAM (10 tile libere nel Safari).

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
