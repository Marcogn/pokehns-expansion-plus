# Piano: missione della storia nel quest book

**Stato (11/12): chiuso, fasi 1-4 fatte (ordine di storia; The Journey da Elm a Red,
con la centrale di Kanto; testi approvati). Resta la PR di chiusura `plan/story-quests` → `master`.
Branch: `plan/story-quests`. Ordine dei piani deciso dall'utente (11/12): prima questo, poi
[`open-issues-1.md`](open-issues-1.md), poi
[`elite-four-quests.md`](elite-four-quests.md).**

Missioni nuove, non un port. Prima di toccare il codice leggere
`.claude/rules/quest_book.md`, la ricetta `/add-quest` e
`docs/plans/side-quests.md` §2 (D1, regola dei dialoghi).

## 1. Cosa si fa

Due cose nel quest book, in quest'ordine:

1. **Ordine di storia.** Oggi il tasto del libro alterna A-Z e "ordine
   degli id" (l'ordine in cui sono state scritte le missioni, alla
   rinfusa per il giocatore). L'ordine id diventa **ordine di storia**:
   una tabella scelta dall'utente, grosso modo in ordine di apertura.
2. **The Journey** (nome di lavoro; "Il viaggio"): missione principale,
   prima nella lista, sempre aperta. Dice in ogni momento il **prossimo
   passo della storia**, da Borgo Foglianova fino alla vittoria su Red al
   Monte Argento ("Sconfiggi Falkner a Violapoli", "Indaga sulle onde
   radio al Lago d'Ira", "Libera la Torre Radio", "Porta la medicina per
   Ampharos", "Diventa Campione"...). Non salva nulla: lo stato si legge
   dalle var e dai flag che la storia di HnS già scrive. Le sue
   sottomissioni sono le **16 palestre**: Johto Badges e Kanto Badges,
   doppioni senza premi, spariscono dal libro (D6).

Le quattro missioni dei vecchi Superquattro, nate nella stessa richiesta,
hanno il loro piano: [`elite-four-quests.md`](elite-four-quests.md).

## 2. Decisioni prese

Risposte dell'utente (10-11/12).

| # | Decisione |
| --- | --- |
| D1 | **The Journey arriva fino a Red** (Monte Argento). La trama di Sinjoh/Arceus (`VAR_SINJOH_STORYLINE`, 13 stati) resta fuori: è opzionale. |
| D2 | **Passi approfonditi vanno bene** (utente): un passo per evento obbligatorio, non uno per città. Gli eventi facoltativi (Rovine d'Alfa, Suicune, Monte Luna, Pozzo dei Desideri...) non sono passi. |
| D3 | Testi del libro e dialoghi: **regola D1 di `side-quests.md`**. La sessione propone i testi in inglese, l'utente approva o riscrive. |
| D4 | **L'ordine di storia sostituisce l'ordine id** (il tasto alterna A-Z e storia). Gli id restano quelli di oggi: **niente migrazione** (gli id indicizzano i bit salvati di preferite e "NEW"). |
| D5 | **Ordine scelto dall'utente** (11/12, dall'artifact [Ordine del quest book](https://claude.ai/artifact/56Ny4usYdDooMYWjo6vXUm)), senza le due missioni delle medaglie (D6): The Journey, The Johto Pokédex, DexNav Census, The Strongest of All, Type Collector, Alpha Hunter, Unown Report, The TcloneR, Kurt's Balls, Egg Survey, Throw Master, Rocket Infiltrators, Hyper Training, Ninja School, Safari Challenge, Red's Path, Oak's Starters, Eevee in the Sun, poi Lorelei, Bruno, Agatha, Lance (`elite-four-quests.md`). |
| D6 | **Johto Badges e Kanto Badges spariscono dal libro** (utente 11/12: senza premi e doppioni di The Journey). **Le 16 palestre diventano le sottomissioni di The Journey** (prima Johto, poi Kanto, con la spunta "Won", stessi testi e immagini di oggi: `sJohtoSubquests`, `sKantoSubquests`, `IsJohtoBadgeDone`). Gli id 0 e 1 **restano** (bit salvati di preferite e "NEW") ma non vengono mai elencati né contati. |
| D7 | **Centrale di Kanto nel Journey** (utente 11/12, fase 3). Creduta facoltativa, è **obbligatoria** (revisione della fase 4: Misty è nascosta finché il pezzo non torna, §7.4): sta subito dopo lo sbarco, prima delle palestre, con l'appuntamento di Misty al Percorso 25. Snorlax e telefonata di Oak restano fuori. |

## 3. Fatti verificati

### 3.1 Quest book (11/12, `master` 5aaefb67)

- `numSteps` e `step` sono `u8` (`include/quest_log.h:13`, `:46`): fino a
  255 passi. Il passo di una missione `QUEST_SOURCE_FUNC` è calcolato,
  **non salvato**: nessun limite di salvataggio sui passi. `QuestLog_GetProgress`
  (`src/quest_log.c:122`) taglia il passo a `numSteps - 1`.
- Salvataggio del libro: `QUEST_SAVE_MAX_QUESTS 48` (`include/constants/quests.h`),
  oggi `QUEST_COUNT 19`: The Journey è l'id 19; con i quattro dei
  Superquattro (`elite-four-quests.md`) si arriva a 24, sempre senza
  toccare la struct.
- Ordine della lista: `QuestComesBefore` (`src/quest_book.c:472`):
  preferite prima, poi A-Z (le bloccate in fondo) se `sBook->alpha`,
  altrimenti `a < b` sugli id. **Il punto da cambiare è il `return a < b`
  finale**: una tabella `sQuestStoryOrder[QUEST_COUNT]` (rango per id) in
  `src/data/quests.h`, con `STATIC_ASSERT` che copra tutti gli id una volta.
  Il tasto è a `src/quest_book.c:1013` (`sBook->alpha ^= TRUE`);
  l'ordine non A-Z non ha etichetta (l'intestazione aggiunge solo " A-Z",
  `sText_AlphaSuffix`, `:163`): nessun testo da cambiare.
- **Missioni nascoste (D6)**: oggi ogni id da 0 a `QUEST_COUNT - 1` è
  elencato da `CollectQuests` (`src/quest_book.c:497`) e contato
  nell'intestazione (`total = QUEST_COUNT`, `:605`, e il ciclo dopo).
  Serve un modo di saltare gli id 0 e 1 in tutti e due i punti (per
  esempio rango "nascosta" nella stessa tabella d'ordine); preferite e
  "NEW" di quegli id restano nel salvataggio, ignorati. Nessun altro
  codice usa `QUEST_JOHTO_BADGES`/`QUEST_KANTO_BADGES` (grep, 11/12):
  solo `src/data/quests.h:1565-1590`.
- Una missione bloccata mostra "????": l'ordine di storia non deve rivelare
  nomi (oggi l'ordine id li mette comunque in fila; nessun problema nuovo).
- Testi: nome ≤ ~20 caratteri, footer ≤ 2 righe (~38 caratteri a riga)
  (`quest_book.md`, "Testi").

### 3.2 The Journey: da dove si legge la storia (lettura degli script, 11/12)

Tabella ricavata dai `setvar` delle mappe `_hns` (script di supporto:
cerca `setvar VAR_X, N` per ogni var e riporta l'etichetta). **Da
riconfermare in fase 2** passo per passo, perché alcune var vengono
**riazzerate** più avanti (sotto, "Trappole").

| Tratto | Evento (in ordine) | Dove si legge (valore dopo l'evento) |
| --- | --- | --- |
| Inizio | Starter da Elm | `VAR_NEWBARKTOWN_LABSTATE` 1 (`NewBarkTown_Lab_hns`, `ElmChoosePokemon`) |
| | Uovo da Mr. Pokémon (Percorso 30) | `LABSTATE` 4, `VAR_CHERRYGROVE_CITY_STATE` 2 (`MrPokemonHouse_EventScript_GiveEgg`) |
| | Rivale a Fiorpescopoli | `CHERRYGROVE` 4 (`CherryGroveCity_Silver_AfterBattle`) |
| | Ritorno da Elm (polizia, Ball) | `LABSTATE` 5-6 |
| Violapoli | Falkner | `FLAG_BADGE01_GET` (la Torre Sprout **non** blocca la palestra: `VioletCity_Gym_hns` non la controlla) |
| Azalina | Pozzo Slowpoke (Proton) | `VAR_AZALEA_TOWN_STATE` 3 |
| | Bugsy | `FLAG_BADGE02_GET` (`AZALEA` 5) |
| | Rivale, Bosco di Lecci (Farfetch'd), Taglio | `AZALEA` 6, 7 |
| Fiordoropoli | Whitney | `FLAG_BADGE03_GET` (`VAR_GOLDENROD_CITY_STATE` 3-5) |
| | Annaffiatoio, Sudowoodo (Percorso 36) | `FLAG_RECEIVED_SQUIRTBOTTLE`, `FLAG_HIDE_SUDOWOODO` (`Route36_hns`) |
| Amarantopoli | Torre Bruciata: Eusine, rivale, bestie | `VAR_ECRUTEAK_CITY_STATE` 2, 3, 4 |
| | Rocket al Teatro, poi Surf | `VAR_ECRUTEAK_CITY_THEATER` 2, 3 |
| | Morty | `FLAG_BADGE04_GET` |
| Olivinopoli | Faro: Jasmine e Ampharos malato | `VAR_OLIVINE_CITY_STATE` 3 |
| | Medicina dal farmacista di Fiorlisopoli | `OLIVINE` 4 (`CianwoodShop_hns`) |
| | Chuck | `FLAG_BADGE05_GET` (ordine libero con la medicina) |
| | Medicina consegnata, Jasmine | `OLIVINE` 5, `FLAG_BADGE06_GET` |
| Mogania | Gyarados rosso al Lago d'Ira, Lance | `VAR_MAHOGANY_TOWN_STATE` 2, 3-4 |
| | Covo Rocket (negozio, Lance, password, Elettrodi) | `MAHOGANY` 5 → 14 |
| | Pryce | `FLAG_BADGE07_GET` (`MAHOGANY` 15) |
| Torre Radio | Allarme a Fiordoropoli, Torre Radio, galleria, Archer | `VAR_GOLDENROD_CITY_STATE` 6 → 11; `MAHOGANY` 16-17 |
| Ebanopoli | Via Gelata, Clair, Tana del Drago | `VAR_BLACKTHORN_CITY_STATE` 1 → 4; `FLAG_BADGE08_GET` |
| Leggendario | Master Ball da Elm, rivale ad Amarantopoli, Kimono al Teatro, campana | `LABSTATE` 7-8; `THEATER` 4 → 7 |
| | Ho-Oh (Torre Campana) o Lugia (Vortici) | `THEATER` 8; `VAR_COMPLETED_HO_OH`/`_LUGIA` 3 |
| Lega | Percorso 27, varco, Via Vittoria | `VAR_ROUTE27_STATE` 1, 2, 3 |
| | Will, Koga, Bruno, Karen, Lance | `VAR_LEAGUE_STATE` 2 → 6 |
| | Sala d'Onore | `FLAG_IS_CHAMPION`, `VAR_NEWBARK_TOWN_STATE` 6 |
| Kanto | Biglietto della M/N Acqua da Elm, viaggio | `LABSTATE` 10-11; `VAR_SSAQUA_STATE` 1 → 7; `VAR_VERMILION_CITY_STATE` 1 |
| | Centrale elettrica: direttore, Rocket alla palestra di Celestopoli, Percorso 24, Machine Part | `VAR_KANTO_ROCKET_STORY_STATE` 1 → 7, `FLAG_RETURNED_MACHINE_PART` |
| | Snorlax di Vermilion (apre la strada a ovest) | `FLAG_HIDE_VERMILION_SNORLAX` (`VermilionCity_hns:206`) |
| | Medaglie di Kanto, Blue a Cannella → Smeraldopoli | `FLAG_BADGE09..16_GET` (stessa logica di `GetKantoProgress`) |
| Monte Argento | Chiamata di Oak, Percorso 28 | `VAR_OAK_MT_SILVER_CALL` 1, 2 |
| | Red | `FLAG_DEFEATED_RED` |

**Trappole già viste negli script:**

- **Var riazzerate**: la Sala d'Onore rimette `VAR_SSAQUA_STATE` 0 e
  `VAR_LEAGUE_STATE` 1 a ogni vittoria (`PokemonLeague_HallOfFame_hns`);
  `SSAqua_1F_hns` azzera `VAR_KANTO_ROCKET_STORY_STATE`,
  `VAR_MT_SILVER_STATE`, `VAR_OAK_MT_SILVER_CALL`, `VAR_PALLETTOWN_LABSTATE`
  allo sbarco. **Quindi la funzione cerca il traguardo più avanzato
  raggiunto, dal fondo verso l'inizio** (prima Red, poi le medaglie, poi
  Campione...), e mostra il passo dopo; ogni traguardo dev'essere letto
  da qualcosa che **non torna indietro** (flag, o var a una soglia che
  nessuno script riabbassa). Da controllare per ogni riga in fase 2.
- **Ordini liberi**: Chuck e la medicina, le palestre di Kanto. Come in
  `GetJohtoProgress`/`GetKantoProgress`, il passo è il primo non fatto
  nell'ordine della lista: è un suggerimento.
- `EcruteakCity_hns:10-15` ha due etichette di prova (`EcruteakCity_Test_Lugia`,
  `_Test_League`) che scrivono le var dei leggendari: controllare che non
  siano raggiungibili in gioco.
- I passi "dentro" un dungeon (Covo Rocket 6 → 14, Torre Radio 7 → 11)
  possono restare uno solo ("Ferma il Team Rocket nel loro covo di
  Mogania") se il dettaglio non aiuta: decide l'utente sui testi.

Stima: **55-65 passi**. ROM: ~60 testi da ~60 byte + nomi di luogo già in
`quests.h` ≈ 5 KB.

## 4. Spazio misurato

- **ROM**: CI di `master` 5aaefb67 (11/12): 32 031 380 su 33 554 432 byte
  (**95,46 %**), 1 523 052 liberi; dalla soglia d'avviso del 98 % mancano
  ~852 KB. ~5 KB di testi non preoccupano.
- **Salvataggio**: The Journey e l'ordine di storia **nessun byte**.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Ordine di storia** (D4, D5): `sQuestStoryOrder` con `STATIC_ASSERT`, `QuestComesBefore`; per ora le missioni di oggi nell'ordine di D5, con le due delle medaglie ancora visibili (le nasconde la fase 2, insieme alle palestre in The Journey: mai un libro senza elenco delle medaglie); gli id dei Superquattro li aggiunge il loro piano | **Sonnet 5.5** | build verde; screenshot del libro: ordine di storia, A-Z invariato, preferite sempre in cima, filtri per stato; un `.sav` vecchio apre con preferite e "NEW" sulle stesse missioni. **Utile il `.srm`** (molte missioni aperte) |
| 2 | **The Journey, Johto** (D1, D2, D3): conferma della tabella §3.2 fino a "Campione" (traguardi che non tornano indietro), `QUEST_JOURNEY` (id 19) come `QUEST_SOURCE_FUNC`, in testa all'ordine; **le 16 palestre come sottomissioni e le due missioni delle medaglie nascoste** (D6, elenco e conteggi dell'intestazione), testi approvati dall'utente, immagine per passo (NPC o oggetto) | **Opus 5.5** | build verde; per ogni traguardo: var/flag scritti in mGBA (`vars` SB1 +6844, `flags` +6540) → passo atteso nel libro, tabella dei risultati nel piano; il `.srm` dell'utente mostra il passo giusto, le medaglie vinte spuntate e nessuna traccia di Johto/Kanto Badges (lista, filtri, contatore). **Serve il `.srm`** |
| 3 | **The Journey, Kanto e Monte Argento**: passi dalla M/N Acqua a Red, compresi i riazzeramenti della Sala d'Onore e dello sbarco; testo `done` | **Sonnet 5.5** | build verde; le stesse prove della 2 sui traguardi di Kanto, più: dopo la seconda vittoria alla Lega e dopo lo sbarco il passo non torna indietro |
| 4 | **Documenti e revisione finale**: `CHANGELOG.md`, `quest_book.md`, FAQ; `/code-review` medio sull'intero diff; ROM consegnata | **Opus 5.5** | CI verde, ROM sotto il 98 %; il libro aperto in tutti e due i temi col `.srm` dell'utente. **Serve il `.srm`** |

## 6. Scartato, e perché

- **The Journey con stato proprio salvato** (`QUEST_SOURCE_OWN` o var
  nuova): la storia scrive già tutto quello che serve, e uno stato a parte
  andrebbe tenuto in pari con ogni script.
- **Cambiare gli id per riordinare**: gli id indicizzano i bit salvati di
  preferite e "NEW" (`constants/quests.h`): riordinarli sposterebbe quei
  bit sulle missioni sbagliate nei salvataggi esistenti.
- **Sinjoh/Arceus nel Journey**: opzionale (D1); se serve, una missione a sé.

## 7. Com'è andata

### 7.1 Fase 1, com'è stata fatta (11/12)

- `QUEST_STORY_ORDER(X)` (X-macro in `src/data/quests.h`) genera
  `sQuestStoryOrder[]` e tre `STATIC_ASSERT`: `QUEST_COUNT < 32`, numero di
  voci = `QUEST_COUNT`, maschera dei bit = tutti gli id. `QuestLog_GetStoryRank`
  (`src/quest_log.c`) è la ricerca lineare usata dal `return` finale di
  `QuestComesBefore` (`src/quest_book.c`). Id, salvataggio, testi: invariati.
- L'ordine è quello di D5; le due missioni delle medaglie restano in testa
  (le nasconde la fase 2), le due di test sono in coda sotto `QUEST_BOOK_TEST_QUESTS`.
- **Verificato** (ROM 95,45 %, mGBA, `.sav` dell'utente: `Mark`, 6 medaglie,
  ma solo 2 missioni su 19 aperte, quindi poco adatto a provare l'ordine):
  il salvataggio si carica, libro con le sole 2 aperte e "NEW" sulle stesse
  due (bit per id, il codice non li tocca). Per l'ordine una ROM usa-e-getta
  con le missioni bloccate forzate ad `ACTIVE`: 19/19, ordine = D5 su cinque
  schermate; Start → A-Z; Select su Egg Survey → in cima in tutti e due gli
  ordini; filtro R "Active" 18/19. Con un id doppio (Eevee sostituito da Ninja)
  la build fallisce su `QuestStoryOrderCoversAll`.
- **Handoff per la fase 2 (Opus 5.5)**: aggiungere `QUEST_JOURNEY` (id 19)
  **in testa** a `QUEST_STORY_ORDER` (e `QUEST_COUNT` 20: la maschera regge
  fino a 31). Le missioni di test hanno id 19/20 con `QUEST_BOOK_TEST_QUESTS`:
  vanno spostate a 20/21. Per nascondere gli id 0 e 1 basta toglierli dalla
  lista **e** saltarli in `CollectQuests` e nel conteggio (`total = QUEST_COUNT`):
  il `STATIC_ASSERT` oggi li pretende, va adattato. Il `.sav` dell'utente ha
  poco progresso: per "Campione" e Kanto servono flag scritti via GDB.

### 7.2 Fase 2, com'è stata fatta (11/12)

- **The Journey** = `QUEST_JOURNEY` (id 19, test spostati a 20/21), in testa a
  `QUEST_STORY_ORDER`. Passi = enum `JOURNEY_*` + `sJourneyDone` (fino a due
  condizioni in OR: flag, var ≥ N, oggetto in borsa) + `sJourneySteps`, tutti in
  `src/data/quests.h`. Passo = **primo non fatto** nell'ordine della lista (le
  palestre, Chuck e la medicina in ordine libero tornano a galla se saltati);
  quattro varianti scelte in `GetJourneyProgress` (Whitney che piange, Clair →
  Tana, Lugia, Blue a Smeraldopoli). Fatti e trappole: `quest_book.md`, "The Journey".
- **D6**: sottomissioni = 16 palestre (`sGymSubquests`, Johto poi Kanto, stessi
  testi e immagini). Id 0 e 1 restano (bit salvati) con voce vuota (bloccati),
  fuori da `QUEST_STORY_ORDER`, elencati in `QUEST_HIDDEN_QUESTS` per lo
  `STATIC_ASSERT`; `QuestLog_IsListed` li toglie da lista e contatore.
- **Tabella §3.2 riconfermata e corretta** (letti gli script `_hns`):
  - Ordine vero dei vincoli: la Torre Radio parte alla **7ª medaglia** (Elm chiama
    entrando a Mogania/Olivinopoli/Fiorlisopoli, `SetupElmRocketCall` in tre
    palestre); il venditore di Mogania blocca l'uscita est finché `MAHOGANY` < 17;
    il varco della Lega vuole `THEATER` ≥ 8 (leggendario) **e** l'8ª medaglia.
  - `LABSTATE` 7 lo scrive la **chiamata di Elm a Ebanopoli** (dopo la Tana),
    non Elm; 8 = Master Ball; 9 = campana dalle Kimono; 10 = chiamata dopo la Lega;
    11 = biglietto.
  - Torre Radio: 6 presa, 7 Basement Key (falso direttore), 8-9 galleria e rivale,
    la Card Key la dà il direttore vero **senza var** (`checkitem` nello script:
    usata anche qui), 10 Archer, 11 NPC.
  - Annaffiatoio solo con la 3ª medaglia; Sudowoodo catturato o battuto alza lo
    stesso flag. `AZALEA` 8-10 = GS Ball/Celebi (facoltativi, fuori).
    `ECRUTEAK` 4 lo scrive anche la palestra di Morty. Teatro: 1 Rocket, 2 battuto,
    3 Surf. Ho-Oh/Lugia: scelta a `VAR_LUGIA_OR_HOOH` (Percorso 39, 1 Lugia, 2 Ho-Oh).
  - Lega: il Centro Pokémon riporta `VAR_LEAGUE_STATE` a 1 a ogni ingresso
    (sconfitta = si riparte da Will, il libro anche); Percorso 27 è a **ovest**.
  - `EcruteakCity_Test_*` e `NewBarkTown_EventScript_TestMan*`: nessun riferimento
    nelle mappe, irraggiungibili.
- **Passi** (38 di Johto + biglietto): Elm, Mr. Pokémon, ritorno da Elm, mamma,
  Falkner, Pozzo, Bugsy, Bosco di Lecci, Whitney (+piange), Annaffiatoio,
  Sudowoodo, Torre Bruciata, Morty, Teatro, Faro, medicina, Chuck, Ampharos,
  Jasmine, Lago d'Ira, Lance al lago, Lance al negozio, covo, Pryce, Torre Radio,
  galleria, Archer, Clair (+Tana), Master Ball, Kimono, Ho-Oh/Lugia, Percorso 27,
  Via Vittoria, Will, Koga, Bruno, Karen, Lance, biglietto. **Kanto provvisorio**:
  le 8 palestre coi testi di Kanto Badges (Blue a Cannella/Smeraldopoli) e Red;
  `done` provvisorio "Red has fallen".
- **Verificato** (mGBA, 11/12; ROM 95,5 %):
  - ROM usa-e-getta con una sonda in `OverworldCatch_Update` (stato e passo di
    The Journey in IWRAM a ogni frame, più un byte per dare/togliere la Card Key)
    e un client dello stub GDB: dal `.sav` dell'utente, var e flag della storia
    azzerati e poi scritti traguardo per traguardo (SB1 `flags` +6540, `vars`
    +6844). **64/64** casi col passo atteso, compresi: Chuck prima della medicina
    e viceversa, Whitney 3/4, Card Key data e tolta, Lugia ↔ Ho-Oh, sconfitta alla
    Lega (1 dopo 5 → Will), Campione con `VAR_LEAGUE_STATE` riportata a 1, Blue che
    passa a Smeraldopoli, Red → `COMPLETED`.
  - ROM vera col `.sav` dell'utente (6 medaglie, `MAHOGANY` 1): The Journey prima,
    passo "Lake of Rage" con il Gyarados rosso; sottomissioni 6/16, 1-6 "Won",
    7-16 `??????`; intestazione 2/18 (non più 20), filtri Active 1/18, Reward
    1/18 (The Johto Pokédex), Completed 0/18; A-Z senza Johto/Kanto Badges.
  - Larghezze: la riga più lunga ("Mr. Pokémon north of Cherrygrove.") misurata con
    `gFontNarrowLatinGlyphWidths` resta dentro il footer (x=40 su 240 px).
- **Testi approvati dall'utente** (11/12, D3), così come sono nel commit.
- Palestra di Mogania: la porta (10,19) è chiusa dal pescatore (10,20,
  `FLAG_HIDE_MAHOGANY_TOWN_FATMAN`), nascosto a fine covo (`RocketHideout_B2F_hns:522`):
  Pryce viene davvero dopo il covo.
- **Handoff per la fase 3 (Sonnet 5.5)**:
  - Inserire i passi di Kanto **fra `JOURNEY_SS_TICKET` e `JOURNEY_BROCK`** (M/N
    Acqua, centrale elettrica, Snorlax) e prima di `JOURNEY_RED` (chiamata di Oak,
    Percorso 28); i testi delle palestre di Kanto e `sText_JourneyDone` sono
    provvisori. Verificare per ogni nuova condizione i riazzeramenti noti
    (`SSAqua_1F_hns`: `VAR_KANTO_ROCKET_STORY_STATE`, `VAR_MT_SILVER_STATE`,
    `VAR_OAK_MT_SILVER_CALL`, `VAR_PALLETTOWN_LABSTATE`; Sala d'Onore:
    `VAR_SSAQUA_STATE` 0): dove una var torna indietro serve una seconda condizione
    in OR con un flag più avanti (es. una medaglia di Kanto).
  - La sonda: 15 righe in coda a `src/quest_log.c` (`gJourneyProbe[3]`,
    `gJourneyCheat`) e una chiamata in testa a `OverworldCatch_Update`; lo script
    di prova scrive una lista di traguardi e confronta con l'enum letto da
    `quests.h`. Rifarla per Kanto è mezz'ora.
  - FAQ e screenshot: fase 4.

### 7.3 Fase 3, com'è stata fatta (11/12)

- **Un solo passo nuovo: `JOURNEY_SS_AQUA`** ("Sail on the S.S. Aqua from Olivine
  Port to reach Kanto.", immagine marinaio) fra `JOURNEY_SS_TICKET` e `JOURNEY_BROCK`.
  Fatto = `VAR_VERMILION_CITY_STATE` ≥ 1: lo scrive solo lo sbarco
  (`SSAqua_1F_hns`, `LeaveBoat`) e nessuno lo abbassa (grep su `data/`); non
  `VAR_SSAQUA_STATE`, che la prima Sala d'Onore riporta a 0.
- **Passi che il §3.2 prevedeva e che non ci sono, e perché** (D2: solo gli eventi
  obbligatori; con "primo non fatto" un passo facoltativo resterebbe in testa per
  sempre a chi lo salta):
  - **Centrale di Percorso 10 / Rocket / Machine Part**
    (`VAR_KANTO_ROCKET_STORY_STATE` 1-7): `FLAG_RETURNED_MACHINE_PART` serve solo a
    testi di NPC e al porto di Aranciopoli per tornare a Johto; la guardia di
    Zafferanopoli (`Gate_SaffronCity_Route6`) parla soltanto. Nessuna palestra lo chiede.
  - **Snorlax di Vermilion**: Zafferanopoli e Celestopoli si raggiungono dalla
    Via 6 senza svegliarlo.
  - **Chiamata di Oak / Percorso 28**: scena automatica in `ViridianCity_hns`;
    Monte Argento non la controlla.
  Se l'utente vuole la centrale come passo, va **dopo** le palestre o come
  sottomissione: davanti bloccherebbe le otto medaglie.
- **`FLAG_DEFEATED_RED` chiude il libro** (`GetJourneyProgress`, in testa): lo sbarco
  rimette a zero i flag delle medaglie 9-16 (`SSAqua_1F_hns`), quindi senza questa
  riga una seconda traversata farebbe tornare il passo a Brock. ~~La seconda vittoria
  alla Lega non tocca nessuna var del libro~~: **falso**, `SetGameClearFlags` abbassa
  `FLAG_HIDE_SUDOWOODO` (vedi §7.4, `/pr-review`).
- **Verificato** (mGBA, 11/12; ROM 95,46 %): ROM usa-e-getta con una tabella di 20
  scenari eseguita da `AgbMain` (flag e var scritti, passo letto da
  `QuestLog_GetProgress`, risultati in EWRAM letti con GDB): **20/20** col passo atteso:
  ticket 10 → `SS_TICKET`, 11 → `SS_AQUA`; `VAR_SSAQUA_STATE` 7 da sola non basta;
  sbarco → Brock; Sala d'Onore (`SSAQUA` 0, `LEAGUE` 1) non sposta nulla; ordine
  libero delle otto palestre (Surge prima di Brock → resta Brock), Janine/Sabrina,
  Blu a Cannella → Viridian (variante) → Red; Red sconfitto → completata, anche
  con le medaglie 9-16 azzerate (seconda traversata) e con Red e nient'altro.
  **Libro vero** (arrivato il `.sav` dell'utente, `Mark`, 6 medaglie): ROM
  usa-e-getta con un byte in IWRAM letto da `OverworldCatch_Update` che alza le
  condizioni dei passi fino al biglietto; The Journey in testa, "Location: Olivine
  City", marinaio, le due righe del testo dentro il riquadro (la seconda finisce
  a x≈167 su 240), intestazione 2/18.
- **Testi**: `sText_JourneySsAqua` approvato dall'utente (11/12).
- **D7, la centrale entra** (posizione superata dalla §7.4: ora è obbligatoria e sta dopo lo sbarco) (utente 11/12, dopo la consegna: "centrale mettila";
  Snorlax e telefonata no). Cinque passi `JOURNEY_POWER_PLANT` (stato ≥ 2: direttore,
  poi il poliziotto all'uscita, che scatta da solo), `CERULEAN_GYM` (≥ 3), `ROUTE_24`
  (≥ 5, recluta battuta), `MACHINE_PART` (≥ 6), `RETURN_PART` (≥ 7 o
  `FLAG_RETURNED_MACHINE_PART`). **In fondo alla lista, prima di Red**, così chi la
  salta vede le palestre e Blue; una volta parlato col direttore (stato ≠ 0)
  `GetJourneyProgress` la porta davanti alle palestre finché non è chiusa.
  Testi proposti (da approvare): "The Route 10 Power Plant has / lost power. See the
  manager.", "A shady character was seen in / Cerulean. Check the Gym!", "The Rocket
  ran north. Catch / him on Route 24.", "The Machine Part is hidden in / the Cerulean
  Gym. Find it!", "Bring the Machine Part back to / the Power Plant manager.".
  Sonda rifatta: **28 casi, 27 attesi**; l'unico diverso era un caso scritto male
  (flag della parte restituita con lo stato a 5: in gioco i due si alzano insieme,
  `ManagerCheckPart`). Coperti: centrale iniziata a metà palestre → passa davanti e
  poi si torna a Surge; 15 medaglie senza centrale → Blue, non la centrale; 16 → la
  centrale prima di Red. Screenshot col `.sav` dell'utente del testo più lungo
  ("Bring the Machine Part back to", fine a x≈177 su 240).
- **Handoff per la fase 4 (Opus 5.5)**: `CHANGELOG.md` ha già la riga di The Journey
  aggiornata (non più "Kanto ancora grezzo"); mancano FAQ (`docs/plus/FAQ.md`),
  `/code-review` medio sull'intero diff e il libro aperto in tutti e due i temi
  **col `.srm` dell'utente** (serve). Controllare che il testo del passo `SS_AQUA`
  e della centrale (visti in chiaro) si vedano anche nel tema scuro; testi della
  centrale da far approvare se non è già successo. `QUEST_BOOK_TEST_QUESTS` a 0.

### 7.4 Fase 4, com'è stata fatta (11/12)

- Fatta nella stessa sessione della 3 e sullo stesso branch (PR #171, che copre
  3 e 4). Testi della centrale approvati dall'utente.
- **`/code-review` medio sull'intero diff** (`origin/master...HEAD`), quattro rilievi:
  - **importante, vero**: la centrale **non è facoltativa**. Misty ha
    `FLAG_HIDE_CERULEAN_GYM_TRAINERS`, che lo sbarco alza e solo l'appuntamento al
    Percorso 25 abbassa (`Route25_hns`, `Route25_EventScript_Misty`); il trigger vuole
    `VAR_CERULEAN_CITY_STATE` 2, scritta solo dal pezzo reso
    (`Route10_PowerPlantBackRoom_hns:45`). Senza centrale niente Misty, niente Blue,
    niente Red: la fase 3 aveva letto le guardie di Zafferanopoli e non gli oggetti
    nascosti delle palestre. Controllati gli altri sei capi (Brock, Surge, Erika,
    Janine, Sabrina senza flag; Blaine e Blue rimessi dallo sbarco e da Cinnabar).
    **Fix**: centrale subito dopo lo sbarco, prima di Brock, più `JOURNEY_MISTY_DATE`
    ("Misty isn't at her Gym. Look / for her on Route 25.", `VAR_CERULEAN_CITY_STATE`
    ≥ 3 o la medaglia 10); tolto lo spostamento "in fondo / portata avanti" della fase 3.
    Testo approvato dall'utente (11/12).
  - nit, lasciato: con lo stato a 1 (direttore appena sentito, poliziotto non ancora)
    il passo dice ancora "See the manager". Lo stato 1 dura fino all'uscita: il
    trigger del poliziotto è sulla porta (`Route10_PowerPlantEntrance_hns`, coord con
    var 1) e da un edificio non si vola né si scava. Cambiare voleva toccare un testo approvato.
  - nit, corretto nella FAQ: "saltato, il libro passa al successivo" era falso (resta
    il primo non fatto).
  - nit, corretto nella FAQ: una preferita su Johto/Kanto Badges si perde (gli id 0 e 1
    non sono più elencati); spostarla su The Journey non vale una migrazione.
- **Verificato** (mGBA, 11/12; ROM 95,47 %, sotto il 98 %):
  - sonda in `AgbMain` rifatta sull'ordine nuovo: **26/26** (sbarco → centrale anche
    con medaglie di Kanto già prese; stato 1 → centrale; 2-7; pezzo reso
    → Percorso 25; poi Misty, Erika, Janine, Sabrina, Blaine, Blue a Cannella →
    Viridian, Red; Red → completa anche con le medaglie azzerate; la medaglia 10 basta
    per il Percorso 25).
  - **libro col `.sav` dell'utente nei due temi** (il salvataggio ha il tema scuro:
    `darkUi` è il byte 47 di SaveBlock3, bit 0x04, ricavato compilando una `const
    struct`): stato vero (passo "Lake of Rage") in scuro e in chiaro; con la storia
    forzata fino al pezzo reso, "Misty isn't at her Gym" in chiaro e in scuro, testo
    dentro il riquadro. Il `.sav` non è stato riscritto (nessun salvataggio in gioco).
- **Chiusura del piano** (CLAUDE.md §10): dopo il merge di #171 in `plan/story-quests`,
  PR `plan/story-quests` → `master` con CI verde, `/pr-review` sull'intero diff e ROM
  del branch del piano; merge con merge commit, lo fa l'utente.
- **`/pr-review` della #171** (PR segnata pronta dall'utente; diff `plan/story-quests...HEAD`
  su 8c1b2dfe):
  - **importante, vero**: la Sala d'Onore da Campione di Kanto
    (`PokemonLeague_HallOfFame_hns`, `SetGameClearFlags`) fa `clearflag
    FLAG_HIDE_SUDOWOODO` per far ricomparire Sudowoodo, e il libro tornava a "Route
    36". Fix: `JOURNEY_SUDOWOODO` accetta anche `FLAG_IS_CHAMPION`. Sonda: tutto fatto
    tranne Red, poi la Sala d'Onore di Kanto → **Red con la correzione, Sudowoodo
    senza** (stessa sonda sulla build senza il fix).
  - Controllo a tappeto (script che fa `clearflag` di un flag letto dal libro o
    `setvar` di una sua var a un valore più basso): gli altri casi sono inizializzazioni
    alla prima visita di una città (Violapoli, Fiordoropoli, Amarantopoli, Mogania,
    casa del giocatore), che vengono prima del passo che leggono, e lo sbarco (già coperto).
  - nit corretti: ordine dei passi di Kanto nel CHANGELOG; §7.3 corretta qui sopra; nella
    regola rimessa la trappola della cache (`RebuildListOn`) tolta per stare negli 8 KB.

