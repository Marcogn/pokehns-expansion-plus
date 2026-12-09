# Piano: Rocket infiltrati a Kanto

**Stato (09/12): fasi 1-2 fatte (fondamenta, sprite di Bellocchio), prossima la 3 (Bellocchio a Lavandonia + recluta prototipo, Sonnet 5.5). Branch: `plan/rocket-infiltrators`.**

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

Luoghi delle 15 reclute: **proposta da confermare nella fase 4** (l'utente
può cambiarli): Biancavilla, Smeraldopoli, Plumbeopoli, Celestopoli,
Aranciopoli, Azzurropoli, Zafferanopoli, Fucsiapoli, Isola Cannella (9
città, Lavandonia esclusa: c'è Bellocchio); Percorsi 2, 5, 11, 15, 22, 25
(6 percorsi).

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
