# Piano: missione della storia nel quest book

**Stato (11/12): fase 1 fatta (ordine di storia); restano le fasi 2-4.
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
