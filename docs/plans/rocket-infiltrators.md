# Piano: Rocket infiltrati a Kanto

**Stato (10/12): fasi 1-8 fatte (fondamenta, sprite di Bellocchio, scena + recluta prototipo, reclute 2-8, reclute 9-15 + premi, quest book, documenti, revisione finale col `.sav` dell'utente). Dialoghi scritti e approvati dall'utente (D14, 50 agenti). **Chiuso**: PR di chiusura #161 (`plan/rocket-infiltrators` → `master`) unita con merge commit, dopo la review e le correzioni di #162. Branch: `plan/rocket-infiltrators` (non serve più).**

Missione nuova, non un port. Prima di toccare il codice leggere
`.claude/rules/quest_book.md`, la ricetta `/add-quest` e
`docs/plans/side-quests.md` §2 (D1, regola dei dialoghi).

## 1. Cosa si fa

Dopo lo scioglimento alla Torre Radio, quindici reclute del Team Rocket si
sono infiltrate nella società di Kanto per destabilizzarla dall'interno.
All'esterno non si distinguono: hanno lo sprite di un NPC qualunque.

- **Bellocchio** (Looker) ti ferma appena arrivi a **Lavandonia** e ti dà la
  missione.
- Da quel momento compaiono **15 NPC in più** fra città e percorsi di Kanto
  (solo mappe `_hns`). Se ci parli li smascheri: ti sfidano.
- Vinta la lotta, **Bellocchio si materializza vicino**, due battute, e il suo
  **Abra lo teletrasporta via** con la recluta. Quell'NPC non si vede più.
- Alla **5ª, 10ª e 15ª** recluta battuta Bellocchio ti dà le pepite.
- Voce nel quest book con 15 sottomissioni: il **luogo** di ognuna si vede
  come indizio anche prima di smascherarla.

## 2. Decisioni prese

Risposte dell'utente (09/12).

| # | Decisione |
| --- | --- |
| D1 | **15 reclute**, classe `TRAINER_CLASS_TEAM_ROCKET_HNS`, sparse fra città e percorsi di Kanto, solo mappe `_hns`. |
| D2 | **Nessun cambio di sprite** allo smascheramento: lo smascheramento è fatto dal testo, dal `!`, dalla musica Rocket (`TRAINER_ENCOUNTER_MUSIC_ROCKET`) e dalla foto della lotta (`TRAINER_PIC_FRONT_ROCKET_GRUNT_M/F_HNS`). |
| D3 | Missione data da **Bellocchio appena arrivi a Lavandonia**. Le 15 reclute esistono solo da quel momento. |
| D4 | Dopo ogni vittoria: Bellocchio compare vicino, due battute, teletrasporto con l'**Abra**, la recluta sparisce **per sempre**. |
| D5 | Premi da Bellocchio subito, ai blocchi di 5: **5 → Pepita ×2, 10 → Pepita ×3, 15 → Maxipepita ×2** (`ITEM_NUGGET`, `ITEM_BIG_NUGGET`). |
| D6 | **TcloneR escluso**: i Pokémon delle reclute non si catturano e non contano. |
| D7 | **Sprite di Bellocchio importato** (stile Gen 4, da Platino: in HGSS non esiste). |
| D8 | **Livelli come gli altri allenatori di Kanto** (fascia 55-60, §3); il level scaling li tratta come chiunque altro. |
| D9 | **Indizi**: 15 sottomissioni nel quest book con il **nome del luogo visibile** anche da non fatte. |
| D10 | **Dialoghi li scrive l'utente**, con la stessa regola di `side-quests.md` D1: la sessione elenca i dialoghi che servono (NPC, mappa, situazione completa, condizione), l'utente li scrive, la sessione li impagina e propone la traduzione in inglese. |

| D11 | **Squadre varie, non il solito Rocket a tema veleno** (Raticate, Weezing, Arbok, Golbat, Muk...): ogni recluta ha un roster diverso dalle altre, anche di tipi diversi (decisione dell'utente, 09/12). Le specie dei segnaposto della fase 1 non vincolano. |
| D12 | **Condizione di partenza confermata**: la missione parte da **Campione** (dopo la Lega), come nel quest book per Kanto. |
| D13 | **Luoghi confermati** (09/12), vedi sotto. **Dialoghi più avanti**: fino ad allora restano i segnaposto inglesi (`TODO(dialoghi)`), la fase 4 non li aspetta. |

Luoghi delle 15 reclute, **confermati dall'utente il 09/12**: Biancavilla, Smeraldopoli, Plumbeopoli, Celestopoli,
Aranciopoli, Azzurropoli, Zafferanopoli, Fucsiapoli, Isola Cannella (9
città, Lavandonia esclusa: c'è Bellocchio); Percorsi 2, 5, 11, 15, 22, 25
(6 percorsi). Il Percorso 11 ha già la recluta 1 (prototipo, fase 3).

## 3. Fatti verificati

Verificati il 09/12 su `ccr-12e67237-90nm50` (= `master` cc83c78).

**Team Rocket a Kanto oggi.** Compare solo nella storia del Pezzo del
Generatore: `VAR_KANTO_ROCKET_STORY_STATE` 0-7, Centrale
(`Route10_PowerPlantBackRoom_hns/scripts.inc:8-43`), Palestra di Celestopoli
(`CeruleanCity_Gym_hns/scripts.inc:6-40`), lotta sul Percorso 24
(`Route24_hns/scripts.inc:79`, `trainerbattle_no_intro TRAINER_GRUNT_31_HNS`).
Le mappe `*_Frlg` con i Rocket (Silph, Torre Pokémon, Covo) non sono di HnS.
`trainerbattle_no_intro` è il modello per la lotta dopo il dialogo di
smascheramento.

**Allenatori.** `TRAINERS_COUNT_HNS` 661 e `MAX_TRAINERS_COUNT_HNS` 864
(`include/constants/opponents_hns.h:689-690`): le reclute prendono gli id
**661-675** e il conteggio diventa 676. Ultimi aggiunti: Red's Path 653-660
(stesso file, :680), squadre in `src/data/trainers_hns.party` (in fondo).
Livelli di riferimento a Kanto: `TRAINER_OWEN_HNS` (Percorso 11) Lv 55,
`TRAINER_DEAN_HNS` (Percorso 9) Lv 56-57, `TRAINER_COLETTE_HNS` (Percorso 15)
Lv 60.

**TcloneR: la trappola della build.** `src/tcloner.c:43`:
`STATIC_ASSERT(TRAINERS_COUNT <= TCLONER_TRAINER_FLAGS_BYTES * 8, ...)` con 83
byte, cioè 664 bit: **676 allenatori non compilano**. Visto che D6 li esclude,
**non serve allargare il bitfield né migrare il salvataggio**:
- `TClonerRecordCatch` scarta già gli id fuori dal bitfield (`tcloner.c:55`,
  `trainerId >= TCLONER_TRAINER_FLAGS_BYTES * 8`);
- l'esclusione va in `CanCatchTrainerMon` (`src/battle_util.c:10974`), accanto a
  `IsRedsPathTrainer` (stesso schema: `IsRocketInfiltratorTrainer`);
- l'assert va ristretto agli allenatori **catturabili** (gli id sotto 661),
  con un commento che dica perché.

**Visibilità senza flag nuovi.** Ogni recluta ha il flag di allenatore
battuto (`TRAINER_FLAGS_START + id`, spazio dimensionato su
`MAX_TRAINERS_COUNT` 864). Proposta per la fase 3: oggetto con un
`FLAG_TEMP_*` libero nella mappa, impostato in `ON_TRANSITION` se la missione
non è accettata **o** la recluta è battuta. Gli `ON_TRANSITION` girano prima
che gli oggetti nascano. **Da verificare sul `.srm` dell'utente** che i flag
degli allenatori 661-675 leggano zero (nessuno li ha mai scritti, ma non è
dimostrato).

**Flag della missione.** Liberi e già a zero: **0x4CF-0x4FF** (49 flag,
`.claude/rules/save.md:31`, azzerati dal passo 17). Servono 4 flag: missione
accettata + 3 premi. **Nessun campo nuovo nel salvataggio.**

**Lavandonia** (`data/maps/LavenderTown_hns`): `ON_TRANSITION` imposta solo
`FLAG_VISITED_LAVENDER_TOWN`; nessun `coord_event`; **19 oggetti**, di cui 9
Pokémon notturni (`FLAG_NIGHT_POKEMON`) e 6 luci. Attenzione al limite di
oggetti attivi (16) di notte e alle comparse dell'OWE (`overworld_encounters.md`):
ogni oggetto nuovo nelle 15 mappe va contato.

**Sprite.** Nessun Bellocchio nel repo (né grafica né `OBJ_EVENT_GFX_*`).
L'Abra si fa con `OBJ_EVENT_GFX_SPECIES(ABRA)` (macro a
`include/constants/event_objects.h:618`, usata nelle mappe `_hns`, es.
`AkalaIsle_hns`). Le reclute usano sprite HnS già esistenti
(`OBJ_EVENT_GFX_MAN_HNS`, `WOMAN_1..3_HNS`, `GENTLEMAN_HNS`...). **Non esiste
una macro per cambiare la grafica di un oggetto** (`setobjectgraphics` assente
in `asm/macros/event.inc`): Bellocchio e Abra vanno messi come oggetti
nascosti in ogni mappa e mostrati con `addobject`/`removeobject`.

**Quest book.** `QUEST_COUNT` 20 su `QUEST_SAVE_MAX_QUESTS` 48
(`include/constants/quests.h:42,58`). Lo stato si ricava dai flag degli
allenatori (`QUEST_SOURCE_FUNC`, come Red's Path con `HasTrainerBeenFought`):
nessuno slot proprio. **Una sottomissione non fatta oggi mostra `??????`**
(`src/quest_book.c:550-560`, `BuildSubquestRowName`): per D9 serve una piccola
modifica (un campo della missione che mostra il nome anche da non fatta).
Nomi di missione entro ~20 caratteri, footer entro due righe
(`quest_book.md`, sezione Testi). Kanto nel libro si sblocca con
`FLAG_IS_CHAMPION`.

## 4. Spazio misurato

- **ROM**: 31.974.132 di 33.554.432 byte (**95,29 %**, 1.580.300 liberi),
  CI `build.yml` run 48254138697 su `master` a463cdc (09/12). Uno sprite OW,
  15 squadre e i testi valgono qualche decina di KB: nessun rischio di
  superare il 98 %.
- **Salvataggio**: **zero byte nuovi**. Flag da 0x4CF-0x4FF, flag degli
  allenatori già allocati fino a 864, quest book a `QUEST_SOURCE_FUNC`.
  Niente passo in `LoadGameSave`.
- **VRAM/palette**: uno sprite in più (Bellocchio) e l'Abra, presenti solo
  durante la scena. Da controllare nelle mappe piene: con `OW_GFX_COMPRESS`
  ogni oggetto tiene in VRAM tutto il suo foglio (CLAUDE.md §6). **Uno sprite
  che non si crea non deve lasciare lo script in attesa.**

Il toolchain ARM non era installato in questa sessione, quindi la misura della
ROM viene dalla CI e non da una build locale.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Fondamenta**: id 661-675 in `opponents_hns.h` (+ `TRAINERS_COUNT_HNS` 676), 15 squadre provvisorie in `trainers_hns.party`, `IsRocketInfiltratorTrainer` + esclusione in `CanCatchTrainerMon`, assert del TcloneR ristretto, 4 flag da 0x4CF | Opus 5.5 | build verde, ROM sotto il 98 %; **col `.srm` dell'utente**: flag degli allenatori 661-675 a zero (GDB), contatore TcloneR invariato; una lotta di prova (debug) con il TcloneR in borsa non permette la cattura |
| 2 | **Sprite di Bellocchio**: trovare e convertire lo sprite OW Gen 4, `OBJ_EVENT_GFX_LOOKER_HNS`, palette derivata (CLAUDE.md §2), prova dell'Abra con `OBJ_EVENT_GFX_SPECIES(ABRA)` | Sonnet 5.5 | screenshot di Bellocchio e Abra a Lavandonia di giorno e di notte, quattro direzioni e camminata; nessun `.srm` (nuova partita + debug) |
| 3 | **Bellocchio a Lavandonia + script comune + 1 recluta prototipo**: scena all'arrivo, flag di missione, `EventScript_RocketInfiltrator` (smascheramento, musica, lotta, comparsa di Bellocchio, teletrasporto, premi a 5/10/15), visibilità via `FLAG_TEMP_*` | Sonnet 5.5 | in emulatore **col `.srm` dell'utente** (partita già a Kanto): prima di Lavandonia la recluta non c'è; dopo c'è; lotta, scena, sparisce e **non ricompare dopo un salvataggio e un riavvio**; il premio dei 5 provato forzando il conteggio |
| 4 | **Reclute 2-8**: luoghi confermati dall'utente, dialoghi, squadre Lv 55-60 | Sonnet 5.5 | screenshot di ogni mappa con la recluta; oggetti attivi contati (≤ 16 con OWE e notte); una lotta completa per mappa (debug); **`.srm` dell'utente** |
| 5 | **Reclute 9-15** + premi dei 10 e dei 15 | Sonnet 5.5 | come la 4; i premi dei 10 e dei 15 arrivano (borsa piena compresa: `checkitemspace` prima di `giveitem`); **`.srm` dell'utente** |
| 6 | **Quest book**: missione a `QUEST_SOURCE_FUNC`, 15 sottomissioni col luogo visibile da non fatte (modifica a `BuildSubquestRowName`), stati sbloccata/attiva/completata | Sonnet 5.5 | screenshot del libro a 0, 7 e 15 reclute, tema chiaro e scuro; le altre missioni con sottomissioni mostrano ancora `??????` |
| 7 | **Documenti**: `CHANGELOG.md`, regola nuova `.claude/rules/rocket_infiltrators.md` (`paths:` sulle mappe e sullo script comune) con le trappole trovate, riga in CLAUDE.md §7, FAQ in `docs/plus/` | Haiku 5.5 | ogni affermazione della regola ricontrollata sul codice (file:riga); `/doc-sync` pulito |
| 8 | **Revisione finale**: `/code-review` a medium sull'intero diff di `plan/rocket-infiltrators`, le 15 reclute giocate in fila, ROM consegnata, PR `plan/rocket-infiltrators` → `master` | Opus 5.5 | CI verde, nessun punto bloccante aperto, ROM provata in emulatore **col `.srm` dell'utente** |

### 5.1 Fase 1, com'è stata fatta (09/12)

- **Id 661-675** `TRAINER_ROCKET_INFILTRATOR_1..15_HNS` (`opponents_hns.h`),
  `TRAINERS_COUNT_HNS` 676. **15 squadre provvisorie** in fondo a
  `trainers_hns.party`: 2-3 Pokémon Lv 55-60, sette M e otto F
  (`Pic: Rocket Grunt M/F Hns`, `Music: Rocket`, `AI: Check Bad Move`).
  Le specie sono segnaposto (ci sono anche Houndoom e Tyranitar): le fasi 4
  e 5 le sostituiscono. Nel `.party` i commenti sono solo `/* */` (`//`
  non è un commento lì, `trainers.party:70`).
- **`include/rocket_infiltrators.h`**: `ROCKET_INFILTRATOR_COUNT` 15,
  `IsRocketInfiltratorTrainer(id)` (stesso schema di `IsRedsPathTrainer`) e un
  `STATIC_ASSERT` sulla contiguità. Esclusione in `CanCatchTrainerMon`
  (`battle_util.c`), subito dopo Red's Path.
- **TcloneR**: l'assert di `tcloner.c` ora dice "i catturabili stanno nel
  bitfield" (`TRAINER_ROCKET_INFILTRATOR_1_HNS <= 664`) più un secondo
  assert `TRAINERS_COUNT == ultima recluta + 1`: un allenatore aggiunto
  **dopo** le reclute sarebbe catturabile e mai contato, e la build lo
  ferma. Precisazione rispetto al §3: i 664 bit coprono gli id 0-663, quindi
  661-663 ci cadrebbero dentro; non vengono mai scritti perché
  `CanCatchTrainerMon` le rifiuta prima. Nessuna migrazione.
- *(Superato dal merge di `master` della fase 8: oggi i flag sono 0x4D0-0x4D3, 0x4CF è di PokeRide, liberi 0x4D4-0x4FF.)*
- **Flag** (`flags_hns.h`, `ROCKET_INFILTRATOR_FLAGS_START` 0x4CF):
  `FLAG_ROCKET_INFILTRATORS_ACCEPTED` 0x4CF, `..._PRIZE_5/10/15`
  0x4D0-0x4D2. Liberi ora **0x4D3-0x4FF** (aggiornati `save.md` e
  `quest_book.md`). Nessun passo nuovo: il passo 17 azzera già 0x4A7-0x4FF.
- **Spazio**: ROM 31.975.508 byte, **95,29 %** (+1.376 byte rispetto alla
  misura del §4), build locale.

**Verifica** (ROM della fase, `.sav` dell'utente "plus.11", 6 medaglie,
in Johto; GDB con fifo come in `docs/claude/emulator.md`; offset compilati
con `offsetof`: flag a SB1+0x198C, var a SB1+0x1ABC, bitfield a SB2+0x28):

- dopo il caricamento: `saveVersion` 17; flag degli allenatori 661-675 **tutti
  a 0**; flag 0x4CF-0x4FF tutti a 0; `VAR_TCLONER_COUNT` 0 e bitfield vuoto
  (129 flag di allenatori accesi nel salvataggio: l'offset è quello giusto);
- TcloneR dato dal debug (`Give item` 903), `Trainers → Trainer 1: 661 →
  Try Battle`: "You are challenged by ROCKET GRUNT!", Raticate Lv 55; Poké
  Ball lanciata: **respinta**, turno restituito, Ball ancora 37. Resa, poi
  in RAM: contatore 0, bitfield vuoto, flag 661 a 0;
- **controllo**, stessa strada con `TRAINER_OWEN_HNS` (15): "Gotcha!
  ARCANINE was caught!", contatore **1**, un bit acceso. Il TcloneR quindi
  era attivo, e lo stesso percorso di debug cattura: con la recluta la
  differenza è l'esclusione. Nessun salvataggio scritto.

#### Handoff per la fase 2 (Sonnet 5.5)

- La fase 2 non dipende dal codice della 1: sprite di Bellocchio e prova
  dell'Abra, nuova partita + debug, nessun `.srm`.
- **Il `.sav` dell'utente è a 6 medaglie e in Johto**: per il cancello della
  fase 3 ("partita già a Kanto") serve un salvataggio più avanti, o si
  porta questo a Kanto da debug (flag Campione, teletrasporto). Dirlo
  all'utente all'inizio della 3.
- Le reclute si sfidano dal debug con `Trainers → Trainer 1` (il massimo è
  `TRAINERS_COUNT - 1`, quindi 661-675 ci sono); la resa vale come sconfitta
  e non accende il flag dell'allenatore.
- `IsRocketInfiltratorTrainer` sta in `include/rocket_infiltrators.h`: lo
  script comune della fase 3 e il quest book della 6 contano le battute
  leggendo i flag `TRAINER_FLAGS_START + id`, con `ROCKET_INFILTRATOR_COUNT`.

### 5.2 Fase 2, com'è stata fatta (09/12)

- **Sorgente**: il foglio di Platino "Looker Overworld Sprites (Ripped)" di
  maicerochico su DeviantArt, mandato dall'utente come PNG 256×256. È un
  ingrandimento 2× di un foglio 128×128 (4×4 frame 32×32: giù, sinistra,
  destra, su; colonne fermo, passo 1, fermo, passo 2), **con la griglia
  sfasata di un pixel**: le righe giù e su sono allineate a x dispari, le
  righe sinistra e destra a x pari. Campionare con un solo allineamento
  rompe metà dei frame (misurato: 0 blocchi 2×2 incoerenti per riga con
  l'allineamento giusto, centinaia con l'altro).
- **Formato 32×32**, non 16×32 come gli NPC di HnS: Bellocchio è largo
  19-20 px. Stesso schema degli sciatori (`SkierM_hns`): `-mwidth 4
  -mheight 4`, `gObjectEventBaseOam_32x32`, 512 byte a frame, 9 frame
  nell'ordine di HnS (giù, su, sinistra fermi; poi giù, su, sinistra in
  passo). La destra è la sinistra specchiata (verificato: nel foglio i frame
  a destra sono identici a quelli a sinistra rovesciati).
- **Palette propria** `OBJ_EVENT_PAL_TAG_LOOKER_HNS` 0x119D, come gli altri
  personaggi (Eusine, Oak di Alola). Il foglio ha 22 colori opachi: le righe
  sinistra, destra e su ne usano esattamente 15, la riga giù ne aggiunge 7
  quasi uguali (artefatti del rip, es. `(248,208,176)` accanto a
  `(248,208,184)`). Mappati sulla entry più vicina, tranne
  `(80,48,48)`, il bordo della mano sinistra nel frame giù: va su
  `(120,64,64)`, il colore dello stesso bordo della mano destra (la più
  vicina sarebbe stata il viola della cravatta). Entry 0 = il verde chiave
  delle altre palette HnS (`156,186,156`). Nessun valore preso da SG
  (Bellocchio in SG non c'è).
- **Centratura** (dalla review della PR #137): nel foglio il frame di
  fronte sta 2 px a sinistra rispetto a quello di spalle, e la sinistra
  1 px a sinistra (quindi la destra specchiata 1 px a destra): girandosi
  Bellocchio scattava di lato. Spostati i frame di fronte di +2 px e quelli
  a sinistra di +1: ora i centri sono 16, 16 e 15,5 su 32 (anche da
  specchiato). Controllato decodificando il `.4bpp` costruito (0 pixel
  diversi dal `.png`).
- **`OBJ_EVENT_GFX_LOOKER_HNS` 550**, `NUM_OBJ_EVENT_GFX` 551. **548-549 sono
  di `plan/pokeride`** (`GOLD/KRIS_RIDING_HNS`, già nel suo branch): lasciati
  vuoti qui per non toccare quel piano (decisione dell'utente, 09/12). Su
  questo branch le loro voci nella tabella dei puntatori sono `NULL` e
  nessuno le usa (controllato nella ROM: voce 550 = Bellocchio, 548-549 a 0). File:
  `graphics/object_events/pics/people/special/looker_hns.png`,
  `graphics/object_events/palettes/looker_hns.pal`.
- **Spazio**: ROM 31.980.276 byte, **95,31 %** (+4.768 rispetto alla fase 1).

**Verifica** (ROM usa-e-getta: a Lavandonia il calvo diventa Bellocchio e il
bambino un Abra `OBJ_EVENT_GFX_SPECIES(ABRA)` che gira; `map.json`
ripristinato prima del commit). Arrivato a Lavandonia con il `.sav`
dell'utente e `Utilities → Warp to map warp` (gruppo 0, mappa 36), nulla
salvato:

- **giorno** (faketime 12:00): 24 fotogrammi a 0,45 s, Bellocchio visto
  di fronte, di spalle, a sinistra e a destra, fermo e in passo; l'Abra
  gira con i suoi frame. Campionati i pixel di Bellocchio: **tutte le 15
  entry** della palette compaiono a schermo con il valore esatto a 5 bit
  (nessuna tinta di giorno, palette caricata giusta);
- **notte** (faketime 23:00): Bellocchio e Abra prendono la tinta notturna
  come gli altri oggetti, con i 9 Pokémon notturni e le 6 luci di
  Lavandonia in mappa; nessun oggetto mancante. Il menu debug `Time
  Functions` non serve (`Fake RTC` spento): l'ora si cambia solo con
  faketime.

#### Handoff per la fase 3 (Sonnet 5.5)

- **Serve un salvataggio a Kanto** (cancello della fase 3): il `.sav`
  "plus.11" è a 6 medaglie in Johto. Il warp di debug (gruppo 0, mappa 36)
  porta a Lavandonia anche da lì, ma la storia di Kanto non è sbloccata;
  chiederlo all'utente all'inizio.
- **Merge con pokeride** (chi arriva su `master` per secondo): l'unico
  conflitto di codice è la riga di `NUM_OBJ_EVENT_GFX` in
  `include/constants/event_objects.h` (provato con un merge di prova su
  `origin/plan/pokeride`; l'altro è la riga dell'indice dei piani). Si
  risolve tenendo 548-549 di pokeride, 550 di Bellocchio, `NUM` 551, e
  togliendo il commento "548-549 left free". **Pokeride non va toccato.**
- **Gli id grafici "variabili" si sono spostati**:
  `OBJ_EVENT_GFX_VARS` è `NUM_OBJ_EVENT_GFX + 1`. Un salvataggio fatto in
  una mappa con un oggetto `OBJ_EVENT_GFX_VAR_*` (Akala, stanze del Fronte
  Lotta) mostra la grafica sbagliata fino al primo cambio di mappa, perché
  al Continua i template vengono dal salvataggio
  (`CB2_ContinueSavedGame` non chiama `LoadObjEventTemplatesFromHeader`).
  Qui di tre (548-550), e restano tre anche dopo il merge con pokeride. Stesso
  effetto già avuto con Oak di Alola (547): non migrato, cosmetico (review
  della PR #137: solo un oggetto che ricompare dal template prima di un
  warp, il totem di Akala). Non aggiungere altri id grafici senza dirlo.
- Bellocchio è 32×32: in un passaggio stretto occupa la sua casella ma
  disegna mezza casella a destra e a sinistra (come gli sciatori).
- Abra: `OBJ_EVENT_GFX_SPECIES(ABRA)` funziona già, nessun codice. Il
  teletrasporto della fase 3 è un effetto/script, non una grafica.

### 5.3 Fase 3, com'è stata fatta (09/12)

- **Script comune** `data/scripts/rocket_infiltrators.inc` (solo `IS_HNS`,
  incluso in `event_scripts.s`) + due macro in `asm/macros/event.inc`:
  `rocket_infiltrator_transition <trainer>` (da mettere nell'`OnTransition`
  della mappa) e `rocket_infiltrator_npc <trainer>, <recruit>, <looker>,
  <abra>, <testo visto>, <testo sconfitto>` (corpo dello script della
  recluta). Una recluta nuova = 1 macro + 2 testi + 3 oggetti in fondo a
  `object_events` (recluta, Bellocchio, Abra) con `local_id`.
- **Flusso**: `!` (`SE_PIN`), musica `MUS_HG_ENCOUNTER_ROCKET`, testo,
  `trainerbattle_no_intro`, poi `RocketInfiltrator_EventScript_Beaten`:
  Bellocchio e l'Abra compaiono (`SE_WARP_IN`) su **caselle libere vicino al
  giocatore**, si girano verso di lui, dialogo, premi, "ABRA, TELEPORT!",
  giro su sé stessi (`SE_WARP_OUT`) e `removeobject` di tutti e tre. Senza
  posto libero la recluta sparisce e basta (i premi aspettano la prossima).
  Premi: per ogni blocco `conteggio >= N && flag premio spento &&
  checkitemspace`; con la borsa piena il flag resta spento e riprova alla
  recluta dopo.
- **Visibilità, nessun flag per recluta**: due **flag temp uguali in tutte
  le mappe**, `FLAG_TEMP_ROCKET_HELPERS` (`FLAG_TEMP_F`: Bellocchio + Abra) e
  `FLAG_TEMP_ROCKET_RECRUIT` (`FLAG_TEMP_10`: la recluta). Vanno messi nel
  campo `flag` degli oggetti; l'`OnTransition` li accende sempre e spegne
  quello della recluta solo se la missione è accettata e il suo flag di
  allenatore è spento. **`FLAG_TEMP_11-1F` sono i flag "ostacolo"**
  (`SetHideObstacleFlag`, `event_object_movement.c:1617`), `FLAG_TEMP_E` è il
  follower: F e 10 sono gli unici liberi (10 lo usano solo due grotte).
- **`src/rocket_infiltrators.c`**, tre special: `FindFreeTiles` (anello 1 poi
  2 attorno al giocatore: collisione, elevazione, acqua, porta, oggetti attivi;
  Bellocchio sulla più vicina, l'Abra sulla più vicina a lui; `VAR_RESULT` =
  0-2), `TurnToward` (`VAR_0x8004` = local id), `CountBeaten`.
- **Lavandonia**: `OnTransition` accende `VAR_TEMP_0` se `FLAG_IS_CHAMPION` e
  missione non accettata; `OnFrame` → `LavenderTown_EventScript_LookerMission`
  (stessa scena, imposta `FLAG_ROCKET_INFILTRATORS_ACCEPTED`). Senza posto
  non succede nulla e riprova all'ingresso dopo. **Condizione di arrivo =
  campione**: è la stessa del quest book per Kanto (`quest_book.md`); da
  rivedere se l'utente vuole altro.
- **Recluta prototipo**: `TRAINER_ROCKET_INFILTRATOR_1_HNS` sul **Percorso
  11**, a (26,19), sprite `OBJ_EVENT_GFX_MAN_HNS`. **Provvisoria**: le fasi
  4-5 decidono i luoghi.
- **Testi segnaposto in inglese** (D10: li scrive l'utente), marcati
  `TODO(dialoghi)` nei sorgenti. Elenco dei dialoghi che servono al §
  "Dialoghi da scrivere" sotto.

**Trappole trovate (da portare nella regola in fase 7)**

- **`setobjectxyperm`/`getplayerxy` lavorano in coordinate di mappa, gli
  `ObjectEvent` e `MapGrid*` in coordinate con `MAP_OFFSET` (7)**: il primo
  tentativo faceva comparire Bellocchio a (17,21) invece che accanto al
  giocatore (11,14).
- **`TryGetObjectEventIdByLocalIdAndMap` restituisce TRUE quando l'oggetto
  NON c'è** (`event_object_movement.c:1570`): con la condizione "giusta" lo
  special tornava sempre subito e nessuno si girava. Usare
  `GetObjectEventIdByLocalIdAndMap` e confrontare con `OBJECT_EVENTS_COUNT`.
- Le variabili "speciali" (`VAR_0x8004-9`) non sopravvivono fra uno special e
  l'altro dello stesso script in modo affidabile: la scena tiene i local id in
  `VAR_TEMP_1..5`; `TurnToward` legge da sé la posizione del giocatore.
- Il **debug "Warp to map warp" non funziona su una mappa senza `warp_events`**
  (Percorso 11): per provare si è aggiunta una warp usa-e-getta nel
  `map.json` (ripristinato prima del commit). Le altre mappe delle reclute
  vanno controllate allo stesso modo.
- Dopo un riavvio la **prima** chiamata al warp di debug a volte non apre il
  menu: rifare e guardare lo screenshot.

**Verifica** (ROM della fase, `.sav` dell'utente "plus.11", 6 medaglie, **in
Johto**: il `.sav` non è a Kanto, quindi lo si è portato lì da debug; flag
Campione `0x89F` scritto in RAM, **mai salvato nel `.sav` dell'utente**; flag
con GDB: base `gSaveBlock1Ptr` + `0x198C` + n/8; `FLAG_IS_CHAMPION` in HnS è
`SYS_FLAGS + 0x3F` = 0x89F, non 0x87F come in expansion):

- **Lavandonia**, missione non accettata: Bellocchio e l'Abra compaiono
  accanto al giocatore (verificato in RAM: `facing` = 4, cioè verso di lui),
  dialogo, "ABRA, TELEPORT!", spariscono; `FLAG_ROCKET_INFILTRATORS_ACCEPTED`
  = 1. Prima della correzione dello special i due restavano con `facing` 1
  (sud): il controllo sulla RAM lo ha mostrato.
- **Percorso 11**: con la missione non accettata la recluta non c'è; accettata
  c'è. `!` + testo, lotta ("You are challenged by ROCKET GRUNT!", Raticate Lv
  55, Golbat, Muk Lv 56; PS dei nemici a 1 da GDB per finirla), poi
  Bellocchio e l'Abra, "I'll take them in", "ABRA, TELEPORT!"; recluta,
  Bellocchio e Abra spariscono. Flag allenatore 661 (0x795) = 1.
- **Salvataggio e riavvio**: salvato in gioco, riavviata la ROM, Continua:
  flag missione e flag 661 ancora a 1, la recluta non ricompare.
- **Premio dei 5**: flag 662-665 a 1 da GDB (conteggio 4), flag 661 a 0 e
  premio spento; battuta la recluta (conteggio 5): "Take this as thanks.",
  "Obtained 2 NUGGETs!", flag premio 5 (0x4D0) = 1.
- **Non provato**: borsa piena (`checkitemspace`, letto ma non eseguito), il
  caso "nessuna casella libera", la notte (Lavandonia di notte ha 9 Pokémon
  notturni in più), il tema scuro non c'entra.
- **Spazio**: ROM 31.982.420 byte, **95,32 %** (+2.144 rispetto alla fase 2).

#### Dialoghi da scrivere (D10)

L'utente scrive, la sessione impagina. Segnaposto già nel codice.

1. **Bellocchio a Lavandonia** (`LavenderTown_Text_LookerMission`): appare
   accanto al giocatore appena arrivato (campione), gli affida la missione
   (15 reclute infiltrate in Kanto). Una battuta sola prima del
   teletrasporto, più "ABRA, TELEPORT!" (`RocketInfiltrator_Text_LookerTeleports`,
   uguale in ogni scena).
2. **Dopo ogni recluta** (`RocketInfiltrator_Text_LookerTakesGrunt`): Bellocchio
   si materializza, commenta la recluta battuta (identico per tutte, o a
   rotazione se l'utente vuole varianti).
3. **Premio** (`RocketInfiltrator_Text_LookerPrize`) e **borsa piena**
   (`RocketInfiltrator_Text_BagFull`): alle reclute 5, 10, 15.
4. **Per ogni recluta** (15, una per luogo): testo "smascherata" (si finge un
   cittadino, poi cede) e testo di sconfitta. Servono il luogo e il tipo di
   persona (lo sprite) di ciascuna.

#### Handoff per la fase 4 (Sonnet 5.5)

- **Luoghi, condizione e dialoghi sono decisi** (D11-D13, §2): niente da
  chiedere all'utente. **Squadre varie (D11)**: scrivere per ogni recluta un
  roster diverso (tipi e specie diversi, non il pacchetto veleno di Rocket),
  Lv 55-60; sostituire anche i segnaposto della fase 1.
- Ricetta per una recluta: `map.json` (3 oggetti in fondo con `local_id`
  `LOCALID_<MAPPA>_ROCKET_INFILTRATOR/_LOOKER/_ABRA`, `flag`
  `FLAG_TEMP_ROCKET_RECRUIT` e `FLAG_TEMP_ROCKET_HELPERS`; per scrivere il
  JSON è bastato un piccolo script che accoda e riscrive con `indent=2`: il
  file torna identico), `scripts.inc` (macro `transition` nell'`OnTransition`,
  macro `npc`, due testi), squadra vera in `trainers_hns.party`.
- **Oggetti attivi**: gli oggetti nascono solo vicino alla camera, ma Bellocchio
  e l'Abra occupano due slot (su 16, giocatore e follower compresi) nel
  momento della scena. Senza posto la scena degrada (nessun Bellocchio, la
  recluta sparisce): da misurare nelle mappe piene (Celestopoli 31 oggetti,
  Zafferanopoli 27, Fucsiapoli 22).
- Ogni mappa scelta va **controllata per le warp**: senza `warp_events` il warp
  di debug non serve. Misurato: Percorso 11 ne ha 0 (serve la warp
  usa-e-getta), Percorsi 2/5/15/22/25 ne hanno 12/6/2/1/1, Isola Cannella 2.
- **Il `.sav` dell'utente non è a Kanto** e non è Campione: il gate delle fasi
  4-5 vuole il `.srm`; si può usare lo stesso, portandolo a Kanto da debug come
  qui (flag 0x89F + `Warp to map warp`); l'utente ha detto di farlo noi.
- **Mappe `*_Frlg`**: le reclute stanno solo nelle mappe `_hns`.

## 6. Scartato, e perché

- **Cambiare lo sprite allo smascheramento** (oggetto travestito + oggetto
  recluta, scambiati con `removeobject`/`addobject`): un flag e un oggetto in
  più per recluta, più VRAM nelle mappe piene. Lo smascheramento si sente già
  dal testo, dalla musica e dalla foto della lotta (D2).
- **Allargare il bitfield del TcloneR** (85 byte + migrazione): inutile se le
  reclute non si catturano (D6). Si riapre solo se l'utente cambia idea.
- **Squadre che crescono con il numero di reclute battute**: l'ordine è libero,
  quindi servirebbero squadre scelte a runtime. Bastano i livelli di Kanto (D8).
- **Flag nascosto per ogni recluta**: il flag di allenatore battuto e un
  `FLAG_TEMP_*` per mappa bastano.

### 5.4 Fase 4, com'è stata fatta (09/12)

- **Reclute 2-8 = sette città**, ognuna con la stessa ricetta della fase 3
  (1 macro nell'`OnTransition`, 1 script con `rocket_infiltrator_npc`, 2 testi,
  3 oggetti in fondo a `object_events`: recluta, Bellocchio, Abra). Ordine
  scelto: le città prima dei percorsi; **alla fase 5 restano Fucsiapoli, Isola
  Cannella e i Percorsi 2, 5, 15, 22, 25** (id 9-15 in quest'ordine, o come
  preferisce l'utente: il piano non lo fissa).

| Id | Mappa | Casella | Sprite | Squadra (Lv) |
| --- | --- | --- | --- | --- |
| 2 | Biancavilla | (10,12) | `WOMAN_2_HNS` | Ninetales 55, Vileplume 55, Pidgeot 56 |
| 3 | Smeraldopoli | (23,22) | `GENTLEMAN_HNS` | Rhydon 56, Dugtrio 55, Sandslash 56 |
| 4 | Plumbeopoli | (30,24) | `LASS_HNS` | Golem 56, Steelix 57, Omastar 55 |
| 5 | Celestopoli | (24,17) | `COOLTRAINER_M_HNS` | Starmie 57, Kingler 56, Lapras 58 |
| 6 | Aranciopoli | (24,17) (era 24,18: da sotto il giocatore stava sotto un tetto) | `PICNICKER_HNS` | Raichu 56, Electrode 55, Magneton 57 |
| 7 | Azzurropoli | (30,23) | `CAMPER_HNS` | Exeggutor 56, Scyther 57, Venomoth 55 |
| 8 | Zafferanopoli | (30,16) (era 30,17: idem) | `WOMAN_3_HNS` | Alakazam 57, Mr Mime 56, Hypno 55 |

- **Squadre** (D11): ciascuna a tema diverso (fuoco/erba/volante, terra,
  roccia/acciaio, acqua, elettrico, erba/coleottero, psico); la 1 resta
  veleno/normale (Raticate, Golbat, Muk). Il genere della foto (M/F) alterna
  come in fase 1 e lo sprite lo segue. Le squadre 9-15 hanno ancora i segnaposto
  della fase 1 (ci sono Houndoom e Tyranitar).
- **Caselle**: scelte su `map.bin` (collisione 0 e elevazione uguale ai vicini),
  in spazi aperti vicini ai percorsi principali, **fuori dai passaggi stretti**
  (Bellocchio e l'Abra cercano caselle libere entro 2 passi: nei vicoli la
  scena salta l'Abra o Bellocchio, vedi fase 3). I tre oggetti stanno alla
  stessa casella della recluta, come sul Percorso 11.
- **Trappola (Aranciopoli)**: il suo `OnTransition` ha un `goto_if_eq` per la
  scena di Suicune *prima* del resto: la macro va messa **in cima**, subito dopo
  `setflag FLAG_VISITED_...`, altrimenti con la scena attiva la recluta resterebbe
  senza i flag temp. Stessa cosa per Celestopoli (chiama `TCloner_...UpdateNpcs`
  prima di `end`): la macro sta dopo di essa.
- **Spazio**: ROM 31.984.836 byte, **95,32 %** (+2.416 rispetto alla fase 3).

**Verifica** (ROM della fase + una ROM usa-e-getta con le squadre 2-8 a Lv 5
e un tasto L che teletrasporta alla recluta successiva, accende
`FLAG_ROCKET_INFILTRATORS_ACCEPTED` e azzera i flag premio; il `.sav` "plus.11"
dell'utente, 6 medaglie, gruppo a Lv 38, mai salvato; portato a Kanto col warp):

- **Ogni mappa**: screenshot con la recluta visibile alla sua casella; avvicinata
  (A), `!` + testo, lotta ("You are challenged by ROCKET GRUNT!", squadra giusta
  letta a schermo: Ninetales, Kingler, Raichu, Exeggutor, Alakazam...), poi
  Bellocchio + Abra compaiono accanto al giocatore, "I'll take them in",
  "ABRA, TELEPORT!" e spariscono tutti e tre. Fotogrammi visti per Biancavilla
  (parziale), Smeraldopoli, Plumbeopoli, Aranciopoli, Azzurropoli, Zafferanopoli;
  a Celestopoli la scena non è stata fotografata ma la recluta sparisce dopo la
  lotta (stesso codice).
- **Premio dei 5**: scattato davvero alla quinta recluta battuta (Aranciopoli,
  poi di nuovo ad Azzurropoli perché la ROM di prova azzera i flag): "Obtained 2
  NUGGETs!".
- **Rientro**: rientrando nelle sette mappe (stessa sessione) **nessuna recluta**,
  mentre sul Percorso 11 la recluta 1, mai sfidata, **c'è**: la visibilità
  segue il flag di allenatore in ogni mappa.
- **Notte** (faketime 23:00) ad Aranciopoli, la mappa più piena (46 oggetti):
  recluta presente, tinta notturna, dialogo e lotta partono; non fotografato lo
  scambio completo con Bellocchio di notte.
- **Non provato**: salvataggio + riavvio per queste mappe (la logica è quella
  della fase 3), borsa piena, nessuna casella libera, oggetti attivi contati a
  mano (le mappe non hanno OWE accesi nei test: da ricontrollare con gli OWE
  attivi nell'ultima prova della fase 8).

#### Handoff per la fase 5 (Sonnet 5.5)

- Servono Fucsiapoli, Isola Cannella e i Percorsi 2, 5, 15, 22, 25 per le
  reclute 9-15, più i premi dei 10 e dei 15 (già nello script comune, da
  provare davvero con `checkitemspace`). Squadre di 9-15: ancora segnaposto da
  sostituire (varie, non veleno).
- Il **Percorso 11 è l'unico senza warp** (`map.json` senza `warp_events`): i
  Percorsi 2, 5, 15, 22, 25 vanno controllati prima, e il debug "Warp to map
  warp" non funziona su mappe senza `warp_events`. La ROM usa-e-getta della
  fase 4 usava `SetWarpDestination(gruppo, mappa, WARP_ID_NONE, x, y)` +
  `DoWarp()` da un `TmpDbgWarp()` in `OverworldBasic` (tasto L) con una tabella
  `{gruppo, mappa, x, y}`: funziona su qualunque mappa e va ripristinato prima
  del commit. Gruppi/mappe: 0/51 Percorso 11, 0/31-35 Biancavilla...Aranciopoli,
  0/37 Azzurropoli, 0/38 Zafferanopoli (da `map_groups.json`).
- **Il gruppo dell'utente è a Lv 38**: le squadre Lv 55-60 non si battono
  davvero; per il cancello si mettono a Lv 5 in una ROM di prova (copia del
  `.party` in scratchpad, ripristinata prima del commit) e si ripete il
  trucco "Left, x, Right, x" nella lotta (Dazzling Gleam a 0 PP).
- Lo script `/tmp/.../gen.py` della fase 4 (scratchpad, non nel repo) genera
  oggetti + macro + testi + squadre da una tabella: per la fase 5 conviene
  riscriverlo uguale (30 righe).

#### Dialoghi da scrivere per le reclute 2-8 (D10)

Per ciascuna servono il testo "smascheramento" (`<Mappa>_Text_RocketInfiltratorNSeen`)
e quello di sconfitta (`...Beaten`); oggi sono segnaposto uguali per tutte
(`TODO(dialoghi)`). Travestimento previsto dal segnaposto del codice (modificabile):
2 Biancavilla (turista), 3 Smeraldopoli (gentiluomo a passeggio), 4 Plumbeopoli
(ragazza che aspetta un'amica), 5 Celestopoli (allenatore in riposo vicino al
fiume), 6 Aranciopoli (ragazza che guarda il porto), 7 Azzurropoli (cliente con
le borse vuote), 8 Zafferanopoli (donna in coda).

### 5.5 Fase 5, com'è stata fatta (09/12)

- **Reclute 9-15**, stessa ricetta della fase 4 (script `gen.py` in scratchpad,
  non nel repo: oggetti + macro + testi + squadre da una tabella). Ogni recluta
  è attiva nella sua mappa (verificato in RAM: il suo `local_id` è quello
  subito dopo gli oggetti già esistenti).

| Id | Mappa | Casella | Sprite | Squadra (Lv) |
| --- | --- | --- | --- | --- |
| 9 | Fucsiapoli | (28,12) | `FISHERMAN_HNS` | Machamp 58, Hitmonlee 57, Primeape 57 |
| 10 | Isola Cannella | (40,23) | `SWIMMER_F_LAND_HNS` | Arcanine 58, Rapidash 57, Magmar 58 |
| 11 | Percorso 2 | (18,17) | `HIKER_HNS` | Tauros 58, Kangaskhan 58, Snorlax 59 |
| 12 | Percorso 5 | (25,30) | `BEAUTY_HNS` | Clefable 58, Wigglytuff 58, Granbull 59 |
| 13 | Percorso 15 | (25,17) | `SUPER_NERD_HNS` | Houndoom 59, Weavile 58, Umbreon 59 |
| 14 | Percorso 22 | (28,10) | `COOLTRAINER_F_HNS` | Dewgong 59, Cloyster 58, Jynx 59 |
| 15 | Percorso 25 | (74,16) | `ROCKER_HNS` | Tyranitar 60, Dragonite 60, Aerodactyl 59 |

- **Squadre** (D11): lotta, fuoco, normale, folletto, buio, ghiaccio,
  drago/roccia; nessuna ripete il tema di un'altra (1-8 al §5.4). Livelli 57-60,
  la 15 è la più forte. Genere della foto alternato come prima (9 M ... 15 M).
- **Caselle**: Isola Cannella e Percorso 22 non hanno zone libere 5×5; tutte e
  sette sono il centro di un quadrato libero 3×3 (collisione 0, stessa
  elevazione, nessun comportamento, nessun oggetto o warp). Mappa ASCII con
  collisione e comportamenti da `map.bin` + `metatile_attributes.bin` (in HnS
  il primario ha **640** metatile, non 512: `NUM_METATILES_IN_PRIMARY`).
- **Percorso 25**: l'`OnTransition` ha un `goto_if_eq` per Suicune dopo
  `SetTimeBasedEncounters`: la macro sta prima del `goto` (trappola di
  Aranciopoli, §5.4).
- **Premi arretrati (buco trovato qui)**: senza borsa libera, o senza posto per
  Bellocchio accanto al giocatore, il premio aspettava "la recluta dopo"; ma
  dopo la **15ª** non c'è una recluta dopo, e le Maxipepite andavano perse per
  sempre. Ora:
  - i premi stanno in una subroutine `RocketInfiltrator_EventScript_PayPrizes`
    (`call`/`return`), usata dopo ogni recluta e da Lavandonia;
  - special `RocketInfiltrator_IsPrizeOwed` (`src/rocket_infiltrators.c`):
    `VAR_RESULT` = TRUE se un blocco (5/10/15) è raggiunto e il suo flag è
    spento;
  - **Lavandonia**: nell'`OnTransition`, a missione accettata, se c'è un premio
    arretrato `VAR_TEMP_0` = 2 e l'`OnFrame` lancia
    `LavenderTown_EventScript_LookerOwesPrize` (Bellocchio compare, "There you
    are! I still owe you something.", paga, Abra, via). Senza posto riprova al
    prossimo ingresso, come la scena della missione;
  - il testo della borsa piena dice anche "You can also find me in LAVENDER
    TOWN." (segnaposto, D10);
  - **dalla review della PR #147**: `IsPrizeOwed` è vero solo se un premio
    arretrato **entra nella borsa** (`CheckBagHasSpace`), altrimenti con la
    borsa ancora piena Bellocchio tornava a ogni ingresso (anche uscendo da un
    edificio) e diceva "trovami a Lavandonia" a Lavandonia. Un blocco che non
    entra non ferma più gli altri: `PayPrizes` mette `VAR_TEMP_6` = TRUE e il
    testo lo sceglie chi chiama (dopo una recluta quello con Lavandonia, a
    Lavandonia `LavenderTown_Text_LookerBagStillFull`). Soglie, flag e oggetti
    dei premi stanno sia nello script sia in `sTiers` (`rocket_infiltrators.c`):
    vanno cambiati insieme. Provato: borsa piena alla 15ª → nessun premio;
    Lavandonia con la borsa piena → nessuna scena (12 s); borsa liberata,
    rientro → "There you are!", 2 Maxipepite.
- **Nessun byte nuovo nel salvataggio**: i premi arretrati si ricavano dai flag
  degli allenatori e dai tre flag premio.
- **Spazio**: ROM 31.987.684 byte, **95,33 %** (+2.848 rispetto alla fase 4).

**Verifica** (ROM della fase + ROM usa-e-getta: squadre 9-15 a Lv 5 e un
`TmpRocketTest()` in `OverworldBasic` comandato da GDB con una `volatile u8`:
teletrasporto accanto a ogni recluta, "1-8 battute + premio dei 5", "1-14
battute + premi 5 e 10", riempi/ripristina la tasca della Maxipepita. Il `.sav`
"plus.11" dell'utente, mai salvato. ROM finale ricompilata senza trucchi:
**identica byte per byte** a quella costruita prima delle prove):

- **Prima della missione** (Fucsiapoli, flag accettata spento): la casella
  della recluta è vuota. Accesa: la recluta c'è.
- **Ogni mappa** (9-15): screenshot con la recluta; `!` + testo, "You are
  challenged by ROCKET GRUNT!", squadra letta a schermo (tutti e tre i Pokémon
  di ognuna), "You defeated ROCKET GRUNT!", Bellocchio + Abra accanto al
  giocatore, "I'll take them in", "ABRA, TELEPORT!", spariscono tutti e tre.
- **Premio dei 10** (10ª battuta, Isola Cannella): "Take this as thanks.",
  "Obtained 3 NUGGETs!".
- **Premio dei 15 con la borsa piena** (tasca piena da trucco, 15ª battuta,
  Percorso 25): "Your BAG is full. I'll give it to you next time." / "You can
  also find me in LAVENDER TOWN.", nessun oggetto; in RAM premi 5 e 10 accesi,
  **15 spento**, flag degli allenatori 661-675 tutti accesi. Borsa svuotata e
  Lavandonia: "There you are! I still owe you something.", "Obtained 2 BIG
  NUGGETs!", teletrasporto; flag 15 acceso. Breakpoint su `DoWarp`,
  `IsPrizeOwed`, `FindFreeTiles`, `CountBeaten`: **uno ciascuno**, nell'ordine
  della scena, e nessuna scena al rientro successivo.
- **Oggetti attivi di notte, con gli OWE** (faketime 23:00, accanto a ogni
  recluta, dopo 12 s): 9, 7, 5, 6, 10, 8, 6 (Fucsiapoli ... Percorso 25; gli OWE
  ci sono a Cannella, Percorso 15 e Percorso 22). Il massimo, 10 sul Percorso
  15, diventa 12 con Bellocchio e l'Abra: sotto i 16.
- **Non provato**: il caso "nessuna casella libera" a Lavandonia (stesso ramo
  della scena della missione, fase 3), salvataggio e riavvio su queste mappe
  (logica della fase 3), le reclute con il gruppo al livello vero (Lv 38
  contro 57-60).

**Trappole della verifica (non del gioco)**

- **Foglio di contatto con nomi senza zeri**: `seq -w 1 6` dà `t_1...t_6` e
  `seq -w 7 18` dà `t_07...t_18`: in ordine alfabetico i primi finiscono in
  fondo e la scena sembrava ripartire da capo. Un'ora persa a cercare un bug
  che non c'era; l'ha chiuso il log dei breakpoint (una chiamata per special).
  Un solo `seq -w 1 18`.
- **Il teletrasporto di prova durante uno script fa scattare un assert**
  (`script.c:87`, "leaving script while a warp is in progress"): il trucco
  deve partire solo con `!ScriptContext_IsEnabled() &&
  !ArePlayerFieldControlsLocked()`. Dopo l'assert la sessione è sporca:
  ripartire dal `.sav`.
- **Percorso 15**: alla prima posizione, (40,6), la casella sotto la recluta era
  nella visuale di EXPERT COLETTE, che sfidava il giocatore appena finita la
  scena. Spostata a **(25,17)**, l'angolo sud-ovest, su richiesta dell'utente:
  fuori dalla vista (4 caselle) di tutti e sei gli allenatori del percorso,
  contando tutto il loro raggio di movimento, anche sulle quattro caselle attorno
  (dove compaiono Bellocchio e l'Abra). Provato in emulatore: lotta, scena e
  nessuna sfida dopo. Per le mappe con allenatori che vagano conviene fare lo
  stesso controllo prima di scegliere la casella.
- I breakpoint con `commands` in un GDB alimentato da fifo si incastrano (il
  numero del breakpoint cambia dopo un `delete`): meglio breakpoint semplici e
  uno script che, a ogni nuova riga "Breakpoint N,", fa uno screenshot e
  `continue &`.

#### Handoff per la fase 6 (Sonnet 5.5)

- **Le 15 reclute ci sono tutte** (tabelle §5.4 e §5.5); id contigui 661-675,
  ordine di battaglia libero. Per il libro: luogo di ogni sottomissione = la
  mappa della tabella (Percorso 11 la 1).
- Stato della missione ricavabile senza slot: accettata =
  `FLAG_ROCKET_INFILTRATORS_ACCEPTED`; battute = `RocketInfiltrator_CountBeaten`
  (o `HasTrainerBeenFought` per id); completata = 15 battute (il premio dei 15
  può essere ancora arretrato: non usarlo come "completata").
- Per gli screenshot a 0/7/15 reclute basta la ROM usa-e-getta di questa fase
  (comando "1-8 battute" e "1-14 battute", più un `FlagSet` a mano): non serve
  giocare le lotte.
- Il tema scuro va provato nel libro (gate): l'utente ha `IsDarkUiEnabled()`?
  Controllarlo nel `.sav` prima di forzarlo.

#### Dialoghi da scrivere per le reclute 9-15 (D10)

Come per 2-8: testo "smascheramento" e testo di sconfitta per ciascuna, oggi
segnaposto (`TODO(dialoghi)`). Travestimento previsto (modificabile): 9
Fucsiapoli (pescatore di ritorno dalla Zona Safari), 10 Isola Cannella
(nuotatrice che riposa sulla spiaggia), 11 Percorso 2 (escursionista diretto al
bosco), 12 Percorso 5 (bella ragazza che aspetta vicino alla Pensione), 13
Percorso 15 (secchione a passeggio), 14 Percorso 22 (allenatrice diretta alla
Lega), 15 Percorso 25 (rocker che va da Bill). Più due testi nuovi a Lavandonia:
Bellocchio che consegna un premio arretrato (`LavenderTown_Text_LookerOwesPrize`)
e che avvisa che un altro premio non entra nella borsa
(`LavenderTown_Text_LookerBagStillFull`).

### 5.6 Fase 6, com'è stata fatta (10/12)

- **Voce `QUEST_ROCKET_INFILTRATORS` (id 18)**, "Rocket Infiltrators", a
  `QUEST_SOURCE_FUNC` (`src/data/quests.h`): **nessuno slot e nessun byte nel
  salvataggio**. `QUEST_COUNT` 19 (21 con `QUEST_BOOK_TEST_QUESTS`, gli id di
  prova slittano di uno). Stati: bloccata (missione non accettata), attiva
  ("N of 15 grunts unmasked", Bellocchio, Lavandonia), **REWARD** (un blocco
  da 5/10/15 raggiunto e non pagato: "Looker has a prize for you"), completata
  (15 battute e nessun premio arretrato). Il REWARD precede il COMPLETED per il
  caso della borsa piena alla 15ª (§5.5).
- **15 sottomissioni** in ordine di id (1 Percorso 11 ... 15 Percorso 25, §5.4-5.5).
  **Modifica al libro (D9)**: campo nuovo `hint` in `QuestSubquestInfo`; se non è
  NULL la riga non fatta mostra nome e luogo, con l'indizio nel footer e
  **senza immagine** (il travestimento si vede solo da battuta, con lo sprite
  della mappa). `BuildSubquestRowName` e `ShowSubquestDetails`
  (`quest_book.c`); le altre missioni hanno `hint` NULL e restano `??????`.
- **Helper in `rocket_infiltrators.c`**: `RocketInfiltrator_IsBeaten/GetBeaten/
  IsAccepted/IsPrizeWaiting`. `sTiers` è salito a livello di file e lo usano
  sia `IsPrizeOwed` sia `IsPrizeWaiting` (il libro ignora la borsa, la scena a
  Lavandonia no). Soglie e flag restano da tenere in pari con lo script.
- **Tag a destra "Beaten"**: "Unmasked" usciva dal riquadro (trovato in
  emulatore, misurato a schermo).
- **Testi** inglesi scritti qui (non sono dialoghi di NPC, D10 non li copre):
  da rivedere con l'utente insieme ai dialoghi, in fase 7 o dopo.
- **Spazio**: ROM 31.989.508 byte, **95,34 %** (+1.824 rispetto alla fase 5).

**Verifica**: nessun `.srm` in questo container, quindi una ROM usa-e-getta
che salta l'intro (`SetSaveBlocksPointers` + `NewGameInitData`, flag e battute
scritti da C) e riapre il libro a ogni chiusura con lo scenario successivo.
Screenshot guardati, tema chiaro e scuro: **0 reclute** (voce attiva, 0/15,
luoghi con indizio e senza immagine), **7** (righe 1,3,...,13 "Beaten" con la
foto dello sprite, le altre con l'indizio), **14 con il premio dei 10 da pagare**
(REWARD), **15 con il premio dei 15 da pagare** (REWARD), **15 con tutto
pagato** (Done), **missione non accettata** (`??????`), riga 14 e 15 in fondo
alla lista. Johto Badges con 0 medaglie mostra ancora `??????`. Prima prova
sbagliata da me: la ROM di prova non impostava `gSaveBlock1Ptr` (0) e le
scritture finivano nel vuoto, la voce restava bloccata: letto in RAM, non un
difetto del gioco. ROM finale ricompilata senza trucchi (nessun simbolo di prova).

#### Handoff per la fase 7 (Haiku 5.5)

- Mancano **`CHANGELOG.md`** (nessuna fase ha scritto la voce: la missione è
  ancora senza sezione sotto `## 2.0.6.PLUS.15`), la regola nuova
  `.claude/rules/rocket_infiltrators.md` (le trappole delle fasi 3-5 sono nei
  §5.3-5.5; quella del libro sta già in `quest_book.md`, sezione O),
  la riga in CLAUDE.md §7 e la FAQ in `docs/plus/`.
- **`quest_book.md` è a ~8,6 KB**, sopra gli 8 KB della regola: sfoltirla.
- Non provati: l'icona "!" (nessun punto esclamativo per Bellocchio, non
  richiesto), la voce nel libro dopo un salvataggio vero (la logica legge flag).

### 5.7 Fase 7, com'è stata fatta (10/12)

- **Regola nuova** `.claude/rules/rocket_infiltrators.md` (6,2 KB): paths su
  Lavandonia, le 15 mappe, script comune, `src/rocket_infiltrators.c` e
  header. Dove stanno le cose e le trappole delle fasi 3-6, con `file:riga`
  ricontrollati sul codice, non copiati dal piano. Nel controllo è saltato
  fuori un alias citato in `quest_book.md` (`sJohtoDexBookSteps`) che nel
  sorgente non esiste: tolto.
- **`quest_book.md` sotto gli 8 KB** (8719 → 8184 byte): la sezione O è
  diventata un puntatore alla regola nuova, con solo ciò che vale per il libro
  (`hint` in `include/quest_log.h:28`, tag ≤ 6 caratteri). Il resto è stato
  accorciato senza togliere fatti.
- **CHANGELOG** in `2.0.6.PLUS.15`: voce in *Added*; chi la dà, dove, i quindici
  luoghi e i premi nel blocco *Spoilers*, come chiede `release.md`.
- **FAQ** (riga nella tabella Kanto e sezione con la storia in `<details>`),
  **README** (diciassette missioni, con la voce), **CLAUDE.md §7** (riga della
  regola).
- Nessun codice cambiato: la ROM è quella della fase 6 (95,34 %).

**Verifica** (cancello: documenti puliti): regola 6185 byte, `quest_book` 8184
byte, tutti i riferimenti `file:riga` della regola letti nel sorgente attuale,
luoghi e premi del CHANGELOG letti da `src/data/quests.h:1406-1420` e
`data/scripts/rocket_infiltrators.inc:114-140`.

#### Handoff per la fase 8 (Opus 5.5)

- **Dialoghi ancora segnaposto** (D10): `grep -rn 'TODO(dialoghi)' data/`. Li
  scrive l'utente. Il CHANGELOG non dice che i testi sono definitivi: quando
  arrivano va aggiornato anche lì, nel blocco *Spoilers* se serve.
- **Testi del libro** (`src/data/quests.h:1386-1393`): scritti dalla sessione,
  da rivedere con l'utente insieme ai dialoghi.
- **Revisione**: `/code-review` a medium sull'intero diff di
  `plan/rocket-infiltrators`; CI verde sul branch del piano.
- **Gate**: le 15 reclute giocate in fila col `.srm` dell'utente (non è in
  questo container: serve), salvataggio e riavvio, borsa piena alla 15ª, notte
  con gli OWE. Ancora non provati: vedi le liste di §5.3-5.6.
- **Chiusura**: PR `plan/rocket-infiltrators` → `master` con merge commit (non
  squash), corpo con le fasi e le loro PR, sezione CHANGELOG `2.0.6.PLUS.15`.

### 5.8 Fase 8, com'è stata fatta (10/12)

- **`/code-review` a medium** sull'intero diff `master...plan/rocket-infiltrators`:
  cinque rilievi, quattro corretti, uno lasciato.
  - **Id grafici (importante)**: `OBJ_EVENT_GFX_LOOKER_HNS` a 550 lascia 548-549
    a NULL nella tabella (letto nella ROM: `0x0` a 548 e 549). Un salvataggio
    vecchio tiene i template della mappa con gli id dinamici della sua versione
    (`LoadSaveblockObjEventScripts` copia solo gli script al Continua): il vecchio
    `OBJ_EVENT_GFX_VAR_0` (549, usato p. es. nella camera del giocatore) finiva su
    NULL. Fix: `GetObjectEventGraphicsInfo` ripiega sul Ninja Boy anche per una
    voce NULL. Vale in qualunque ordine di merge con `plan/pokeride` (che riempie
    548-549); il problema di fondo (ogni sprite nuovo sposta gli id dinamici dei
    template salvati) è di upstream e c'era già. **Non provato in emulatore** con
    un template a 549: verifica statica (tabella in ROM e percorso del codice).
  - **Banner mancante**: la missione non chiamava `questadded`, al contrario di
    tutte le altre accettate da qualcuno (CHANGELOG `2.0.6.PLUS.15`). Aggiunto.
  - **Sporgenze**: `IsFreeSpawnTile` scartava solo quella a sud; ora tutte.
  - **Borsa piena e libro**: il libro diceva di andare a Lavandonia anche quando
    Bellocchio non poteva comparire. Testo nuovo: "Looker has a prize for you in /
    Lavender Town. It needs Bag space." (due righe, misurato a schermo).
  - Lasciato: nessun messaggio quando Bellocchio non trova posto accanto al
    giocatore (la recluta sparisce e il premio slitta). Caso raro, il libro lo
    mostra come REWARD.
- **Squadra della recluta 1**: è ancora Raticate/Golbat/Muk, il Rocket "a tema
  veleno" che D11 escludeva; la fase 4 l'ha tenuta apposta (§5.4). Segnalato
  all'utente, non cambiato.
- **ROM**: 31.989.572 byte, **95,34 %**.

**Verifica** (cancello): **col `.sav` dell'utente** (v2.0.6.plus.11, Johto, 6
medaglie): si carica senza errori. `FLAG_IS_CHAMPION` messo da GDB (la partita
non è ancora Campione), poi teletrasporti a coordinate con un breakpoint su
`DoWarp` (metodo in `docs/claude/emulator.md`, sezione nuova) e lotte vinte
abbassando i PS nemici da GDB.
- Flag degli allenatori 661-675 e 0x4CF-0x4D2 letti a zero nel salvataggio
  vero (chiude il punto aperto della fase 1).
- Lavandonia: Bellocchio e Abra compaiono accanto, dialogo, **banner "“Rocket
  Infiltrators” was added to the Quest Book!"**, teletrasporto.
- **Le 15 reclute in fila** (Percorso 11 → Percorso 25): `!`, testo, lotta con
  la foto Rocket, scena di Bellocchio, sparizione; bit dei flag letti dopo ogni
  lotta. Premio dei 5 (2 Pepite, flag 0x4D0) e dei 10 (3 Pepite, 0x4D1).
- **Borsa piena alla 15ª** (tasca Strumenti riempita da GDB): "Your BAG is full.
  I'll give it to you next time. / You can also find me in LAVENDER TOWN.",
  0x4D2 resta a zero.
- **Salvataggio e riavvio** (mGBA chiuso e riaperto): la recluta del Percorso 25
  non torna; libro 15/15 "Reward" col testo nuovo, le righe "Beaten".
- Lavandonia **con la borsa piena**: Bellocchio non compare. **Con una casella
  libera**: "There you are! I still owe you something.", 2 Maxipepite, 0x4D2 a 1;
  libro "Done", "All 15 grunts are gone."
- Non rifatto: la notte con gli OWE (misurata in fase 5) e il TcloneR (fase 1).
  Il seguace è sparito dopo il primo teletrasporto di debug: effetto del warp di
  debug, già visto prima della scena; non indagato oltre.

#### Dialoghi di Bellocchio e cinquanta agenti (10/12, stessa sessione)

- L'utente ha rivisto i testi su una pagina artifact (accetta/riscrivi, scelte
  lette dal db della pagina). Bellocchio riscritto da lui e tradotto; gli altri
  testi di Bellocchio accettati. "Ti insegno… ecco, si fa così" (nessuna
  dimostrazione nel gioco) è diventato il trucco detto a parole: un infiltrato
  sbaglia sempre qualcosa del posto, che è l'idea per i dialoghi delle reclute.
- **D14 (utente)**: il rapporto parla di **50 agenti**. Bellocchio ne prende per
  conto suo (`sLookerCaught`: 8 alla consegna, 35 alla 14ª), il giocatore 15, e
  la 15ª è la cinquantesima. Dopo ogni recluta Bellocchio dice il conto; il libro
  mostra "N of 50 agents caught, / M of them by you."
- **Verifica** col `.sav` dell'utente: testo della missione (16 riquadri, tutti
  dentro), recluta 1 "You've caught 1, I've caught 10. / 39 agents are still at
  large.", 14ª "…14, I've caught 35. / Just one agent left!" (con i premi dei 5
  e dei 10 pagati di fila), 15ª "That was the fiftieth!…", libro a 7 ("30 of 50")
  e a 15 ("All 50 agents are caught."). Trovato e corretto: nel libro
  `{STR_VAR_2}` è la mappa e mostrava "Looker: Lavender Town".
- **Reclute** (idea dell'utente): ognuna, ancora travestita, dice una frase sul
  posto che sembra giusta e non lo è (fatti controllati sulle mappe e sugli
  script di HnS: Blu a Smeraldopoli, Nina a Fucsiapoli, Blaine alle Spumarine,
  porto di Aranciopoli, Casa delle Anime...), poi "!" e musica Rocket con lo
  smascheramento, poi la lotta. Macro `rocket_infiltrator_npc` con tre testi
  (`Claim`, `Unmask`, `Beaten`). Frasi proposte dalla sessione e approvate;
  smascheramento e sconfitta in tema sulla pagina di revisione. **Provate tutte
  e 15** in emulatore col `.sav` dell'utente: frase da cittadino (uno o due
  riquadri, tutti dentro), "!" e smascheramento, lotta vinta, scena; flag
  661-675 tutti a 1 alla fine (byte `e0 ff 0f`).

#### Merge di `master` prima della chiusura (10/12)

`master` aveva già PokeRide (#154): 8 conflitti. **Stesso flag 0x4CF** preso
dai due piani (`FLAG_POKERIDE_CAPSULE_GIVEN` e `..._ACCEPTED`): i flag Rocket
passano a **0x4D0-0x4D3** (nessuna release aveva l'uno o l'altro, PLUS.14 non li
conosce). Id grafici: Gold/Kris a cavallo 548-549, Bellocchio 550, nessun buco.
Smeraldopoli: oggetti di Samson e dell'assistente più i tre della recluta;
`rocket_infiltrator_transition` prima dei `goto` della scena PokeRide. I percorsi
di Samson (ingresso e uscita) non passano per la casella (23,22).

#### Review della PR di chiusura (#161) e caselle di Bellocchio (10/12)

- **Premi col randomizzatore** (bloccante): `giveitem` cambia la Pepita
  (Std_ObtainItem, mappa + `LastTalked`) ma lo spazio si controllava sulla
  Pepita e il flag si accendeva comunque: premio perso. Ora `CheckPrizeSpace` e
  `IsPrizeOwed` guardano l'oggetto vero e il flag si accende solo se `giveitem`
  riesce. Prova: ROM usa e getta con `FORCE_RANDOMIZE_FIELD_ITEMS`, il premio dei
  5 è una Dream Ball (22); tasca Poké Ball piena e spazio negli Strumenti → premio
  rimandato, 0x4D1 a zero. ROM vera: 2 Pepite, 0x4D1 a 1.
- **Caselle di Bellocchio e Abra** (utente: sempre, mai su ponti, nel vuoto o
  oltre le staccionate): visita in ampiezza a piedi dal giocatore, livello
  esatto, niente ponti né 0/15, lati prima di dietro, sopra il riquadro del
  testo, e ultime le caselle coperte dalla grafica della mappa. Le 15 reclute
  rigiocate fotografando l'arrivo: tutte con Bellocchio e Abra accanto e
  visibili. Aranciopoli all'inizio li metteva nella fila sotto il tetto
  (oggetti letti da GDB: (23,19) e (22,19)); dopo la correzione (25,19) e
  (26,19). Il giocatore che parla da sotto alle reclute di Aranciopoli e
  Zafferanopoli resta lui sotto il tetto: posizione della recluta, non della scena.

#### Dopo il piano

- **Dialoghi**: chiusi (nessun `TODO(dialoghi)` in `data/`). Se una mappa di
  Kanto cambia, ricontrollare che la frase `Claim` della sua recluta sia ancora
  "sbagliata" (regola, *Testi*).
- **Chiusura** (fatta, 10/12): PR #161 `plan/rocket-infiltrators` → `master` con
  merge commit, dopo il merge di #162 nel branch del piano.
