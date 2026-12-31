# Piano: What Red Left Behind

**Stato (30/12): scritto, nessuna fase fatta.** Branch: `plan/what-red-left-behind` (da creare
dopo l'unione di questo file in `master`). Prossima: fase 0, la pagina dei dialoghi.

## 1. Cosa si fa

Scene in ordine con bozze di dialogo: [`what-red-left-behind-story.md`](what-red-left-behind-story.md). Versione per i
giocatori, con spoiler nascosti: [`RED_STORY.md`](../plus/RED_STORY.md). Se non vanno d'accordo, vale questo piano.

Dare alla hack un'identità che si racconti in una frase: **Red è sul Monte Argento perché crede di
aver perso un'amica. Lei è viva e lo cerca da un anno. Tu sei l'unico che può dirglielo.** Molto c'è
già (Red's Path, *Oak's Starters*, *Eevee in the Sun*, *Blue Tea*, i vecchi Superquattro): mancano il
filo e il finale.

**Il motore è uno solo: Red crede morta Green, e lassù nessuno può dirgli che è viva.** A casa lo sanno tutti: Green e la
madre lo cercano insieme da un anno. Se una scena chiede un'altra motivazione, si toglie la scena.

| | Vuole | Non sa |
| --- | --- | --- |
| Red | stare solo, si sente in colpa | che Green è viva |
| Green | ritrovarlo e riportarlo a casa | dov'è, e che lui la crede morta |
| Madre | riaverlo a casa | perché non torna |
| Donna del Percorso 26 | niente | chi era quel ragazzo, e di chi è il cappello |

Per il resto del mondo Red è in viaggio: è uno che non parla e non scrive. Gli altri raccontano solo un ricordo.

**La storia vera** (il giocatore la ricostruisce, nessuno la racconta tutta):

- Tre anni fa Red batte il Team Rocket e diventa Campione. Lascia il posto e parte per Johto con
  **Green**. Lui non parla: ai giornalisti risponde lei.
- Per circa due anni girano Johto. Red batte i capipalestra e se ne va **senza ritirare le medaglie**.
- Finita Johto, la prossima tappa è il **Monte Argento, da salire insieme**. Ci stanno andando quando, un anno fa,
  erutta il vulcano di Cannella. Corrono ad aiutare; il mare bolle, i Lapras fuggono tutti e uno porta via
  Green. Red trova solo il suo cappello e la crede morta.
- Red lascia a Oak un Charmander salvato dalle macerie, poi si ferma due giorni dalla donna del Percorso 26 e le
  lascia il cappello. **Intanto Green, tornata, lo cerca per prima cosa sul Monte Argento, dove dovevano andare: non c'è nessuno.** Lui ci
  sale subito dopo, da solo, per finire il viaggio che avevano cominciato.
- Da allora Green lo cerca dappertutto, d'accordo con la madre, e sul monte non è più tornata: "senza di me non ci va". Sta benissimo.
  **L'unico a non saperlo è lui.**

**Come la scopre il giocatore:**

1. **Cinque ritagli a Johto** (§3), buffi e su imprese vere. In quattro c'è "la ragazza che era con
   lui"; nel quinto, dopo l'eruzione, solo l'impronta di Pikachu. **Che sia Red non è un segreto**
   (a Kanto è famoso): a Johto qualcuno ha il dubbio e ci scherza. Il mistero è perché è sparito e chi è lei.
2. **Green, lungo la strada**: una ragazza senza nome, incontrata tre volte a Johto (§3), segue le stesse tracce.
3. **La donna del Percorso 26** riconosce il ragazzo nei ritagli e ti dà il **cappello** che lasciò (D16). Una ragazza
   ne aveva uno uguale, nuovo: **il collegamento lo fa il giocatore**.
4. **La madre** scherza sui ritagli, poi vede il cappello: è di Green, quindi lui la crede morta. Ti chiede di
   portarglielo. **Green**, a Cannella, capisce e te lo ridà per Red, con dentro la **ricevuta della multa**.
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
| D12 | Green si incontra **più volte durante la storia** mentre segue le sue tracce, senza dire chi cerca. Il giocatore unisce le due metà davanti al cappello, sul Percorso 26; Green le unisce a **Cannella** |
| D13 | **La ricevuta della multa** nel cappello: il cappello da solo non prova niente (l'ha lasciato lui), la ricevuta ha la data e la firma di lei |
| D14 | **Green arriva a Cannella dopo che Blue è partito** (15 medaglie, `CinnabarIsland_EventScript_BlueLeaves`): si conoscono e parlerebbero di Red. Così la ricevuta non resta in tasca per tutta Kanto |
| D15 | **La madre chiede aiuto per ritrovarlo**, non una foto. Sa che Green è viva e la aiuta; dal cappello capisce che Red non lo sa. Non glielo dice per telefono: lo porti tu |
| D16 | **La donna del Percorso 26 parla solo se hai gli altri quattro ritagli**: senza, cura e basta, con le battute di oggi, e nessuno dice "torna quando li hai". Con i quattro riconosce il ragazzo, dà la pagina del libro e il **cappello sporco di cenere**, e chiede di portarli a sua madre, a Biancavilla. Green da lei si è solo curata i Pokémon: la donna non ha fatto due più due |
| D17 | **La foto si fa a casa**, nell'epilogo, non in vetta (sostituisce la prima scelta) |
| D18 | **Red's Path prima della sosta** (fase 3c): fra la madre e Cannella tiene viva la storia |
| D19 | La foto di Espeon della signora di Azzurropoli **l'ha spedita Green**: una riga in più, nella fase 3c |
| D20 | **Nessuno dice che Red è sul monte**. Green: "lassù ci sono già stata, non c'era nessuno". Ci era andata per prima cosa perché era la loro prossima tappa, e non ci torna perché "senza di me non ci va". Per questo cerca altrove e non viene con te; il dubbio su *quando* ci sia stata viene al giocatore |
| D21 | **Un motore solo** (§1): via il giornale che lo dà per scomparso, Red che non vuole essere trovato, Green che tace |
| D22 | **Il libro riporta un dubbio, non un ordine**: ogni dialogo contiene un indizio, e il libro lo ripete come pensiero del giocatore. Mai "vai lì e parla con quello" (§3, *Gli indizi*) |
| D23 | **Lapras e Lorelei**: Green dice solo "scappavano tutti". La missione di Lorelei racconta già che il mare si scaldò e i Lapras se ne andarono (`elite_four_quests.inc`, `LoreleiStory`): li collega il giocatore, senza battute nuove da lei |
| D24 | Green **sfida i capipalestra per farli parlare**, ma non ritira le medaglie ("quando c'è anche lui"): le targhe di Johto portano solo il nome del giocatore |
| D25 | **Oak non ha il cappello**: abita accanto alla madre, saprebbe che Green è viva. Tiene il racconto del Charmander e apre il monte |
| D26 | **Il gancio**: il signore di Violapoli è curioso e chiede di tenergli da parte altre storie su quel ragazzo |

Paletti: Red resta **battibile senza la missione**, come oggi; i ritagli sono sottomissioni di **una
sola voce** del libro; il resto del gioco non si tocca.

**Proposte di Claude, da confermare con l'utente:**

- *Prima di chiudere la fase 0*: **l'oggetto di Green**. È solo un mezzo (utente, 31/12): può essere una
  borsa, un Pokémon, altro. Deve reggere tre cose: far collegare la ragazza al giocatore, farsi riconoscere dalla
  madre, non dire niente alla donna del Percorso 26. Consigliato il **cappello**: si vede sullo sprite. Qui sotto
  "cappello" vale per l'oggetto scelto.
- *Prima della fase 3b*: **il finale di Blue**. È il terzo della storia e oggi non chiude. Consigliato: niente scena nuova;
  dopo l'epilogo vale la battuta che c'è già (*"He laughed so hard that he had to sit down"*) e lui, in palestra, smette
  di chiedersi dove sia Red.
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
   La donna non dice "morta": dice che il ragazzo non ha voluto guardarlo. Green scherza sempre, tranne una volta.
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
| Porto di Olivinopoli | scende dalla nave dopo un altro giro a vuoto; chiede di un ragazzo che non risponde quando gli parli. "No? Tipico." | cerca qualcuno |
| Ebanopoli | ha sfidato Sandra per farla parlare e ha pagato lei la multa: "mi deve dei soldi" | conosce il ragazzo dei ritagli |
| Percorso 26-27 | guarda il Monte Argento: "dovevamo salirci insieme. Ci sono andata per prima cosa: nessuno." L'unica volta che non scherza; il cappello nuovo | cerca da tanto |
| Cannella | torna sempre dove l'ha perso | l'amico, l'eruzione, i Lapras |

- **Quando c'è**: ogni incontro di Johto vale da solo, in qualunque ordine, e sparisce dopo averle parlato. A Cannella
  arriva quando la madre ha visto il cappello **e Blue è partito**. Da lì gli incontri saltati a Johto spariscono, e la
  scena di Cannella deve reggere anche senza; così pure quella della donna del Percorso 26, che accenna alla ragazza.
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
| 12 | donna che cura, Percorso 26 (4,4) | `Route26_House1_EventScript_HealWoman` (4) | libro degli ospiti | **dopo l'eruzione**: solo l'impronta di Pikachu, e nessuna ragazza. Con la pagina, il cappello |

- **La donna di Fiorlisopoli è la moglie di Furio**, non una passante: dà la MN Volo. La sua scena
  viene prima; il ritaglio dopo. Il signore di Violapoli racconta già del *"young kid"*.
- I primi quattro ritagli si trovano **in qualunque ordine**: nessun testo può dare per visto un altro. Il quinto
  arriva sempre per ultimo (D16). La ragazza assente nel quinto si nota solo leggendo.
- I ritagli non scadono: i testimoni restano lì anche dopo la Lega. Chi ne ha saltato uno deve tornare a Johto.

**Gli indizi** (D22; bozze di Claude, testi dell'utente). Il libro ha due righe e un luogo per passo
(`struct QuestStep`, `include/quest_log.h:17`); il luogo può essere vago, come *"Somewhere in Kanto"* di *Blue Tea*.

| Dopo | Nel dialogo | Nel libro | Luogo |
| --- | --- | --- | --- |
| Violapoli | "lei voleva vedere il mare" | Cercavano il mare. Ma quale porto? | Da qualche parte a Johto |
| Olivinopoli | "chiese che isola fosse quella laggiù" | Guardavano un'isola, al largo. Ci saranno andati? | idem |
| Fiorlisopoli | "lei parlava di aria fredda e di draghi" | Aria fredda e draghi. Dove si trovano insieme? | idem |
| Ebanopoli | "andavano verso Kanto, a piedi: lei parlava di una montagna" | Verso Kanto a piedi. Li avrà visti qualcuno? | Verso Kanto |
| Percorso 26 | "portalo a sua madre, a Biancavilla" | Un cappello sporco di cenere. Sua madre saprà di chi è? | Biancavilla |
| madre | "torna sempre dove l'ha perso" | Green torna sempre dove l'ha perso. Un posto pieno di cenere? | Da qualche parte a Kanto |
| Green | "lassù ci sono già stata, nessuno" | Sul Monte Argento Green non ha trovato nessuno. Ma quando ci è andata? | ? |
| vetta | Red scende dal monte | Sarà arrivato a casa? | Biancavilla |

- **Ordine sparso**: il libro mostra l'indizio che porta al **primo ritaglio mancante**. Se quel dialogo non è
  ancora stato sentito, un testo generico: "La storia ha un buco. Dove sono stati, prima?".
- **La ragazza non compare mai nel libro** prima della madre: collegarla al cappello è compito del giocatore.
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
| Bit di sottomissione | 24 (8-31) | 22 (**ne restano 2**: 14 e 31) |
| Flag | 2 (0x4FD-0x4FE) | 0 |
| Var | 0 | 0 |
| ROM | 96,39 % (avviso della CI al 98 %) | una mappa piccola e testi |

**Nessuna migrazione.** Le due missioni sono `QUEST_SOURCE_FUNC` con sottomissioni
`QUEST_SOURCE_OWN`: lo stato si calcola dai bit, che nei salvataggi vecchi sono zero (missione mai
iniziata). Bit in coda, mai rinumerati:

| Bit | Significato |
| --- | --- |
| 8-12 | ritaglio 0-4 ricevuto (il 12 porta anche il cappello) |
| 13 | ritagli e cappello mostrati alla madre, che chiede aiuto |
| 14 | libero |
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
| 0 | **Pagina dei dialoghi** (niente codice): una voce per battuta come in `side-quests-3`, con scena, limiti di riga e chi sa che cosa. Ritagli, madre, Green, vetta, epilogo; capipalestra dopo; giardino in una seconda parte. **La pagina fatta prima del 31/12 ha la storia vecchia (foto)**: vanno rifatte le voci di testimoni, madre, vetta ed epilogo, e aggiunta Green, salvando ciò che l'utente ha già scritto | Sonnet | l'utente ha scritto le battute delle fasi 2 e 3 (capipalestra compresi); ogni voce rivista e tradotta |
| 1 | **Fondamenta**: id e voce del libro, bit, `WhatRedLeft_GetState` unico lettore (script, libro, punti esclamativi), tre strumenti chiave **in coda** (ritagli, cappello, cappello con la ricevuta) | Opus | build verde; test: ogni stato da bloccata a finita, ritagli in ordine sparso con l'indizio giusto a ogni combinazione, bit vecchi (0-7) intatti, e falliscono senza la modifica; `.sav` esistente: missione bloccata, *Living Fossils* e *Cat Burglars* invariate |
| 2 | **I cinque testimoni** con i loro punti esclamativi, **e i tre incontri con Green a Johto** | Sonnet | in emulatore ogni ritaglio si riceve una volta sola; Green con la palette giusta, incontri in ordine sparso, saltati e ripresi, al massimo 16 oggetti vivi; la moglie di Furio dà ancora Volo, la donna del Percorso 26 cura ancora e parla solo con i quattro ritagli; ogni passo del libro in chiaro e scuro; test sui punti esclamativi |
| 3a | **Madre e Green**, e l'abitante di Cannella che accenna alla ragazza prima delle 15 medaglie | Sonnet | in emulatore dalla madre alla ricevuta, anche senza averla mai incontrata a Johto; Green a Cannella solo dopo la madre e dopo la partenza di Blue; *Oak's Starters* e *Blue Tea* invariate, a metà e finite; Rocket di Biancavilla e Cannella invariati. Test sugli stati |
| 3b | **Vetta ed epilogo**: titoli, casa, foto, Red fra casa e monte, battute di Biancavilla e di Blue | Opus | in emulatore: Red battuto **senza** missione come oggi; con il cappello, per tutte e due le sue squadre; sconfitta e secondo tentativo (la scena del cappello non si ripete); Red a casa e in vetta alle ore giuste; titoli, ricarica, epilogo; dopo, Red si trova e si risfida; Nuzlocke che si chiude ancora. Test sugli stati. **Serve il `.srm`** dell'utente vicino al Monte Argento |
| 3c | **Red's Path** (D10) e la storia di Oak | Sonnet | le otto palestre in emulatore, prima e dopo la sfida; capopalestra al Dojo; premi e ordine invariati; test esistenti di Red's Path verdi |
| — | **Sosta**: l'utente gioca le fasi 1-3c. Se l'effetto non c'è, si passa alla 6 e si chiude: la storia regge da sola | — | decisione dell'utente |
| 4 | **Mappa del giardino**, Bill in casa, porta sul retro | Sonnet | screenshot giorno e notte; si entra e si esce da ogni casella dei warp; porta chiusa prima della 16ª medaglia; nonno, teletrasporto e *A Shadow in the Fog* invariati; ROM sotto il 98 % |
| 5 | **I sei Pokémon**: lotte senza cattura, rivincita, Uovo, voce del libro | Opus | ognuno battuto, perso e fuggito; non si catturano (Ball in lotta e lancio sulla mappa); randomizer e level scaling non li cambiano; Uovo con squadra e box pieni; test su stati e premio dato una volta |
| 6 | **Vetrina e documenti**: README, *At a glance*, FAQ, `RED_STORY.md` (testi veri al posto delle bozze, via gli avvisi "in the works" e "planned"), CHANGELOG, regola `what_red_left.md`, `test-coverage.md` | Haiku | l'utente approva l'apertura del README e il sottotitolo; `/doc-sync` senza mancanze |
| 7 | **Revisione finale** e PR in `master` | Opus | `/pr-review` sull'intero diff, `make check BUILD=hns TEST_SCOPE=core`, `smoke.py --maps`, ROM consegnata |

## 6. Scartato, e perché

- **Il cappello da Oak, e Green che tace per un anno** (31/12): bastava una frase tra vicini di casa per finire la storia (D25).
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
