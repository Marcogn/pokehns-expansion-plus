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

## 3. Fatti verificati (27/11)

**Premi che oggi non si ottengono** (cercati in `data/maps/*_hns/scripts.inc`,
`map.json` e `src/shop.c`): Shiny/Oval/Exp/Catching Charm, Choice Scarf/Band,
Focus Sash, Assault Vest, Eviolite, Rocky Helmet, Weakness Policy,
Heavy-Duty Boots, Exp Candy XL, Tappo Bottiglia e Tappo d'Oro, Dream Ball.
**Si comprano già** (non usarli come premio): Cerotto/Capsula Abilità (Mart di
Violapoli, `src/shop.c:1238`), Mente (negozio di fiori di Fiordoropoli), Ball
ghicocca (Kurt, `sKurtBallShopItems`, `src/shop.c:2600`).

**Effetti degli amuleti**: Shiny Charm `src/pokemon.c:3249` e
`src/scrcmd.c:2697`; Oval Charm `src/daycare.c`; Exp Charm
`src/battle_script_commands.c:12192`; Catching Charm solo dentro
`CriticalCapture` (D3).

**Cattura, due strade**: in lotta `Cmd_handleballthrow` / `Cmd_givecaughtmon`
(`src/battle_script_commands.c`); nel lancio `GiveCaughtMon`
(`src/overworld_catch.c:1134`). Un aggancio comune per le missioni (Ball usata,
specie, forma, "non notato", distanza, acqua) va chiamato da tutte e due.
"Non notato" = `!IsOWEAwareOfPlayer` (già usato per il ×2). La **distanza** del
lancio e il **livello** (acqua/terra, `GetThrowLevel`) vanno letti dal record
del lancio: da verificare nella fase 2 che ci siano già.

**Unown**: Rovine d'Alfa (`MAP_RUINS_OF_ALPH_B1F_HNS`, `_OUTSIDE_HNS` giorno e
notte) hanno `SPECIES_UNOWN` con `RANDOM_UNOWN_LETTER` (`src/wild_encounter.c:599`,
`src/wild_encounter_ow.c:639`): **tutte le 28 lettere, casuali, senza legame con i
puzzle**. Altre lettere fisse nelle stanze di Sinjoh. Il Pokédex le conta come
una specie: la maschera di D4 è l'unico modo di sapere quali lettere sono
state prese. `GetUnownSpeciesId(personality)` (`src/wild_encounter_ow.c:1608`).

**Sciami**: in HnS non c'è un sistema di sciami. C'è il motore di Smeraldo
degli "outbreak" (`SetUpMassOutbreakEncounter`, `src/wild_encounter.c:698`),
che nasce solo dagli show della TV (`src/tv.c:1578`); il Gyarados del Lago d'Ira
è un evento di storia.

**Rivincite**: esistono. Circa 40 allenatori in `gRematchTable` sotto
`#if IS_HNS` (`src/battle_setup.c`, da riga ~178), ognuno con id propri per ogni
rivincita (`TRAINER_JOEY_2_HNS`...); script con `trainerbattle_rematch`
(es. `data/maps/Route30_hns/scripts.inc:72`), telefonate in `src/match_call.c`.
Contare le vittorie = contare i flag di allenatore delle colonne 2-5: **da
verificare nella fase** che la vittoria in rivincita alzi il flag dell'id
della rivincita.

**Uova**: `GAME_STAT_HATCHED_EGGS` (`include/constants/game_stat.h:17`),
incrementata in `src/field_control_avatar.c:863`. Conta dall'inizio della
partita: la missione I la legge **rispetto a una base salvata all'accettazione**
(var), se no un salvataggio con molte schiuse la troverebbe già fatta.

**Hyper Training**: solo le macro (`asm/macros/event.inc:2332`, `2339`,
`CanHyperTrain`/`HyperTrain` in `src/script_pokemon_util.c:422`, `453`);
nessuna mappa le usa.

**Safari**: 4 aree con incontri, `MAP_FUCHSIA_CITY_SAFARI_ZONE_{BEACH,BRUSH,CAVE,MOUNTAIN}_HNS`.
Il lancio OW è spento nel Safari (P5 di `overworld-catch.md`): la M si fa in
lotta con le Safari Ball.

**Percorsi di Johto 29-46**: tutti hanno incontri in
`src/data/wild_encounters.json` (quasi tutti con intestazioni giorno e notte).
"Tutte le specie della mappa" va definito nella fase 8 (quali metodi: erba,
acqua, pesca, Spaccaroccia; tutte le fasce orarie).

**Red's Path** (per D): vittorie = flag di `TRAINER_REDS_PATH_<CAPO>_HNS`;
`IsChallengeWon` in `src/reds_path.c:136`.

**Quest book**: `struct QuestInfo` in `include/quest_log.h`. Fonti: VAR (il valore
della var è lo step), FUNC (funzione sullo stato del gioco, 0 bit), OWN (stato
nel salvataggio). Id in coda, mai in mezzo (`include/constants/quests.h`).

## 4. Spazio misurato

- **ROM**: questo container non ha il toolchain ARM (la build si ferma su
  `arm-none-eabi-gcc: command not found`). Ultima misura documentata:
  **95,13%** (fase 10-11 di `overworld-catch`,
  `docs/claude/overworld-catch-history.md:1289`), circa 1,6 MB sotto
  l'avviso del 98%. Testi e script di 13 missioni stanno nell'ordine delle
  decine di KB: la fase 1 rimisura.
- **Quest book** (`include/constants/quests.h`): 4 missioni su 48, 0 slot
  propri su 16, 0 sottomissioni proprie su 32. Questo piano porta a **17
  missioni**; sottomissioni proprie: E 7 + M 4 = **11**.
- **SaveBlock3**: 100 byte su 116, **16 liberi** (`.claude/rules/save.md`). La
  maschera degli Unown ne usa 4 (passo `SAVE_VERSION 16`, fatto in fase 1): ne restano 12.
- **Var**: servono circa 9 (contatori di A, B, I base, e "premi ritirati" di
  E, F, G, H, L, K). `include/constants/vars_hns.h` ha 44 righe `UNUSED`; sono
  ex var di Smeraldo: **la fase 1 deve dimostrare che sono a zero** nel `.srm`
  dell'utente prima di usarle. Flag: 411 `UNUSED` in `flags_hns.h`, stessa
  verifica.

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

### 5.1 Fase 1, com'è stata fatta (28/11)

- **Aggancio comune**: `SideQuests_OnCatch(const struct SideQuestCatch *)` in
  `src/side_quests.c`, chiamato da `Cmd_givecaughtmon` (dopo
  `GiveCapturedMonToPlayer`, se non `MON_CANT_GIVE`) e da `GiveCaughtMon` del
  lancio. Campi: specie, personality, Ball, `overworld`, `unnoticed`,
  `firstTurn`, `trainerMon`, `thrownFromLand`, `targetOnWater`, `distance`.
  Dettagli e trappole: `quest_book.md`, sezione "Missioni secondarie".
- **Lettere Unown**: `unownLettersCaught` a SB3 +100, `SAVE_VERSION 16`. Il
  passo azzera e **riempie la maschera con gli Unown che il giocatore ha in
  squadra e nel PC** (decisione di questa fase: chi è già stato alle Rovine
  non riparte da zero; chi ha liberato i suoi sì). Oggi la riempie solo
  l'aggancio; la H la legge con `SideQuests_CountUnownLetters`.
- **Var**: `VAR_SQ_THROW_MASTER` (A), `_NINJA` (B), `_OAK_STARTERS` (D),
  `_KURT_BALLS` (E), `_JOHTO_DEX` (F), `_TYPE_COLLECTOR` (G), `_UNOWN_REPORT`
  (H), `_DAY_CARE_BASE` (I), `_REMATCHES` (K), `_DEXNAV_CENSUS` (L): 0x40D8-0x40DA
  e 0x40DE-0x40E4. C, J, M non ne hanno: stato negli slot propri del quest
  book (16 liberi) o nei flag. **Flag**: 16 da 0x498 (`SIDE_QUEST_FLAGS_START`),
  senza nome. Tutti a zero nel `.sav` dell'utente e azzerati dal passo 16.
- **ROM**: 95,14% (95,13% prima; +800 byte).
- **Verificato** (ROM strumentata: contatore e ultimo record in EWRAM, e un
  trucco per una lotta con un Unown; dettagli in
  `docs/claude/save-history.md`): `.sav` dell'utente a versione 8 caricato,
  maschera `0x400000` (la W, calcolata offline dal PC), var e flag a 0;
  cattura in lotta al turno 1 → contatore 1, `firstTurn` 1, lettera I; al
  turno 2 (dopo un cambio) → 2, `firstTurn` 0, lettera A; lancio a vuoto →
  resta 2; lancio su un Girafarig a 2 caselle → 3, `overworld`, `unnoticed`,
  `thrownFromLand`, `distance` 2. Salvato, checksum buoni, ricaricato.
  Passo 16 da solo su una copia sporcata: tutto azzerato e maschera
  ricostruita.
- **Non provato**: cattura del TcloneR (`trainerMon`) e `targetOnWater` a 1.

**Handoff per la fase 2 (Opus 5.5)**

- I contatori di A vanno in `VAR_SQ_THROW_MASTER` (16 bit: 10 + 5 + 3 entrano
  in 4 + 3 + 2 bit; il resto per lo stato o il premio). Lo stato della
  missione: slot proprio del quest book (`QUEST_OWN_SLOT_COUNT` è 0, si
  aggiunge in coda) o la var.
- "Non notato" in lotta (D2, OVERWORLD CATCH spenta) è `firstTurn` più la
  Ball (Poké, Mega, Ultra): **non** c'è un bit "non notato" per le lotte.
- `targetOnWater` legge `owe->currentMetatileBehavior` all'impatto
  (`MetatileBehavior_IsSurfableWaterOrUnderwater`); `distance` è quella di
  `FindThrowTarget`, la casella del Pokémon al lancio, non dove cade. Provare
  in emulatore il lancio da riva a un Pokémon in acqua.
- La critica col Cromamuleto (D3): `CriticalCapture` è `static` in
  `battle_script_commands.c` e legge `B_CRITICAL_CAPTURE` (oggi FALSE): per
  il lancio OW va esposta o riscritta, e `ResolveImpact` deve mostrare una
  scossa sola.
- Il client RAM senza GDB è quello di `docs/claude/emulator.md` (fase 9 di
  overworld-catch); per leggere un `.sav` offline (slot attivo, checksum,
  squadra e box decifrati) gli offset giusti sono in
  `docs/claude/save-history.md`, sezione `SAVE_VERSION 16`.
- Indirizzi della ROM pulita di questa fase: `gSaveBlock1Ptr` 0x030041C8,
  `gSaveblock3` 0x02009244 (cambiano a ogni build: rileggerli con `nm`).

### 5.2 Fase 2, com'è stata fatta (28/11)

- **Decisioni dell'utente** (28/11): NPC = Camper (non c'è uno sprite da
  Ranger), sul Percorso 36 a (52,17); "a segno da 5 caselle" = **catture**;
  premi delle prove 10 Quick, 10 Ultra, 10 Dive Ball, poi il Cromamuleto;
  si conta **dall'accettazione**. Prova 3 cambiata in "in acqua, da riva o
  dal Surf": gli OWE d'acqua nascono solo in Surf e a riva spariscono in
  pochi secondi (trovato in emulatore).
- **Codice**: `ThrowMaster_*` in `src/side_quests.c` (contatori, stato,
  special), layout della var in `include/constants/side_quests.h`, voce
  `QUEST_THROW_MASTER` (4) nel libro (`QUEST_SOURCE_FUNC`, step 0 cattura
  accesa / 1 spenta / 2 premio), Camper e script in `Route36_hns`.
  Critica: `CriticalCapture` pubblica, tira solo con l'amuleto in HnS;
  `RollShakes` del lancio la usa. Trappole in `quest_book.md` (sezione A).
- **Testi** (D1): dialoghi dell'utente in italiano, tradotti e impaginati
  (pagine controllate in emulatore). Scelte dell'utente sui testi: numeri
  del piano (il suo promemoria li aveva scambiati); promemoria come domanda
  sì/no che, al sì, ripete i requisiti con i conteggi; a cattura OW spenta
  il Camper cambia solo la presentazione della prima prova ("al primo
  turno"), l'avviso sulle altre due resta al quest book; una riga dopo il
  Cromamuleto che spiega la critica. Testi del quest book: bozze di
  Claude, approvate dall'utente.
- **Verificato** (ROM strumentata: contatori della critica, ultimo record di
  `SideQuests_OnCatch`, trucchi per amuleto, Ball, var, OWE congelati e
  "notato" forzato; `.sav` dell'utente, EASY CATCH spento in RAM):
  - critica: senza amuleto 0 su 100 (la funzione esce prima del dado); con
    l'amuleto 2/5/11/8 su 50 a odds 30/100/200/254 (120 catturati: tetto
    42/256, attesi ~8). Nel lancio il dado si tira; una critica uscita su un
    Abra: Ball a terra 4 fotogrammi contro 7 di una cattura normale
    (88 contro 152 frame calcolati). **Con EASY CATCH** (acceso nel `.sav`
    dell'utente) mai critica, come la Master Ball;
  - lancio: non notato a 5 caselle → prove 1 e 2; a 1-2 caselle → solo la
    1; notato (flag forzato) → nessuna; dal Surf su un Psyduck in acqua →
    prova 3;
  - lotta: cattura accesa, Poké Ball al turno 1 → non conta; cattura spenta,
    Quick Ball al turno 1 → no, Poké Ball al turno 2 → no, Ultra Ball al
    turno 1 → sì;
  - Camper: NO lascia la var a 0, SÌ la accetta; promemoria con i numeri;
    una prova fatta → 10 Quick Ball una volta sola, poi promemoria; tre
    fatte → Ultra, Dive, Cromamuleto in una conversazione, poi solo la
    battuta finale;
  - quest book: bloccata, attiva (accesa e spenta), premio (NEW), completata
    con le tre sottomissioni, tema scuro e chiaro.
- Provati dopo i testi: **borsa piena** (tasca delle Ball piena con un
  trucco, prova 3: "Too bad! The BAG is full...", var invariata, premio
  riproposto); **critica in lotta** su un Bellsprout (lampo bianco al
  lancio, una oscillazione, "Gotcha!"); **amuleto già in borsa**: il Camper
  non lo ridà e segna la missione finita (decisione dell'utente). Il "¡"
  segnalato nel messaggio delle Quick Ball era la "i" di "in the POKé
  BALLS POCKET" fotografata a metà scrittura.
- **Revisione di #89**: Camper spostato in fondo agli oggetti del Percorso 36
  (gli script dei salvataggi fatti lì vanno per indice, `field.md`); fasce
  della critica sul totale della lista ottenibile di HnS (482) invece che su
  Johto (283), su indicazione dell'utente: la fascia massima arriva a 445
  catturati, non a 262. Con 120 catturati la fascia non cambia (la 2).
- ROM: 95,14%.

**Handoff per la fase 3 (Sonnet 5.5)**

- Il cacciatore di OWE per le prove (OWE congelati al volo, "notato" forzato,
  passo lento che non fa rumore) è descritto in `docs/claude/emulator.md`,
  ultima sezione. Il `.sav` dell'utente ha **EASY CATCH acceso** (SB3 +0x2F
  bit 3): ogni prova che dipende dalle probabilità di cattura va fatta
  spegnendolo in RAM.
- B (ninja) conta lotte iniziate toccando un selvatico che non ti ha
  notato: l'aggancio non è `SideQuests_OnCatch` (non è una cattura), va
  trovato dove la lotta con un OWE parte (`StartWildBattleWithOWE*`,
  `wild_encounter_ow.c`) leggendo `IsOWEAwareOfPlayer` prima che cambi.
- Telefonate del Pokégear a metà prova: rallentano gli script di prova
  (opzione `disableMatchCall` in `ChallengeSettings`).

### 5.3 Fase 3, com'è stata fatta (28/11)

- **Decisioni dell'utente** (28/11): testi di B, C, J scritti da lui in
  italiano, tradotti e impaginati qui; premio di B la Focus Sash; **C**: la
  vecchia della Villa di Azzurropoli = la "manager" dell'appartamento 1F
  (prima di Red's Path completo dice il vecchio testo), parte da sola dopo la
  storia (nessun sì/no), Eevee Lv5 con **amicizia 200**; **J**: cintura nera
  appena fuori dal Dojo di Zafferanopoli a (47,13), Tappi a 20000, nessun
  premio intermedio. B: studentessa con lo sprite di Janine, **fuori** dalla
  palestra di Fucsiapoli a (7,33) (prima stava dentro a (10,17): spostata su
  richiesta dell'utente).
- **Revisione dell'utente (28/11, dopo il primo giro)**: amicizia 200 e testi
  approvati. **Hyper Training**: la prima volta gratis su tutte le
  statistiche, poi un Tappo Bottiglia per una statistica e un Tappo d'Oro per
  tutte; **l'NPC non vende tappi** ("sembrerebbe un racket"): i tappi
  arriveranno da altre missioni. Il Tappo d'Oro resta il premio della
  missione (piano §1). Il prezzo di D5 non serve più.
- **Scelte mie, da approvare**: testi che l'utente non aveva scritto (no
  alla proposta di B e J, promemoria di J con scelta del Pokémon, "non è un
  Umbreon", "non è Lv. 100", "statistica al massimo", menu Hyper/Tappo,
  "nessuno spazio" di C) e i testi del libro (approvati il 28/11); servizio
  solo su Lv 100; testi nuovi del servizio a tappi (prima volta gratis,
  quale tappo, non ce l'hai, niente da allenare, portami un tappo); il rifiuto di J dice "tutti a 31" anche con PLAYER IVs a
  30-31 (testo dell'utente); la domanda sì/no di B arriva dopo "Il premio?".
- **Amicizia 200**: `FRIENDSHIP_EVO_THRESHOLD` è 220 (`P_FRIENDSHIP_EVO_THRESHOLD`
  GEN_3) e `sFriendshipEventDeltas` dà +2 a livello da 200 in su
  (`pokemon.c:3043`): servono ~9 livelli, non uno come voleva D6. Una riga
  per cambiarlo (`EEVEE_GIFT_FRIENDSHIP`, 218 basta per un livello).
- Codice e trappole: `.claude/rules/quest_book.md` (sezione B, C, J). Nuovo:
  `Ninja_*`, `Eevee_*`, `Hyper_*` in `side_quests.c`, specials in
  `data/specials.inc`, flag `FLAG_SQ_EEVEE_*` e `FLAG_SQ_HYPER_*` (0x498-0x49B),
  `QUEST_NINJA` 5, `QUEST_EEVEE` 6, `QUEST_HYPER` 7 (7 missioni su 48: nessuna
  migrazione, nessuno slot proprio).
- **Verificato** (mGBA, nuova partita, senza `.srm`; var/flag e Pokémon via
  debug e RAM): **B**: studentessa sì/no, promemoria con "5 more to go",
  premio (Focus Sash) e battuta finale; contatto con un OWE **allertato** (due
  lotte, Hoothoot e Spinarak) → var invariata a 8; contatto con un OWE
  **non allertato** (Pokémon fermo sopra di me, A) → var 9. Libro: attivo
  ("3 left"), premio, completato, chiaro e scuro. **C**: prima di Red's Path
  il vecchio testo; dopo (flag di intro, 8 allenatori e 8 premi), racconto e
  flag accettata; promemoria + scelta del Pokémon; un Eevee al posto
  dell'Umbreon → "that isn't an UMBREON", flag a 0; con l'Umbreon: Eevee Lv5,
  amicizia 200, stesso ID del giocatore (letto dalla squadra decifrata); libro
  attivo e completato, scuro. **J**: proposta, sì, promemoria, scelta di un
  Umbreon Lv100, Tappo d'Oro; con PLAYER IVs = 1 (SB3 +16+11) rifiuta e il
  libro lo nasconde (`??????`). **Servizio a tappi** (ROM ricompilata):
  prima volta gratis sull'Umbreon → poi "already at its peak in every stat";
  un Bulbasaur Lv100 con un Tappo e un Tappo d'Oro: menu dei tappi, Tappo →
  velocità → "Done", Tappo di nuovo → "You don't have that one!" (consumato),
  Tappo d'Oro → "Done" e poi "already at its peak". B fuori dalla palestra:
  promemoria con il conto giusto.
- **Non provato**: squadra e PC pieni per l'Eevee, borsa piena nei premi di
  B e J (stesso `Common_EventScript_ShowBagIsFull` della A), lotta con un
  Pokémon mandato (il contatto azzera il dato: letto, non misurato), un
  ramo "portami un tappo" (nessun tappo in borsa e un Lv100 allenabile).
- ROM: 95,16% (text+data dell'ELF su 32 MB; 95,14% a fine fase 2).
- Il menu delle statistiche stava sopra il testo: spostato a destra
  (`multichoice 20, 0`).

- **Revisione di #90** (`/pr-review`, 28/11): un OWE che cammina addosso al
  giocatore fermo apriva lo stesso script di contatto e contava come "non
  notato": ora `TryTriggerOverworldWildEncounter` dice chi si è mosso
  (`SideQuests_NoteOWEMovedIntoPlayer`) e conta solo il giocatore (o il
  follower) che tocca. Provato: camminare addosso a un OWE non allertato
  conta (var 8 → 9). **OWE che urta il giocatore fermo** (ROM strumentata
  usa e getta: un byte di trucchi in `OverworldCatch_Update` mette un OWE
  accanto al giocatore, gli toglie "allertato" e chiama
  `GetCollisionInDirection` verso di lui, la stessa strada del vagare):
  lotta che parte, var resta 8; con il comportamento di prima (stesso
  trucco, controllo tolto) 8 → 9. Sorgenti ripristinati, ROM identica a
  quella consegnata. L'Eevee passa dal randomizer come gli altri
  regali e usa `Common_EventScript_GiftMon` (soprannome; con la squadra piena
  "transferred to SOMEONE'S PC", provato). Larghezze dei testi misurate sulla
  tabella dei glifi: la riga più lunga è 189 px, una da 188 si vede intera.

**Handoff per la fase 4 (Sonnet 5.5)**

- **Punto aperto (utente, 28/11)**: le fonti dei Tappi Bottiglia e dei Tappi
  d'Oro (chi, come, se e dove venderli). D10 li vuole già come premio di
  almeno uno step di E, F, G, H, K, L, M: proporre all'utente la
  distribuzione (e se un negozio, quale e a che prezzo) all'inizio della
  prima fase che ne dà uno. L'Hyper Training a tappi è approvato così
  com'è, Tappo d'Oro di premio compreso.

- D (starter di Oak) legge le sfide vinte di Red's Path: `RedsPath_IsChallengeWon`
  (`src/reds_path.c:161`); `QUEST_OAK_STARTERS` sarà l'id 8 (i test del libro
  slittano da soli). Flag liberi da 0x49D; `VAR_SQ_OAK_STARTERS` esiste.
- **Il cursore della striscia del menu Start si ricorda l'ultima icona**:
  apri sempre con una foto per vedere dov'è prima del tasto Destra; Start dentro
  la striscia **salva** (non è un bug).
- **Prove senza `.srm`**: `Cheat start` non serve; i flag di Red's Path sono
  `HNS_EXTENDED_CONTENT_START` (0x36A)+87 (intro) e +88..95 (premi); i flag
  degli allenatori `TRAINER_FLAGS_START` (0x500) + id di
  `TRAINER_REDS_PATH_BROCK_HNS` (653) + 0..7. Ricalcolali con un `.c` che
  include `global.h` e `constants/flags.h`.
- Warp di debug a Zafferanopoli: gruppo 0, mappa 38, warp 7 = porta del Dojo;
  Villa di Azzurropoli 1F = gruppo 17 mappa 3. Il campo numerico del menu
  parte da 0: Destra per il passo ×10/×100, Su per salire.
- Un OWE "non allertato" lo si ottiene camminando con B tenuto (passo lento) da
  fuori del cono di vista; il flag è `warpArrowSpriteId` bit 7 (offset 0x1b
  nel `struct ObjectEvent` da 0x24): `gObjectEvents` 0x02001800 in questa ROM.

### 5.4 Fase 4, com'è stata fatta (28/11)

- **Decisioni dell'utente** (28/11): il libro compare **dopo il primo
  racconto di Oak** (prima `??????`); con la squadra piena lo starter va al PC
  come l'Eevee. Testi di Oak dal racconto dell'utente in `new_quests.md` §2,
  tradotti e impaginati qui (righe misurate sulla tabella dei glifi: nessuna
  oltre 185 px). **Testi di Oak e del libro approvati dall'utente (29/11).**
  Scelte mie: la storia di una parte si racconta **una volta**, poi Oak
  ripete solo la domanda; "no" = "I see. Come back whenever you change your
  mind."; il discorso normale di Oak continua dopo l'offerta (è una `call`).
- Codice e trappole: `.claude/rules/quest_book.md` (sezione D). Nuovo: `Oak_*`
  in `side_quests.c`, specials in `data/specials.inc`, `QUEST_OAK_STARTERS` 8
  (9 missioni su 48, nessuna migrazione), nessun flag (tutto in
  `VAR_SQ_OAK_STARTERS`). OT "OAK", ID 15196, Ball Poké, IV casuali.
- **Verificato** (mGBA, ROM di prova usa-e-getta che parte nel laboratorio, con
  L/R/Select = 3/5/7 sfide vinte; sorgenti ripristinati): con 0 sfide Oak parla
  come prima; a 3, storia + sì → Bulbasaur Lv5 in squadra, libro attivo
  ("left to win: 2"); a 5, libro in `REWARD` con lo Squirtle, storia, sì,
  riassunto con **OT OAK, IDNo 15196, Lv10**; a 7, Charmander Lv5, tre Pokémon
  in squadra, libro completato; tema chiaro e **scuro**; "no" → rifiuto e poi
  la domanda si ripresenta. Bug trovato e corretto: `special` prima di un
  `msgbox` faceva finire lo starter nel PC (VAR_RESULT riscritto).
- **Squadra piena** (utente, 29/11): stessa strada dell'Eevee provata in C
  (`GiveScriptedMonToPlayer(&mon, PARTY_SIZE)` + `Common_EventScript_GiftMon`),
  considerata provata. **Squadra e PC pieni** invece mancavano: Oak diceva
  "Thank you" e non dava niente. Aggiunto il ramo `OakStarterNoRoom` (testo
  nuovo, "Oh! Your party and your PC are full. Make some room and come back
  to see me."), e il ringraziamento ora viene dopo l'esito (VAR_RESULT
  salvato in `VAR_0x8006` attorno al `msgbox`). Provato con una ROM di prova
  che riempie squadra e box: messaggio giusto, niente dato, la volta dopo
  Oak ripete solo la domanda; e il caso normale (grazie, "received", in
  squadra) rifatto dopo la modifica.
- **Non guardate una per una**: le pagine della storia di Charmander e le
  prime di Squirtle (righe misurate, non viste).
- ROM: 95,16% (text+data dell'ELF su 32 MB).

**Handoff per la fase 5 (Sonnet 5.5)**

- **Punto aperto da fase 3, ancora aperto**: fonti dei Tappi Bottiglia
  (D10 li vuole come premio di step di E, F, G, H, K, L, M). Proporre
  all'utente la distribuzione all'inizio della fase 5 (F e G sono le prime che
  li danno). D non ne dà.
- **Prove senza `.srm` e senza intro**: ROM usa-e-getta che in `CB2_NewGame`
  (`overworld.c`) fa `SetWarpDestination(gruppo, mappa, WARP_ID_NONE, x, y)` +
  `WarpIntoMap()` e in `main_menu.c` sostituisce `StartNewGameSceneHns()` con
  `SetMainCallback2(CB2_NewGame)`; poi Start, A al titolo. **`MAP_X = num | gruppo << 8`**.
  Una funzione `OverworldBasic` che legge i tasti serve per portare
  flag e var a soglia. `NewGameInitData` lascia `challengeSettings` a zero: serve
  `OneTypeChallenge = 31` (altrimenti ogni Pokémon dato va al PC).
  Cerca `error:` e non ` error ` nell'output della build: il secondo non
  trova niente.
- Premi di F (Cromamuleto) e G (Exp Charm): oggetti dati da script come in A
  (`giveitem` passa dal randomizer).

### 5.5 Fase 5, com'è stata fatta (29/11)

- **Decisioni dell'utente (29/11)**: Tappi da un montanaro a Via Vittoria
  (D5); G cambiata (5 specie per tipo, Tappo per tipo, 4 Tappi d'Oro alla
  fine: l'**Exp Charm resta senza fonte**); F e G **senza sì/no**; G con un
  aiutante nuovo (aperta dal Pokédex, dopo la review); testi di F e G dell'utente
  (tradotti dalla sessione), quelli del montanaro scritti dalla sessione con
  i "ya know?" chiesti. Righe "non ancora" e "dopo" di G e gli step del libro:
  della sessione. Premi di step di F come proposti (10 Ultra Ball, Tappo, 2
  Exp Candy XL, 2 Tappi, 3 Caramelle Rare, Cromamuleto).
- **Correzione**: avevo detto all'utente che il Pokédex ha una voce per
  specie; con `P_SEPARATE_REGIONAL_FORMS` TRUE le forme regionali hanno la
  loro, quindi contano per i loro tipi senza lavoro in più.
- Codice e trappole: `quest_book.md`, sezione "F, G e il venditore di
  Tappi". Nuovi: `QUEST_JOHTO_DEX` 9, `QUEST_TYPE_COLLECTOR` 10; flag
  0x49D-0x4A1; nessuna migrazione (var e flag già azzerati dal passo 16).
  Sprite dell'aiutante: `OBJ_EVENT_GFX_SUPER_NERD_HNS` a (10,6); montanaro
  `OBJ_EVENT_GFX_HIKER_HNS` a (29,4), corridoio libero su x 27-28.
- **Verificato** (mGBA, ROM di prova usa-e-getta che parte nel laboratorio o
  a Via Vittoria con Pokédex e 500.000 ₽; L porta il Pokédex di Johto a
  49/50/120/281/282, R cattura 4 Fuoco, poi il quinto, poi tutto; sorgenti
  ripristinati): G, racconto e poi "non ancora"; a 4 Fuoco niente, al quinto
  un Tappo "FIRE-type"; con tutto, 17 Tappi nell'ordine dei tipi (Fuoco non
  ripetuto) e 4 Tappi d'Oro, poi la riga "dopo"; libro 18/18 "Done". F: a 49
  "non ancora" e libro "49/50" Active (Pokédex: OWN 49); a 50 libro `REWARD`
  con l'Ultra Ball e "NEW", un premio solo; a 281 quattro premi e niente
  amuleto; a 282 solo il Cromamuleto e la spiegazione; poi Elm torna al suo
  discorso e non chiede più. Con il Pokédex già pieno la catena dei 6 premi
  in una volta. Montanaro: racconto la prima volta, 20.000 e 60.000,
  acquisto (503.000 → 483.000), saluto all'uscita, poi saluto breve.
- **Non provati**: borsa piena a metà catena; Cromamuleto già in borsa; tema
  scuro sul libro (nessuna grafica nuova). Nella ROM di prova il nome del
  giocatore è spazzatura (intro saltata): non è un bug.
- Il nome "Digging Duo" è quello dato dall'utente: Bulbapedia ha risposto 403,
  non verificato su una fonte.
- ROM: 95,19% (era 95,16%).
- **Review della PR #92** (`/pr-review`, livello medio): (1) la `call` di F
  stava dopo i rami di storia di Elm, e negli stati 8-9 il libro mandava a
  ritirare un premio che Elm non dava: spostata in testa, provato con lo
  stato 9 e 50 catturati (Ultra Ball, poi la battuta della Lega); (2) G
  rifaceva il giro del Pokédex per ogni riga del libro: conteggi in cache per
  frame, premio di G riprovato; (3) l'aiutante chiede il Pokédex anche prima
  di averlo: lasciato, è la scelta "aperta dall'inizio" dell'utente.
- **Dopo la review (utente, 29/11)**: testi approvati così; G parte solo con
  `FLAG_SYS_POKEDEX_GET` (prima l'aiutante dice una riga sua, della
  sessione), provato in mGBA prima e dopo il flag. Il "cinque" nella
  presentazione non è stato aggiunto.

**Handoff per la fase 6 (Sonnet 5.5)**

- **Tappi negli step** (D10): E e H ne danno almeno uno; ora si comprano
  anche, quindi bastano pochi.
- **Exp Charm** senza fonte dopo il cambio di G: dirlo all'utente se una delle
  missioni rimaste può darlo.
- Le prove della fase 5 sono ripetibili: `CB2_NewGame` con `SqTest_Setup`
  (warp + flag) e `OverworldBasic` con `SqTest_Keys`; con il nome giocatore
  vuoto contare le pressioni di A è inaffidabile: chiudere i dialoghi con B.
- I dialoghi: l'utente scrive solo le battute e lascia alla sessione gli
  step del libro e le righe di contorno ("non ancora", "dopo"): chiederle
  comunque nell'elenco.

### 5.6 Fase 6, com'è stata fatta (29/11)

- **Decisioni dell'utente (29/11)**: E si apre dopo il pozzo Slowpoke
  (`VAR_AZALEA_TOWN_STATE` ≥ 3), conta dall'accettazione; premi: 1 Ball Tappo,
  2 Quick x5, 3 Tappo (dalla mia proposta, "anche questi"), 4 Tappo, 5 Premier
  x5, 6 Tappo, 7 Dream x5. H: scienziato esistente (`Scientist1`), si apre
  con la medaglia di Violapoli, un Tappo a ogni step e un Tappo d'Oro alla fine.
  Testi di Kurt e dello scienziato dell'utente (tradotti qui); righe mie: "non
  ancora" di H, step del libro, descrizioni delle Ball.
- **Scelte mie, da approvare**: la 3ª Ball dà un Tappo (lettura di "anche
  questi"); a 28 forme H dà **Tappo d'Oro + Choice Scarf** (il Choice Scarf
  è il premio del piano §1, l'utente ha nominato solo il Tappo d'Oro); Kurt
  dice la battuta "dopo" a ogni visita finita, e il promemoria solo dopo la
  prima Ball; lo scienziato dice la sua battuta "dopo" al posto del vecchio
  testo; E con sottomissioni FUNC (nessuno slot proprio, come A).
- Codice e trappole: `quest_book.md`. Nuovi: `KurtBalls_*`, `UnownReport_*`
  in `side_quests.c`, `QUEST_KURT_BALLS` 11, `QUEST_UNOWN_REPORT` 12 (13
  missioni su 48), nessun flag nuovo (tutto in `VAR_SQ_KURT_BALLS` e
  `VAR_SQ_UNOWN_REPORT`), nessuna migrazione.
- **Verificato** (mGBA, ROM di prova usa-e-getta senza `.srm` che parte nella
  casa di Kurt o nel laboratorio; L cattura la Ball successiva, Select+L una
  Poké Ball, R una lettera Unown, Select+R sette; sorgenti ripristinati):
  **E**: intro, sì, lista a due righe per pagina (7 Ball), Poké Ball non
  conta, Love Ball → Tappo, le altre sei → Quick x5, Tappo, Tappo, Premier
  x5, Tappo, testo finale e Dream x5, poi il negozio di Kurt; dopo, la
  battuta "dopo"; libro: completata, "Kurt's Balls" 7/7 Done. **H**: intro,
  sì, "non ancora" con 0 forme; a 7 → "7 forms" e un Tappo; a 28 (da 7)
  → due Tappi, testo finale, Tappo d'Oro e Choice Scarf, poi la battuta
  "dopo". **Senza medaglia** lo scienziato dice il vecchio testo.
- **Prove aggiunte (29/11, su richiesta dell'utente)**, con una seconda ROM
  di prova (tema scuro, EASY CATCH, Typhlosion in squadra, trucchi su
  Select + tasto) e un salvataggio fra una build e l'altra:
  - **Kurt prima del pozzo** (stato 2, Kurt visibile a forza): solo il suo
    discorso, nessuna proposta;
  - **catture vere**: Love Ball lanciata in una lotta selvatica (Pidgey) e
    **Moon Ball lanciata nel campo** (Percorso 30, Caterpie) contano; libro
    2/7 con Love e Moon;
  - **libro attivo e "premio in attesa"**, tema scuro: E "1/7 so far" con la
    foto di Kurt, premio con la foto del Tappo, sottomissioni 1/7; H "8/14";
  - **borsa piena** (tasche Strumenti e Ball piene): Kurt dice "The BAG is
    full", niente premio; svuotata, il Tappo arriva una volta. H al passo
    finale con la borsa piena: testo finale, "BAG is full", niente dato,
    si ripresenta; svuotata, Tappo d'Oro e Choice Scarf, poi la battuta "dopo";
  - **H con lotte vere**: accettata con 7 lettere già prese (Tappo subito);
    Unown lettera A già presa → resta 7; Unown a lettera casuale → 8 (un
    primo casuale era rimasto a 7: lettera già presa, o cattura non vista).
  Sorgenti ripristinati, ROM ricompilata **identica** (SHA-1) a quella
  consegnata.
- **Revisione di #93** (`/pr-review`, livello medio, 29/11): il passo finale
  di H controllava lo spazio con due `checkitemspace` separati (passano
  entrambi con **una** casella libera, Tappo d'Oro e Choice Scarf vanno nella
  stessa tasca) e non guardava l'esito dei `giveitem` (col randomizer l'oggetto
  dato non è quello controllato). Provato in mGBA con una casella libera:
  prima, Tappo dato, Scarf persa in silenzio, missione chiusa; dopo, Tappo
  dato e segnato (bit 4), "BAG is full", la volta dopo solo la Scarf,
  liberata una casella arriva e poi la battuta "dopo". README: E e H
  aggiunte. Nit: commento con il nome dello special, immagini del libro
  "prima del randomizer".
- ROM: 95,20% (95,19% a fine fase 5).

**Handoff per la fase 7 (Sonnet 5.5)**

- Tappi: E e H li danno; mancano K, L, M (D10: almeno uno ciascuno).
  **Exp Charm** senza fonte: L (Eviolite) e M non lo dànno; dirlo all'utente.
- Prove senza `.srm`: `/tmp` non si conserva. Ricetta: in `main_menu.c`
  `StartNewGameSceneHns()` → `SetMainCallback2(CB2_NewGame)`; in
  `CB2_NewGame` dopo `NewGameInitData` un setup (`OneTypeChallenge = 31`,
  flag, `SetWarpDestination(gruppo, mappa, WARP_ID_NONE, x, y)` +
  `WarpIntoMap()`, gruppo di `MAP_X` = parte alta, mappa = parte bassa);
  in `OverworldBasic` i tasti L/R/Select. `git checkout` dei due file a fine
  prova. Gli NPC del laboratorio **vagano**: avvicinarsi con uno screenshot
  prima di A. Con il nome giocatore vuoto i testi mostrano glifi spazzatura.
- Toolchain: in un container nuovo `apt-get update` e i pacchetti di
  `emulator.md`; il `make hns` con `| head` si interrompe (SIGPIPE): lasciare
  correre e filtrare dopo.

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
