# Piano: missioni di storia nel quest book

**Stato (11/12): piano scritto, nessuna fase fatta. Prima della fase 1
serve l'ordine scelto dall'utente nell'artifact "Ordine del quest book"
(§2, D6). Branch: `plan/story-quests` (lo crea la prima `/next-phase` se
manca).**

Missioni nuove, non un port. Prima di toccare il codice leggere
`.claude/rules/quest_book.md`, la ricetta `/add-quest` e
`docs/plans/side-quests.md` §2 (D1, regola dei dialoghi).

## 1. Cosa si fa

Tre cose nel quest book, in quest'ordine:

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
   dalle var e dai flag che la storia di HnS già scrive.
3. **I vecchi Superquattro**: quattro missioni piccole, una per Lorelei,
   Bruno, Agatha e Lance (la Lega di Kanto di Rosso/Blu), che si aprono
   dopo le 16 medaglie e finiscono ognuna con una lotta contro di loro con
   la squadra classica potenziata.

## 2. Decisioni prese

Risposte dell'utente (10-11/12).

| # | Decisione |
| --- | --- |
| D1 | **The Journey arriva fino a Red** (Monte Argento). La trama di Sinjoh/Arceus (`VAR_SINJOH_STORYLINE`, 13 stati) resta fuori: è opzionale. |
| D2 | **Passi approfonditi vanno bene** (utente): un passo per evento obbligatorio, non uno per città. Gli eventi facoltativi (Rovine d'Alfa, Suicune, Monte Luna, Pozzo dei Desideri...) non sono passi. |
| D3 | **Missioni dei Superquattro aperte dopo le 16 medaglie**: soglia = `FLAG_BADGE16_GET` (Blue, stessa soglia della chiamata di Oak per il Monte Argento). |
| D4 | **Squadre "classiche potenziate"**: le specie della loro squadra di Rosso/Blu/FRLG (riferimento nel repo: `src/data/trainers_frlg.party`), con mosse, strumenti, nature e livelli da post-game. |
| D5 | **L'ordine di storia sostituisce l'ordine id** (il tasto alterna A-Z e storia). Gli id restano quelli di oggi: **niente migrazione** (gli id indicizzano i bit salvati di preferite e "NEW"). |
| D6 | **L'ordine lo sceglie l'utente** nell'artifact [Ordine del quest book](https://claude.ai/artifact/56Ny4usYdDooMYWjo6vXUm) e lo incolla in chat. La proposta di partenza dell'artifact è per apertura possibile (The Journey prima, poi Johto, Kanto, post-game). |
| D7 | Testi del libro e dialoghi: **regola D1 di `side-quests.md`**. La sessione propone i testi in inglese, l'utente approva o riscrive. |

**Da decidere con l'utente nella fase 4** (prima del codice dei
Superquattro): luogo e piccola trama di ognuno, premi, se Bruno e Lance
(ancora in carica nella Lega di HnS) si presentano come "rivincita con la
squadra della vecchia Lega". Proposta di partenza in §3.4.

## 3. Fatti verificati

### 3.1 Quest book (11/12, `master` 5aaefb67)

- `numSteps` e `step` sono `u8` (`include/quest_log.h:13`, `:46`): fino a
  255 passi. Il passo di una missione `QUEST_SOURCE_FUNC` è calcolato,
  **non salvato**: nessun limite di salvataggio sui passi. `QuestLog_GetProgress`
  (`src/quest_log.c:122`) taglia il passo a `numSteps - 1`.
- Salvataggio del libro: `QUEST_SAVE_MAX_QUESTS 48` (`include/constants/quests.h`),
  oggi `QUEST_COUNT 19`: 5 missioni nuove (24) ci stanno senza toccare la struct.
- Ordine della lista: `QuestComesBefore` (`src/quest_book.c:472`):
  preferite prima, poi A-Z (le bloccate in fondo) se `sBook->alpha`,
  altrimenti `a < b` sugli id. **Il punto da cambiare è il `return a < b`
  finale**: una tabella `sQuestStoryOrder[QUEST_COUNT]` (rango per id) in
  `src/data/quests.h`, con `STATIC_ASSERT` che copra tutti gli id una volta.
  Il tasto è a `src/quest_book.c:1013` (`sBook->alpha ^= TRUE`);
  l'ordine non A-Z non ha etichetta (l'intestazione aggiunge solo " A-Z",
  `sText_AlphaSuffix`, `:163`): nessun testo da cambiare.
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

### 3.3 Superquattro: cosa c'è già (11/12)

- Sprite in campo nella ROM: `OBJ_EVENT_GFX_LORELEI`, `OBJ_EVENT_GFX_AGATHA`
  (grafica FRLG, `include/constants/event_objects.h:328-330`, puntatori in
  `object_event_graphics_info_pointers.h:875-877`), `OBJ_EVENT_GFX_BRUNO_HNS`,
  `OBJ_EVENT_GFX_LANCE_HNS`. **Da guardare** se lo stile FRLG di Lorelei e
  Agatha stona accanto agli sprite HnS (render, CLAUDE.md §2).
- Ritratti in lotta: `TRAINER_PIC_FRONT_ELITE_FOUR_LORELEI_FRLG`,
  `..._AGATHA_FRLG` (`include/constants/trainers.h:154-156`, grafica in
  ROM); Bruno e Lance hanno i loro di HnS.
- Allenatori: `TRAINERS_COUNT_HNS` 676, `MAX_TRAINERS_COUNT_HNS` 864
  (`opponents_hns.h:708-709`): **4 id nuovi da 676** senza toccare il
  salvataggio. Da verificare che i flag "allenatore battuto" di quegli id
  siano a zero in un `.sav` vecchio (come fatto per i Rocket, 661+).
- Flag liberi e già a zero: **0x4D4-0x4FF** (44, `save.md`, passo 17).
- Bruno (`TRAINER_BRUNO_*_HNS`) e Lance (`TRAINER_LANCE_*_HNS`) sono
  ancora nella Lega di HnS, con rivincite `*_POSTOBC_HNS`.
- Mappe: HnS **non** ha le Isole Sevii (casa di Lorelei a Four Island in
  FRLG): niente mappe nuove, si usano mappe di Kanto/Johto esistenti.

### 3.4 Lore e proposta di partenza (da approvare in fase 4)

Fonte: Bulbapedia, [Agatha](https://bulbapedia.bulbagarden.net/wiki/Agatha)
e [History of the Pokémon world](https://bulbapedia.bulbagarden.net/wiki/History_of_the_Pok%C3%A9mon_world)
(letta il 11/12): dopo Rosso/Blu Lorelei torna a casa a Four Island e
Agatha lascia la Lega senza spiegazioni in gioco; l'unico indizio è una
vecchia foto **in casa di Kurt** con Agatha, Oak e Kurt giovani (da
verificare se la casa di Kurt in HnS la mostra). Bruno resta nella Lega,
Lance ne diventa il Campione.

| Chi | Luogo proposto | Trama corta (2-3 passi) |
| --- | --- | --- |
| Lorelei (Ghiaccio) | Isole Spumarine | in visita a Kanto; chiede di vedere qualcosa legato al ghiaccio dell'isola, poi la lotta |
| Bruno (Lotta) | Galleria Roccia o Dojo di Zafferanopoli | si allena "come ai tempi della vecchia Lega"; prova di forza, poi la lotta |
| Agatha (Spettro) | Lavandonia | aggancio dalla foto di Kurt; ricordi di Oak, poi la lotta |
| Lance (Drago) | Tana del Drago o Lago d'Ira | rivincita con la squadra di quando era nei Superquattro |

## 4. Spazio misurato

- **ROM**: CI di `master` 5aaefb67 (11/12): 32 031 380 su 33 554 432 byte
  (**95,46 %**), 1 523 052 liberi; dalla soglia d'avviso del 98 % mancano
  ~852 KB. Le quattro squadre e i testi (decine di KB al massimo) non
  preoccupano; uno sprite nuovo sì, ma non ne servono.
- **Salvataggio**: The Journey e l'ordine di storia **nessun byte**. I
  Superquattro: flag dalla riserva 0x4D4-0x4FF (stima 3-4 per missione) e
  i flag "battuto" dei 4 id nuovi (già nella tabella dei 864).

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Ordine di storia** (D5, D6): `sQuestStoryOrder` con `STATIC_ASSERT`, `QuestComesBefore`, etichetta del tasto; posto già riservato agli id nuovi in fondo | **Sonnet 5.5** | build verde; screenshot del libro: ordine di storia, A-Z invariato, preferite sempre in cima, filtri per stato; un `.sav` vecchio apre con preferite e "NEW" sulle stesse missioni. **Utile il `.srm`** (molte missioni aperte) |
| 2 | **The Journey, Johto** (D1, D2, D7): conferma della tabella §3.2 fino a "Campione" (traguardi che non tornano indietro), `QUEST_JOURNEY` (id 19) come `QUEST_SOURCE_FUNC`, testi approvati dall'utente, immagine per passo (NPC o oggetto) | **Opus 5.5** | build verde; per ogni traguardo: var/flag scritti in mGBA (`vars` SB1 +6844, `flags` +6540) → passo atteso nel libro, tabella dei risultati nel piano; il `.srm` dell'utente mostra il passo giusto. **Serve il `.srm`** |
| 3 | **The Journey, Kanto e Monte Argento**: passi dalla M/N Acqua a Red, compresi i riazzeramenti della Sala d'Onore e dello sbarco; testo `done` | **Sonnet 5.5** | build verde; le stesse prove della 2 sui traguardi di Kanto, più: dopo la seconda vittoria alla Lega e dopo lo sbarco il passo non torna indietro |
| 4 | **Superquattro: progetto con l'utente** (niente codice): luogo, trama, premi, dialoghi (D7) e squadre (D4) di tutti e quattro; render degli sprite FRLG di Lorelei e Agatha accanto a uno HnS | **Sonnet 5.5** | §2 aggiornato con le scelte; dialoghi e squadre scritti nel piano; immagine dello sprite guardata |
| 5 | **Superquattro: fondamenta + Lorelei e Agatha**: id allenatori 676-677, squadre, flag dalla riserva, `QUEST_E4_*` (id 20-23) nel libro e nell'ordine di storia, script e NPC nelle mappe, punti esclamativi (`side_quest_marks.c`) | **Sonnet 5.5** | build verde; in emulatore con 16 medaglie (debug): missione bloccata prima, aperta dopo, lotta vinta → completata, premio una volta; un `.sav` vecchio legge i flag nuovi a zero |
| 6 | **Bruno e Lance** | **Sonnet 5.5** | come la 5 per i due nuovi; nessuna interferenza con le lotte della Lega di HnS (Bruno e Lance in Lega invariati) |
| 7 | **Documenti e revisione finale**: `CHANGELOG.md`, `quest_book.md`, FAQ, `SOULGOLD_PORT_REPORT.md` se serve; `/code-review` medio sull'intero diff; ROM consegnata | **Opus 5.5** | CI verde, ROM sotto il 98 %; il libro aperto in tutti e due i temi col `.srm` dell'utente. **Serve il `.srm`** |

## 6. Scartato, e perché

- **The Journey con stato proprio salvato** (`QUEST_SOURCE_OWN` o var
  nuova): la storia scrive già tutto quello che serve, e uno stato a parte
  andrebbe tenuto in pari con ogni script.
- **Cambiare gli id per riordinare**: gli id indicizzano i bit salvati di
  preferite e "NEW" (`constants/quests.h`): riordinarli sposterebbe quei
  bit sulle missioni sbagliate nei salvataggi esistenti.
- **Sinjoh/Arceus nel Journey**: opzionale (D1); se serve, una missione a sé.
- **Mappe nuove per Lorelei** (Four Island): spazio e lavoro sproporzionati
  per una missione piccola.
