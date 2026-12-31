# Piano: What Red Left Behind

**Stato (30/12): scritto, nessuna fase fatta.** Branch: `plan/what-red-left-behind` (da creare
dopo l'unione di questo file in `master`). Prossima: fase 0, la pagina dei dialoghi.

## 1. Cosa si fa

Dare alla hack un'identità che si racconti in una frase: **Red è sul Monte Argento perché crede di
aver perso un'amica. Lei è viva e lo cerca da un anno. Tu sei l'unico che può dirglielo.** Molto c'è
già (Red's Path, *Oak's Starters*, *Eevee in the Sun*, *Blue Tea*, i vecchi Superquattro): mancano il
filo e il finale.

**Il motore è uno solo: nessuno dei due torna a casa senza l'altro.** Green ha promesso alla madre di badare a
Red; Red crede di averla persa. Ogni motivazione viene da qui: se una scena ne chiede un'altra, si toglie la scena.

| | Vuole | Non sa |
| --- | --- | --- |
| Red | stare solo, si sente in colpa | che Green è viva |
| Green | ritrovarlo e riportarlo a casa | dov'è, e che lui la crede morta |
| Madre | sapere come sta | che cosa è successo a Cannella |
| Oak | restituire il cappello | di chi è |

**Il mondo non sa che Red è sparito**: è uno che non parla e non scrive, e lo credono in viaggio. Chi l'ha visto non
sa che la notizia serva a qualcuno. Tutti gli altri raccontano solo un ricordo.

**La storia vera** (il giocatore la ricostruisce, nessuno la racconta tutta):

- Tre anni fa Red batte il Team Rocket e diventa Campione. Lascia il posto e parte per Johto con
  **Green**. Lui non parla: ai giornalisti risponde lei.
- Per circa due anni girano Johto. Red batte i capipalestra e se ne va **senza ritirare le medaglie**.
- Un anno fa erutta il vulcano di Cannella. Corrono ad aiutare; un Lapras in fuga porta Green in
  salvo, lontano. Red trova solo il suo cappello e la crede morta.
- Lascia a Oak un Charmander salvato dalle macerie e il cappello, senza una parola. Poi sale sul monte e
  nessuno sa dove sia.
- Green torna e lo cerca, ripercorrendo il loro viaggio. Sta benissimo. **L'unico a non saperlo è lui.**

**Come la scopre il giocatore:**

1. **Cinque ritagli a Johto** (§3), buffi e su imprese vere. In quattro c'è "la ragazza che era con
   lui"; nel quinto, dopo l'eruzione, solo l'impronta di Pikachu. **Che sia Red non è un segreto**
   (a Kanto è famoso): a Johto qualcuno ha il dubbio e ci scherza. Il mistero è perché è sparito e chi è lei.
2. **La donna del Percorso 26** riconosce Red nei ritagli e ti manda da sua madre (D16). **La madre** riconosce i
   Pokémon uno per uno, scherza, poi **chiede aiuto**. Sa che dopo l'eruzione è passato da Oak e non da lei:
   ti manda lì. Parla dell'amica senza farne il nome.
3. **Green, lungo la strada.** Una ragazza senza nome cerca "un amico che non risponde mai". Il
   giocatore la incrocia tre volte a Johto (§3): segue anche lei delle tracce, le stesse.
4. **Le due metà.** Oak ha il cappello di una ragazza che Red crede perduta; Green, a Cannella, cerca un
   amico perso nell'eruzione. **Nessuno dei due collega: lo fa il giocatore**, portandole il cappello.
   Lei capisce tutto e glielo ridà per Red, con dentro la **ricevuta della multa** di Ebanopoli.
5. **La vetta**: Red riceve il cappello con la ricevuta, resta muto, lotta. Poi scende. Titoli di coda.
6. **Epilogo**: a casa sua, con la madre e Green. La foto si fa qui, tutti insieme, con la macchina
   della madre: la scatti tu, e finisce appesa.

Intorno, senza che la storia ne dipenda: il **giardino di Bill** (i sei Pokémon del viaggio che lo
aspettano), **Red's Path** raccontato come ricordo dei capipalestra, e la **vetrina** (README e *At a
glance* aprono con la storia, le comodità dopo).

## 2. Decisioni prese (utente, 30/12 e 31/12)

| # | Decisione |
| --- | --- |
| D1 | **Niente foto di Red in giro** (31/12, cambia la prima versione): non è uno che si mette in posa, e degli estranei non avrebbero sue foto private. Al loro posto **ritagli e documenti** scritti da altri, dati in copia |
| D2 | I ritagli parlano di **imprese vere**, con ironia, e contengono una storia nella storia |
| D3 | **Green è viva** e lo cerca; Red la crede morta. Niente prigionia sott'acqua |
| D4 | Dopo il finale Red **torna a casa**; sul monte sale ad allenarsi, e la rivincita resta |
| D5 | La storia si apre **da Violapoli, subito** |
| D6 | **Solo testo e libro**: nessuna schermata nuova, né per i ritagli né per la foto |
| D7 | **I dialoghi li scrive l'utente** in italiano nella pagina; Claude traduce e rivede con franchezza (`/add-quest` §1) |
| D8 | **Cinque testimoni** già presenti a Johto (§3) |
| D9 | Giardino **dopo la 16ª medaglia**; i Pokémon di Red **restano** lì e si risfidano, premio un Uovo della loro progenie |
| D10 | Red's Path: **racconta il capopalestra**, l'aiutante **resta con il visore**, che è solo il mezzo per mostrare la lotta. Via i "great prizes" annunciati. Lotte, premi e salvataggi uguali |
| D11 | A storia finita Red è **a casa di sera e di notte**, in vetta di mattina e di giorno. Chi non la finisce lo trova sempre in vetta |
| D12 | Green si incontra **più volte durante la storia** mentre segue le sue tracce, senza dire chi cerca. Le due ricerche convergono a **Cannella** e le due metà le unisce il giocatore |
| D13 | **La ricevuta della multa** al posto di un biglietto: il cappello da solo non prova niente (Red l'ha lasciato lui a Oak), la ricevuta ha la data e la firma di lei |
| D14 | **Blue e Green si conoscono ma non si incrociano**: lei arriva a Cannella dopo che Blue è partito (15 medaglie, `CinnabarIsland_EventScript_BlueLeaves`). Insieme, lui la chiamerebbe per nome e la sorpresa finirebbe prima del cappello |
| D15 | **La madre chiede aiuto per ritrovarlo**, non una foto: una madre in pensiero non dà una macchina fotografica a uno sconosciuto |
| D16 | **La donna del Percorso 26 parla solo se hai gli altri quattro ritagli**: senza, cura e basta, con le battute di oggi, e nessuno dice "torna quando li hai". Con i quattro li vede, riconosce Red ("però non era il ragazzo di questi ritagli: non ha toccato cibo"), dà la pagina e chiede di portarli a sua madre, a Biancavilla |
| D17 | **La foto si fa a casa**, nell'epilogo, non in vetta (sostituisce la prima scelta) |
| D18 | **Red's Path prima della sosta** (fase 3c): fra la madre e Cannella tiene viva la storia |
| D19 | La foto di Espeon della signora di Azzurropoli **l'ha spedita Green**: una riga in più, nella fase 3c |
| D20 | **Nessuno dice che Red è sul monte**. Green: "sarà dove nessuno può disturbarlo"; poi Oak parla di un monte vietato a tutti |
| D21 | **Un motore solo** (§1): via il giornale che lo dà per scomparso e Red che non vuole essere trovato |
| D22 | **Il libro riporta un dubbio, non un ordine**: ogni dialogo contiene un indizio, e il libro lo ripete come pensiero del giocatore. Mai "vai lì e parla con quello" (§3, *Gli indizi*) |

Paletti: Red resta **battibile senza la missione**, come oggi; i ritagli sono sottomissioni di **una
sola voce** del libro; il resto del gioco non si tocca.

**Proposte di Claude, da confermare con l'utente:**

- *Prima di chiudere la fase 0*: **l'oggetto di Green**. È solo un mezzo (utente, 31/12): può essere una
  borsa, un Pokémon, altro. Deve reggere tre cose: far collegare le due metà al giocatore, non far
  capire a Oak di chi è, provare a Red che lei è viva. Consigliato il **cappello**: si vede sullo
  sprite. Una borsa funziona ma non si nota; un Pokémon commuove di più, ma Oak potrebbe risalire
  all'allenatrice, e a Red da solo non prova niente. Qui sotto "cappello" vale per l'oggetto scelto.
- *Prima della fase 4*: il giardino come **seconda voce** del libro (sei righe, una per Pokémon). È
  facoltativo, e il finale deve reggere senza.

### Tono (utente, 31/12)

**Deve far sorridere con un nodo in gola, non far piangere.** Il rischio non è tanto la tristezza
quanto la monotonia: cinque persone che sospirano pensando a Red stancano alla terza. Il modello è
*Blue Tea* (Blue: il tè era troppo dolce; Daisy: finisce sempre la tazza). Vale per chi scrive, chi
rivede e chi traduce; le battute tra virgolette sono esempi, non testi da usare.

1. **Ritagli buffi, documenti tutti diversi**: mai cinque articoli su un eroe misterioso.
2. **I testimoni lo ricordano con simpatia**, ognuno a modo suo: "non ha detto una parola in tre
   giorni, ha mangiato per quattro".
3. **La madre non piange, ma si vede che è in pensiero**: pratica e ironica sui ritagli ("Una multa.
   Questa mi mancava."), poi smette di scherzare e chiede aiuto. Una volta sola, in poche righe.
4. **Al posto della paura, l'ironia**: davanti al cappello il giocatore pensa "ma io l'ho incontrata!".
   Oak non dice "morta": dice che Red non ha voluto guardarlo. Green scherza sempre, tranne una volta.
5. **Il finale è un sollievo**: la foto a casa riesce, la madre la appende e ha da ridire sui capelli.
6. **Il resto del gioco resta leggero**: TcloneR, Bellocchio e i Rocket travestiti fanno da
   contrappeso, non vanno resi più seri.

Niente morti vere e niente Red che si confida: resta muto anche alla fine. **Nella revisione** (fine
fase 0) si rileggono i cinque ritagli di fila: se due hanno lo stesso umore, uno si cambia.

## 3. Fatti verificati (codice a `b55046b0`)

**Cronologia.** Team Rocket sciolto **tre anni** fa (Giovanni, Kurt, Centro di Violapoli). Eruzione
**un anno** fa (`CinnabarIsland_PokemonCenter_hns/scripts.inc:24`). Red corre a Cannella e porta a Oak
un Charmander delle macerie (`PalletTown_Lab_hns`, *Oak's Starters* parte 3). Restano **circa due anni
vuoti** fra il titolo e l'eruzione: è lì che gira Johto (scelta nostra, nessun testo la contraddice).

**Perché senza medaglie.** Le targhe delle otto palestre di Johto elencano solo `{PLAYER}`, mentre
quelle di Kanto dicono "BLUE, RED". Nella Tana del Drago nessuno ha avuto l'approvazione del Maestro
dopo Lance. Quindi Red può aver **vinto**, ma non essere **certificato**.

**Green** non è nominata in nessuno script di HnS (`LEAF` e `GREEN` cercati il 31/12). Lo sprite sulla
mappa `OBJ_EVENT_GFX_LEAF` è fuori da ogni `#if`
(`object_event_graphics_info_pointers.h:793`); `GREEN_NORMAL` è solo di Rosso Fuoco. **Da provare in
emulatore** la palette. Nessuna lotta con lei prevista. **Porta un cappello bianco**: è quello nuovo,
"il vecchio l'ho perso". Va detto una volta sola, di passaggio.

**Gli incontri con Green** (luoghi e spunti proposti da Claude, battute dell'utente). La targhetta non
dice il nome fino a Cannella.

| Dove | Che cosa fa | Che cosa si capisce |
| --- | --- | --- |
| Porto di Olivinopoli | appena sbarcata, chiede di un ragazzo che non risponde quando gli parli. "No? Tipico." | cerca qualcuno |
| Ebanopoli | ha pagato lei la multa: "mi deve dei soldi" | conosce il ragazzo dei ritagli |
| Percorso 26-27 | ha visto il libro degli ospiti: "è passato di qui. Dopo." L'unica volta che non scherza; il cappello nuovo | dopo che cosa? |
| Cannella | l'unico posto dove non aveva il coraggio di tornare | l'amico, l'eruzione |

- **Perché converge a Cannella**: non per caso puro. Segue le stesse tracce, e finito Johto le resta
  solo il luogo che evitava. Il giocatore ci passa comunque per Blue.
- **Perché non è andata da Oak o dalla madre** (altrimenti saprebbe del cappello): aveva promesso alla
  madre di badare a lui, e non vuole presentarsi senza. La madre: "me l'aveva promesso, quella là".
- **Perché non cerca sul monte**: è vietato, e Oak dà il permesso solo a chi ha tutte le medaglie
  (`PalletTown_Lab_hns/scripts.inc:261-268`).
- **Quando c'è**: ogni incontro di Johto vale da solo, in qualunque ordine, e sparisce dopo averle
  parlato. A Cannella arriva quando la madre ha chiesto aiuto **e Blue è partito**, **non** quando parla Oak: Oak e Green
  si possono sentire in qualunque ordine. Da lì gli incontri saltati a Johto spariscono, e la
  scena di Cannella deve reggere anche senza.
- **Oggetti in `map.json`**: porto esterno 3, Percorso 26 16, Percorso 27 20, Ebanopoli 25, Cannella 20 (con
  Blaine e una recluta Rocket; Blue è già partito). Al massimo 16 vivi insieme: contare in emulatore, di notte.

**I ritagli.** La squadra di `TRAINER_RED_HNS` (`src/data/trainers_hns.party:10389`) è Pikachu 93,
Snorlax 77, Charizard, Venusaur e Blastoise 79, Espeon 80. Espeon è già nella foto della signora di
Azzurropoli (*Eevee in the Sun*: gliela mandò per ringraziarla, resta). Gli altri cinque, uno a testa:

| Bit | Testimone | Script (riga in `scripts.inc` della mappa) | Documento | Impresa (spunti) |
| --- | --- | --- | --- | --- |
| 8 | signore, Centro di Violapoli (12,5) | `VioletCity_PokemonCenter_EventScript_Gentleman` (85) | trafiletto di giornale | Venusaur batte Valerio, che lo rincorre con la medaglia in mano |
| 9 | marinaio, Olivinopoli (11,44) | `OlivineCity_EventScript_Sailor1` (180) | registro del porto | Blastoise traina in porto una nave in panne. Nome: "......" |
| 10 | donna, Fiorlisopoli (18,47) | `CianwoodCity_EventScript_ChucksWife` (65) | attestato | Snorlax vince la gara di mangiate |
| 11 | allenatrice, Ebanopoli (44,31) | `BlackthornCity_EventScript_CoolTrainerF2` (117) | multa | Charizard scioglie un pezzo del Sentiero Gelato; Sandra dice che la sconfitta "non vale" |
| 12 | donna che cura, Percorso 26 (4,4) | `Route26_House1_EventScript_HealWoman` (4) | libro degli ospiti | **dopo l'eruzione**: solo l'impronta di Pikachu, e nessuna ragazza |

- **La donna di Fiorlisopoli è la moglie di Furio**, non una passante: dà la MN Volo. La sua scena
  viene prima; il ritaglio dopo. Il signore di Violapoli racconta già del *"young kid"*.
- I primi quattro ritagli si trovano **in qualunque ordine**: nessun testo può dare per visto un altro. Il quinto
  arriva sempre per ultimo (D16). La ragazza assente nel quinto si nota solo leggendo; la madre lo fa notare.
- I ritagli non scadono: i testimoni restano lì anche dopo la Lega. Chi ne ha saltato uno deve tornare a Johto.

**Gli indizi** (D22; bozze di Claude, testi dell'utente). Il libro ha due righe e un luogo per passo
(`struct QuestStep`, `include/quest_log.h:17`); il luogo può essere vago, come *"Somewhere in Kanto"* di *Blue Tea*.

| Dopo | Nel dialogo | Nel libro | Luogo |
| --- | --- | --- | --- |
| Violapoli | "lei voleva vedere il mare" | Cercavano il mare. Ma quale porto? | Da qualche parte a Johto |
| Olivinopoli | "chiese che isola fosse quella laggiù" | Guardavano un'isola, al largo. Ci saranno andati? | idem |
| Fiorlisopoli | "lei parlava di aria fredda e di draghi" | Aria fredda e draghi. Dove si trovano insieme? | idem |
| Ebanopoli | "tornavano a Kanto, a piedi" | Tornavano a Kanto a piedi. Li avrà visti qualcuno? | Verso Kanto |
| Percorso 26 | "portali a sua madre, a Biancavilla" | Red è di Biancavilla. Sua madre sa che è passato di qui? | Biancavilla |
| madre | "è passato da Oak, e non da me" | È passato da Oak e non da casa. Perché? | Biancavilla |
| Oak | "era sporco di cenere" | Un cappello da ragazza, sporco di cenere. Cenere di vulcano? | Da qualche parte a Kanto |
| Green | "sarà dove nessuno può disturbarlo" | Un posto dove nessuno può disturbarlo. Esiste davvero? | ? |
| vetta | Red scende dal monte | Sarà arrivato a casa? | Biancavilla |

- **Ordine sparso**: il libro mostra l'indizio che porta al **primo ritaglio mancante**. Se quel dialogo non è
  ancora stato sentito, un testo generico: "La storia ha un buco. Dove sono stati, prima?".
- **Green non compare mai nel libro** prima di Cannella: collegare è compito del giocatore.
- **Prima delle 15 medaglie** Green non è a Cannella: un abitante dice che ogni tanto una ragazza viene a guardare
  il vulcano. Così chi ci va presto sa che deve ripassare.
- **L'epilogo**, la prima volta, funziona a qualunque ora; gli orari di D11 valgono dopo.

**La madre**: `PalletTown_RedsHouse_1F_EventScript_Mom`; oggi dice *"He hasn't called either"*.

**La vetta**: `data/maps/MtSilver_SummitDay_hns/scripts.inc`.
- Red parla (`.....`), poi `trainerbattle_no_intro` con `TRAINER_RED_HNS`, o `TRAINER_RED_POSTOBC_HNS`
  dopo Sinjoh. **Le due strade finiscono in `RedOnDefeat`**: il suo congedo va lì, prima
  della dissolvenza che c'è già.
- `RedOnDefeat` dà il fiocco, nasconde Red, accende `FLAG_DEFEATED_RED` e `FLAG_END_NUZLOCKE`, chiama
  `GameClear`. Lo stato nuovo va scritto **prima di `GameClear`**, che salva.
- Red ricompare sempre (`clearflag FLAG_HIDE_MTSILVER_RED`): chi l'ha già battuto può fare la missione.

**Contraddizioni da sistemare**
- Biancavilla, dopo `FLAG_DEFEATED_RED`: *"Somebody climbed the mountain and told her that he's
  well"*. Falsa se la missione non è finita: va legata all'epilogo.
- *Blue Tea*, Blue: *"I wonder where he is now"*; la madre: *"He hasn't called either"*. Dopo il ritorno a
  casa tutte e due vanno cambiate.
- Oak, *Oak's Starters* parte 1 (`PalletTown_Lab_hns/scripts.inc:160-163`): "quando diventò Campione"
  e poi "anni dopo, con solo la Lega da battere". Va tolto uno dei due.

**Il giardino.** Idea dell'utente in `new_quests.md` §1: Primeape, Butterfree, Vileplume, Dugtrio,
Poliwrath, Lapras, circa Lv 80. Coincidono con le riserve di Red's Path (`battle_partners.party`:
Mankey, Butterfree, Oddish/Gloom, Diglett, Poliwrath, Lapras).
- `Route25_BillsHouse_hns` è 15x11, un warp solo (7,9). Ci vive **il nonno di Bill**, con due missioni
  sue (*Bill's Grandpa*, *A Shadow in the Fog*) che vengono prima. **Bill non c'è**: è a Fiordoropoli
  (`FLAG_HIDE_GOLDENROD_BILL`) e nella sua casa va aggiunto.
- `FLAG_TEMP_1..3` della casa sono presi, e `FogShadow_EventScript_PrepareHouse` gira all'ingresso.
- Modello di lotta senza cattura: Magmar in `kanto_quests.inc:1316-1336` (`FLAG_NO_WILD_CATCHING`
  **dopo** `setwildbattle`). Uovo che non si randomizza: `ScriptGiveStoryEgg`
  (`src/script_pokemon_util.c:121`).

**Red's Path**: gli aiutanti chiamano `RedsPath_EventScript_Aide`; tabella `sGyms` in
`src/reds_path.c`. Koga e Giovanni non sono più in palestra: raccontano **Janine** e **Blue**. Un
capopalestra invitato al Dojo può non esserci: allora racconta l'aiutante. **Nessun testo deve far
pensare a un viaggio nel tempo** (`reds-path.md` §4).

## 4. Spazio misurato (30/12, `side-quests-3.md` §4 e `save.md`)

| Cosa | Libero | Serve |
| --- | --- | --- |
| Id di missione | 13 (59 su 72) | 2 |
| Slot propri del libro | **0** (26 su 26) | 0: vedi sotto |
| Bit di sottomissione | 24 (8-31) | 23 (**ne resta 1**) |
| Flag | 2 (0x4FD-0x4FE) | 0 |
| Var | 0 | 0 |
| ROM | 96,39 % (avviso della CI al 98 %) | una mappa piccola e testi |

**Nessuna migrazione.** Le due missioni sono `QUEST_SOURCE_FUNC` con sottomissioni
`QUEST_SOURCE_OWN`: lo stato si calcola dai bit, che nei salvataggi vecchi sono zero (missione mai
iniziata). Bit in coda, mai rinumerati:

| Bit | Significato |
| --- | --- |
| 8-12 | ritaglio 0-4 ricevuto |
| 13 | ritagli mostrati alla madre, che chiede aiuto |
| 14 | Oak ha dato il cappello |
| 15 | parlato con Green a Cannella |
| 16 | cappello mostrato a Green, riavuto con la ricevuta |
| 17 | Red ha ricevuto il cappello |
| 18 | Red battuto dopo il cappello: è tornato a casa |
| 19 | epilogo visto, foto scattata: missione finita |
| 20 | Bill ha raccontato del giardino |
| 21-26 | Pokémon 0-5 del giardino battuto |
| 27 | Uovo del giardino ricevuto |
| 28-30 | Green incontrata a Johto (porto, Ebanopoli, Percorso 26-27) |

`QuestLog_SetSubquestDone` scrive solo i bit entro `numSubquests`: per 13-20 e 27-30, che nel libro non
sono righe, serve un accesso a parte in `quest_log.c`. **Non ancora provato**: è il primo lavoro della
fase 1. Ripiego: la coda di SaveBlock1 (112 byte liberi, `save.md`).

## 5. Fasi

Una fase, una sessione (3a e 3b sono due). Modelli per famiglia: mai sopra Opus, sforzo medio.

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 0 | **Pagina dei dialoghi** (niente codice): una voce per battuta come in `side-quests-3`, con scena, limiti di riga e chi sa che cosa. Ritagli, madre, Oak, Green, vetta, epilogo; capipalestra dopo; giardino in una seconda parte. **La pagina fatta prima del 31/12 ha la storia vecchia (foto)**: vanno rifatte le voci di testimoni, madre, vetta ed epilogo, e aggiunte Oak e Green, salvando ciò che l'utente ha già scritto | Sonnet | l'utente ha scritto le battute delle fasi 2 e 3 (capipalestra compresi); ogni voce rivista e tradotta |
| 1 | **Fondamenta**: id e voce del libro, bit, `WhatRedLeft_GetState` unico lettore (script, libro, punti esclamativi), tre strumenti chiave **in coda** (ritagli, cappello, cappello con la ricevuta) | Opus | build verde; test: ogni stato da bloccata a finita, ritagli in ordine sparso con l'indizio giusto a ogni combinazione, bit vecchi (0-7) intatti, e falliscono senza la modifica; `.sav` esistente: missione bloccata, *Living Fossils* e *Cat Burglars* invariate |
| 2 | **I cinque testimoni** con i loro punti esclamativi, **e i tre incontri con Green a Johto** | Sonnet | in emulatore ogni ritaglio si riceve una volta sola; Green con la palette giusta, incontri in ordine sparso, saltati e ripresi, al massimo 16 oggetti vivi; la moglie di Furio dà ancora Volo, la donna del Percorso 26 cura ancora e parla solo con i quattro ritagli; ogni passo del libro in chiaro e scuro; test sui punti esclamativi |
| 3a | **Madre, Oak e Green** | Sonnet | in emulatore dalla madre alla ricevuta, **con Oak prima di Green e con Green prima di Oak**, e senza averla mai incontrata a Johto; Green a Cannella solo dopo la madre e dopo la partenza di Blue; *Oak's Starters* e *Blue Tea* invariate, a metà e finite; Rocket di Biancavilla e Cannella invariati. Test sugli stati |
| 3b | **Vetta ed epilogo**: titoli, casa, foto, Red fra casa e monte, battute di Biancavilla e di Blue | Opus | in emulatore: Red battuto **senza** missione come oggi; con il cappello, per tutte e due le sue squadre; sconfitta e secondo tentativo (la scena del cappello non si ripete); Red a casa e in vetta alle ore giuste; titoli, ricarica, epilogo; dopo, Red si trova e si risfida; Nuzlocke che si chiude ancora. Test sugli stati. **Serve il `.srm`** dell'utente vicino al Monte Argento |
| 3c | **Red's Path** (D10) e la storia di Oak | Sonnet | le otto palestre in emulatore, prima e dopo la sfida; capopalestra al Dojo; premi e ordine invariati; test esistenti di Red's Path verdi |
| — | **Sosta**: l'utente gioca le fasi 1-3c. Se l'effetto non c'è, si passa alla 7 e si chiude: la storia regge da sola | — | decisione dell'utente |
| 4 | **Mappa del giardino**, Bill in casa, porta sul retro | Sonnet | screenshot giorno e notte; si entra e si esce da ogni casella dei warp; porta chiusa prima della 16ª medaglia; nonno, teletrasporto e *A Shadow in the Fog* invariati; ROM sotto il 98 % |
| 5 | **I sei Pokémon**: lotte senza cattura, rivincita, Uovo, voce del libro | Opus | ognuno battuto, perso e fuggito; non si catturano (Ball in lotta e lancio sulla mappa); randomizer e level scaling non li cambiano; Uovo con squadra e box pieni; test su stati e premio dato una volta |
| 7 | **Vetrina e documenti**: README, *At a glance*, FAQ, CHANGELOG, regola `what_red_left.md`, `test-coverage.md` | Haiku | l'utente approva l'apertura del README e il sottotitolo; `/doc-sync` senza mancanze |
| 8 | **Revisione finale** e PR in `master` | Opus | `/pr-review` sull'intero diff, `make check BUILD=hns TEST_SCOPE=core`, `smoke.py --maps`, ROM consegnata |

## 6. Scartato, e perché

- **Il giornale che dà Red per scomparso, e Red che non vuole essere trovato** (31/12): toppe che complicavano (D21).
- **La macchina data dalla madre** (fino al 31/12): fuori posto per una madre in pensiero (D15).
- **Le foto lasciate da Red** (prima versione, 30/12): estranei con foto private, e un Red in posa.
- **Schermata per i ritagli**: scelta dell'utente (D6). Si può aggiungere dopo senza toccare i bit.
- **Green che compare a Cannella dopo il racconto di Oak**: una coincidenza comoda, nessuno l'avrebbe creduta.
- **Green prigioniera sott'acqua**, tenuta in vita dai suoi Pokémon per un anno: difficile da credere, e
  troppo cupa per il tono scelto.
- **Red che resta sul monte** (prima versione): saputo di Green, non ha più motivo di starci.
- **Red con le medaglie di Johto**: contraddice le targhe delle palestre e la Tana del Drago.
- **Prendersi i Pokémon di Red** (prima idea del giardino): aspettano lui, non un altro allenatore.
- **Missione obbligatoria per sfidare Red**: bloccherebbe i salvataggi attuali e chi salta le missioni.
- **Toccare TcloneR, censimenti e alfa**: restano com'erano, solo meno in vista nel README.
