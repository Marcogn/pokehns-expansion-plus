# Piano: What Red Left Behind

**Stato (02/01): fase 0 in corso**. Skill `story-check` fatta, pagina pronta: l'utente deve scrivere. Branch:
`plan/what-red-left-behind`. Alla fine della fase 0: revisione, traduzione e la sezione
"Fase 0, com'è stata fatta".

**Pagina**: artifact `de7fc4df-935a-4e82-bc47-9dd77b02fd5c`
(<https://claude.ai/artifact/UUZMxnCUckFgHp1eW64Jfu>), collezione `dialoghi`, un documento per
voce: `<sezione>-<battuta>`, `<sezione>-<nome>`, `<sezione>-scelta-<chiave>`, con `text`,
`claude` ("la scrive Claude"), `note`. Sezioni: `base`, `ritagli`, `testimoni`, `green`,
`libro` (fase 2), `madre`, `cannella`, `vetta`, `epilogo` (3a, 3b), `palestre`, `revisione`
(3b, 3c), `missioni` (3d), `petrel` (3e). Una voce con un id non più in pagina compare in "Da ricollocare".
Si legge con `db_list`. **Non ripubblicarla mentre l'utente scrive.** Rifatta l'01/01 e il 02/01
(Petrel, "che cosa vuole"): tutte e due le volte il database era vuoto. Le bozze sono passate da
`story-check`: i 27 punti, con le proposte, sono nella pagina ("Controllo delle bozze"), **non ancora decisi**.

## 1. Cosa si fa

Scene in ordine con bozze di dialogo: [`what-red-left-behind-story.md`](what-red-left-behind-story.md). Versione per i
giocatori, con spoiler nascosti: [`RED_STORY.md`](../plus/RED_STORY.md). Se non vanno d'accordo, vale questo piano.

Dare alla hack un'identità che si racconti in una frase: **Red ha cercato Green per mesi, e si è fermato ad aspettarla nell'unico
posto dove nessuno crede che sia. Lei è tornata, e sta venendo a prenderlo.** Molto c'è già (Red's Path, *Oak's Starters*,
*Eevee in the Sun*, *Blue Tea*, i vecchi Superquattro): mancano il filo e il finale.

**Il motore è uno solo: vogliono ritrovarsi.** L'ostacolo è uno solo: il monte, chiuso e in piena tormenta. Se una scena chiede
un'altra motivazione, si toglie la scena.

| | Vuole | Fa | Sa | Non sa |
| --- | --- | --- | --- | --- |
| Red | ritrovare Green | cerca per mesi, poi aspetta nel posto giusto | che un Lapras può averla salvata | che è tornata |
| Green | riprenderselo | torna, chiede a Oak, e al suo no si guadagna il passaggio | dov'è lui | come convincere gli altri |
| Madre | riaverli a casa | tiene insieme le notizie di tutti | "mi resta l'ultima tappa, la aspetto lì" | se Green ha ragione |
| Oak | non perdere nessun altro | controlla, e non trova tracce | che né il guardiano né il Centro Pokémon l'hanno visto | che Red è salito in volo, con la tormenta |
| Lorelei | riportare i Lapras a casa | lascia la Lega e li chiama ogni notte | che Red cerca Green | dove l'abbiano portata |
| Blue | far finta di niente | sta davanti al vulcano | che Red manca | dove sia |
| Donna del Percorso 26 | niente | dà un letto e il telefono | che Red è ripartito in volo | che qualcuno lo cerchi |
| Il giocatore | sapere com'è finita | raccoglie i pezzi e arriva in vetta per primo | | |

**La storia vera** (base dell'utente, rivista il 01/01; il giocatore la ricostruisce a pezzi). Ogni passo è la conseguenza del
precedente:

1. Tre anni fa Red batte il Team Rocket e diventa Campione. Poi gira Johto per circa due anni con **Green**. Batte i
   capipalestra e se ne va **senza ritirare le medaglie**. Resta una tappa sola, scelta da lei: il **Monte Argento**.
2. Un anno fa erutta il vulcano di Cannella, e invece di salire corrono ad aiutare. Il mare si scalda e i Lapras impazziscono.
   Green ne **riconosce** uno: è quello che Red aveva liberato alle Spumarine dopo la Lega, e c'era anche lei. Lascia lo zaino con
   le Ball sulla riva e gli sale in groppa per calmarlo, ma lui scappa col branco e si immerge. Red e Blastoise si tuffano subito,
   e non li trovano. **A Cannella la danno tutti per morta.**
3. **Red no.** Quel Lapras è stato suo: non la lascerebbe annegare. Va alle Spumarine: il branco è già fuggito, ma c'è **il suo
   cappello**. Allora va da **Lorelei**, che li studia: "Trova lui e trovi lei". Lui parte; lei lascia la Lega per
   richiamarli, e da allora li chiama ogni notte.
4. Prima di partire porta a Oak il Charmander delle macerie, lascia lo zaino di Green alla madre e le dice: **"Non torno finché non la
   trovo"**. Chiede nei porti dove portano le correnti, e agli amici del viaggio se lei si sia fatta viva. **Telefona a casa ogni settimana.**
5. Il Lapras ha lasciato Green su **un'isola che sulle carte non c'è**. La curano lì, per mesi. Non c'è telefono, e la nave passa
   **due volte l'anno**. La prima la perde: ha ancora la febbre. Nel sonno diceva solo "Cannella", quindi gli abitanti affidano a
   quella nave una lettera per Cannella. Che non c'è più. Guarita, prova con una zattera: dura undici minuti.
6. Dopo dieci mesi Red chiama dal Percorso 26: **"Mi resta l'ultima tappa. La aspetto lì"**. La madre non sa quale sia. Lui vola sul
   Monte Argento con Charizard, in mezzo alla tormenta. Lei non c'è, ma è il posto che aveva scelto: se sta bene, prima o poi ci
   va. **Resta ad aspettarla.** Lassù il telefono non prende.
7. **Pochi giorni dopo** arriva la seconda nave, a Olivinopoli, e ne scende Green. Il giocatore è lì.
8. Green corre a casa. La madre le ripete la telefonata e lei capisce subito. Oak chiama il guardiano e il Centro Pokémon ai
   piedi del monte: nessuno ha visto Red, e con quella tormenta non si vola. "Ne ho già quasi persa una." Sale solo chi ha
   **sedici medaglie**. Green riprende le sue Ball e va a prendersele.
9. Il giocatore arriva alla sedicesima **un passo prima di lei**.

**Tempi, da rispettare nei testi:** eruzione un anno fa; Red in viaggio fino a **poche settimane fa**; Green tornata **durante** il
viaggio del giocatore, quando lui è già a Olivinopoli. Quindi Violapoli dice "il mese scorso", la donna del Percorso 26 "qualche
settimana fa", e prima di Olivinopoli **nessuno** può aver visto Green di recente.

**Come la scopre il giocatore:**

1. **Quattro ritagli a Johto** (§3), buffi e su imprese vere, del viaggio in due. Chi li ha aggiunge che lui è ripassato **da solo**.
   **Che sia Red non è un segreto**: la domanda è dove sia finita lei.
2. **Green, lungo la strada**: una ragazza senza nome scende da una nave e chiede che mese è. Poi la ritrovi che colleziona medaglie.
3. **La donna del Percorso 26** ha dato a Red un letto e il telefono. Ti dà la pagina del libro degli ospiti: l'**ultima traccia**.
4. **La madre** scherza sui ritagli, poi davanti alla pagina smette e ti racconta la telefonata. **Green**, a Cannella, racconta
   il Lapras e l'isola. Sa dov'è Red, nessuno le crede, e le manca una medaglia.
5. **La vetta**: Red ha in mano il cappello. Vi guardate e si lotta, come oggi. **Poi arriva Green: "Quello è mio!"** Titoli di coda.
6. **Epilogo**: a casa sua, con la madre e Green. La foto si fa qui, tutti insieme: la scatti tu, e finisce appesa.

Intorno, senza che la storia ne dipenda: **Red's Path** raccontato come ricordo dei capipalestra, e la
**vetrina** (README e *At a glance* aprono con la storia, le comodità dopo).

### Obiezioni, e la risposta che sta nei testi

Passata critica del 01/01. **Chi scrive i dialoghi deve mantenere queste risposte**: se una battuta ne cancella una, il buco torna.

| Obiezione | Risposta | Chi la dice |
| --- | --- | --- |
| Perché Red non avvisa nessuno? | Lo fa: parla con la madre e chiama ogni settimana | madre |
| Perché nessuno avvisa Red che lei è viva? | Quando lei torna, lui è già lassù, e non c'è segnale | madre |
| Perché Green non telefona per dieci mesi? | Isola senza telefono, nave due volte l'anno, prima febbre e poi attesa | Green |
| E chi l'ha curata? | Ha scritto a Cannella, l'unica parola che lei diceva. Cannella era sepolta | Green |
| Perché i suoi Pokémon non la aiutano? | Le Ball erano nello zaino, sulla riva | Green |
| Perché Green sale su un Lapras impazzito? | Lo conosceva, e lui conosceva lei | Green |
| Red ha un Lapras: perché non lo usa per cercarla? | L'aveva liberato, ed è proprio quello | Blaine, Green |
| Una sensitiva non poteva trovarlo? | Ci ha provato: vede solo bianco | Sabrina |
| Lorelei conosce Red: perché non glielo dice? | Non l'ha salvata lei: la sta cercando anche lei | Green |
| Dov'è la famiglia di Green? | È cresciuta in casa di Red | madre |
| Perché Oak non manda nessuno, nemmeno Lance? | Ha controllato e non c'è traccia. Nella tormenta non manda gente per un'impressione | madre, Green |
| Perché Green non sale di nascosto, o in volo? | Il guardiano, e lei non ha un Charizard | Green |
| Al Centro Pokémon ai piedi del monte non l'hanno visto? | È atterrato in cima e non è mai sceso | madre |
| Perché Red non scende a telefonare? | Sono settimane, non mesi, e teme che lei arrivi proprio quel giorno | madre: "è testardo" |
| Perché la donna non ha detto niente? | Nessuno gliel'ha chiesto. Green passa di fretta: il posto lo sa già | donna, Green |
| La madre sapeva tutto: a che serve il giocatore? | Porta l'ultima notizia di Red, ed è il primo che **può** salire | madre |
| Perché lottare invece di dirgli che è viva? | Due Allenatori si guardano e si lotta. Lei arriva subito dopo | — |
| Otto medaglie in poche settimane? | La sua squadra ha due anni di viaggio con Red: le mancavano solo le medaglie | Green, di passaggio |
| Perché Green non sale per prima? | Le manca Blue. Oak poi la trattiene dieci minuti con i complimenti | Green |

**Le coincidenze sono due, e tutte e due creano guai**: la lettera spedita a una città sepolta, e i pochi giorni fra la partenza di
Red e il ritorno di Green. **Nessuna risolve niente**: Green arriva in vetta perché se l'è guadagnato. Non aggiungerne altre.

## 2. Decisioni prese (utente, 30/12 - 01/01)

| # | Decisione |
| --- | --- |
| D1 | **Niente foto di Red in giro** (31/12, cambia la prima versione): non è uno che si mette in posa, e degli estranei non avrebbero sue foto private. Al loro posto **ritagli e documenti** scritti da altri, dati in copia |
| D2 | I ritagli parlano di **imprese vere**, con ironia, e contengono una storia nella storia |
| D3 | **Green è viva** e vuole riprenderselo; Red **non sa se lo sia, ma spera**. Niente prigionia sott'acqua |
| D4 | Dopo il finale Red **torna a casa**; sul monte sale ad allenarsi, e la rivincita resta |
| D5 | La storia si apre **da Violapoli, subito** |
| D6 | **Solo testo e libro**: nessuna schermata nuova, né per i ritagli né per la foto |
| D7 | **I dialoghi li scrive l'utente** in italiano nella pagina; Claude traduce e rivede con franchezza (`/add-quest` §1) |
| D8 | **Cinque testimoni** già presenti a Johto (§3) |
| D9 | **Niente giardino di Bill** (31/12, annulla la prima scelta): vedi §6 |
| D10 | Red's Path: **racconta il capopalestra**, l'aiutante **resta con il visore** e consegna il regalo. Via la festa annuale e i "great prizes" (D32). Lotte, squadre, ordine, premi e salvataggi uguali |
| D11 | A storia finita Red è **a casa di sera e di notte**, in vetta di mattina e di giorno. Chi non la finisce lo trova sempre in vetta |
| D12 | Green si incontra **più volte durante la storia**, senza dire il suo nome. Il nome lo dice la madre |
| D13 | **Niente oggetti da consegnare**: il giocatore porta solo i ritagli. Il cappello **ce l'ha Red**. La multa resta come battuta |
| D14 | **Green arriva a Cannella dopo che Blue è partito** (15 medaglie, `CinnabarIsland_EventScript_BlueLeaves`): due scene insieme si tolgono forza |
| D15 | **La madre racconta la telefonata e chiede aiuto**. Sa di Green e le crede a metà: "Oak dice che è impossibile" |
| D16 | **La donna del Percorso 26 parla solo se hai gli altri quattro ritagli**: senza, cura e basta, con le battute di oggi, e nessuno dice "torna quando li hai". Sa benissimo che era Red: **non sa che lo cercano**. Gli ha dato un letto e il telefono; è ripartito in volo prima dell'alba, e non ha visto da che parte |
| D17 | **La foto si fa a casa**, nell'epilogo, non in vetta |
| D18 | **Red's Path prima della sosta** (fase 3c): fra la madre e Cannella tiene viva la storia |
| D19 | La foto di Espeon della signora di Azzurropoli **l'ha spedita Green** durante il viaggio: una riga in più, nella fase 3c |
| D20 | **Green dice dov'è Red, e nessuno può confermarlo**. Oak ha buone ragioni per non crederle, e non cambia idea: il monte lo apre al giocatore per le sedici medaglie, come oggi. **Nessuna prova a metà Kanto**: se ci fosse, aspettare sette palestre sarebbe assurdo |
| D21 | **Un motore solo** (§1): via il lutto, il giornale che lo dà per scomparso, Red che non vuole essere trovato, l'appuntamento capito male |
| D22 | **Il libro riporta un dubbio, non un ordine**: ogni dialogo contiene un indizio, e il libro lo ripete come pensiero del giocatore. Mai "vai lì e parla con quello" (§3, *Gli indizi*) |
| D23 | **Lorelei non ha salvato Green** (01/01, corregge la versione precedente): conosce Red e l'avrebbe avvisato. È lei a dargli la pista dei Lapras, e li richiama **anche per Green**. I suoi testi di oggi restano identici, tranne la battuta dell'uovo (fase 3d) |
| D24 | Green **raccoglie le medaglie** perché aprono il monte. Le targhe di Johto restano com'erano: "La targa? La stanno ancora incidendo" |
| D25 | **Oak sbaglia in buona fede**: tiene il racconto del Charmander e apre il monte solo a chi ha sedici medaglie. La sua posizione la riferiscono la madre e Green: non ha scene nuove |
| D26 | **Il gancio**: il signore di Violapoli è curioso e chiede di tenergli da parte altre storie su quel ragazzo |
| D27 | **Red sale una volta sola e resta** ad aspettare: niente visite mensili |
| D28 | **Prima la lotta, poi Green**: se sapesse che è viva non lotterebbe, correrebbe giù |
| D29 | **Il ricovero è sull'isola**: mesi di cure, poi l'attesa della nave. Green torna **durante** il viaggio del giocatore, così nessuno ha avuto mesi per avvisare Red |
| D30 | **Red non è muto**: è come Link, parla ma non lo si legge. I personaggi riferiscono che cosa ha detto; è di poche parole, non silenzioso. In vetta restano i suoi puntini di oggi |
| D31 | **La macchina fotografica Green ce l'ha già** (proposta di Claude): gliel'ha data la madre il giorno del ritorno. Dopo mesi di ricerca non farebbe una deviazione prima di salire. In vetta è gelata |
| D32 | **Red's Path non è un evento** (01/01). Il visore è l'**archivio delle lotte ufficiali** della Lega, che le palestre usano per allenarsi. Il capopalestra ha un motivo suo: non sa ancora come ha perso contro quel ragazzo, e vuole vedere te. L'ordine è quello del viaggio, perché la squadra di Red cresce a ogni tappa. **Otto volte sei Red, la nona ce l'hai davanti.** Ricordi in §3 |
| D33 | **Il Lapras di Green è quello di Red** (01/01): in Red's Path ce l'ha da Blaine in poi, in vetta no. L'ha liberato alle Spumarine dopo la Lega. Blaine dice solo che l'ha liberato, Green solo che lo conosceva: **il collegamento lo fa il giocatore** |
| D34 | **Ritocchi alle altre missioni** (01/01, fase 3d): battute e piccoli agganci, nessuna lotta nuova. Tabella in §3, *Le altre missioni* |
| D35 | **La lotta con Petrel chiude *Rocket Infiltrators*** (01/01, fase 3e): due contro due con Bellocchio. Sta in questo piano per non aprirne un altro, ma **con la storia di Red non c'entra**: nessun testo li collega. Scena e fatti in §3, *Il finale dei Rocket* |
| D36 | **Ogni dialogo passa dalla skill `story-check`** (01/01): la crea la fase 0, le fasi 2-3e la usano su ogni testo prima della traduzione. Com'è fatta: §3, *La skill dei dialoghi* |
| D37 | **Scelte della fase 3e** (utente, 02/01): alleato **Bellocchio**, con la schiena disegnata da zero (ripiego: Lance, se non convince); Petrel Lv. 62-64 con **Forretress, Tyranitar e Magcargo**, la sua squadra di sempre cresciuta; recluta Lv. 60, tre Pokémon ancora da proporre; premio **una Master Ball** |

Paletti: Red resta **battibile senza la missione**, come oggi; i ritagli sono sottomissioni di **una
sola voce** del libro; il resto del gioco non si tocca, tranne le battute della fase 3d e la scena della 3e.

**Dalla revisione di tutte le missioni collegate (01/01), adottate salvo veto dell'utente** (ognuna è una o due battute):

- **La madre prima della missione** (3a). Oggi dice *"He hasn't called either, so I have no idea where he is or what he's been
  doing"*, e poi che lui *"is doing what he wants to do"*: con la storia nuova non torna, perché chiamava ogni settimana. Diventa
  "Chiamava ogni settimana. Adesso non più", senza nominare Green.
- **Oak chiude il racconto del Charmander** (3c): "Non si è fermato nemmeno per il tè. Doveva trovare qualcuno." È sempre vera,
  prima e dopo il finale, e dà a Oak un posto nella storia senza scene nuove.
- **La battuta di Lorelei** (3b), a epilogo visto e missione sua finita: "GREEN è passata. Il LAPRAS è andato da lei prima che
  potessi dire una parola." È il primo che ha risposto al richiamo: chiude anche il Lapras, e fa sorridere chi ha il suo uovo.
- **Blue chiude il triangolo** (3b e 3c). Giovanni è l'ultima sfida, a 16 medaglie, quindi è lui a mandarti in vetta: "Se lo trovi,
  digli che il tè era troppo dolce". Dopo l'epilogo vale la battuta che c'è già (*"He laughed so hard that he had to sit down"*).
- **Madre e Green non fanno comizi** (3a): la prima volta **al massimo 5 caselle di testo** ciascuna, quelle che servono alla
  trama. Il resto (lettera, zattera, Lorelei, Oak) arriva **parlandoci di nuovo**. Nella scaletta sono tutte di fila solo per leggerle.

### Tono (utente, 31/12)

**Deve far sorridere con un nodo in gola, non far piangere.** Il rischio non è tanto la tristezza
quanto la monotonia: cinque persone che sospirano pensando a Red stancano alla terza. Il modello è
*Blue Tea* (Blue: il tè era troppo dolce; Daisy: finisce sempre la tazza). Vale per chi scrive, chi
rivede e chi traduce; le battute tra virgolette sono esempi, non testi da usare.

1. **Ritagli buffi, documenti tutti diversi**: mai cinque articoli su un eroe misterioso.
2. **I testimoni lo ricordano con simpatia**, ognuno a modo suo. Il ritorno di Red da solo è **una frase**, non un lamento, e
   non tutti lo raccontano allo stesso modo.
3. **La madre non piange, ma si vede che è in pensiero**: pratica e ironica sui ritagli ("Una multa.
   Questa mi mancava."), poi smette di scherzare e chiede aiuto. Una volta sola, in poche righe.
4. **Al posto della paura, l'ironia**: chi la credeva morta se l'è vista ricomparire ("Mi è preso un colpo"). Green scherza
   sempre, tranne una volta.
5. **Il finale è un sollievo**: la foto a casa riesce, la madre la appende e ha da ridire sui capelli.
6. **Il resto del gioco resta leggero**: TcloneR, Bellocchio e i Rocket travestiti fanno da
   contrappeso, non vanno resi più seri.

Niente morti vere e niente Red che si confida: in vetta e a casa restano i puntini (D30). **Nella revisione** (fine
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
emulatore** la palette. Nessuna lotta con lei prevista. **Porta un cappello bianco** in ogni scena: è un regalo
dell'isola, "il mio l'ho perso in mare". Va detto una volta sola, di passaggio: torna in vetta.

**Gli incontri con Green** (luoghi e spunti proposti da Claude, battute dell'utente). La targhetta non
dice il nome finché non l'ha detto la madre.

| Dove | Che cosa fa | Che cosa si capisce |
| --- | --- | --- |
| Porto di Olivinopoli (esterno, piove già oggi) | scende da una navetta postale, scottata dal sole e senza bagagli: "Scusa, **che mese è?**" Poi cerca un telefono e corre via | è stata lontana a lungo, e non per scelta |
| Ebanopoli | ha battuto Sandra e ha pagato lei la multa: "mi deve dei soldi". Ha otto medaglie, come te: "La targa? La stanno ancora incidendo" | è la ragazza dei ritagli, e le servono medaglie |
| Percorso 26-27 | guarda il Monte Argento: "Lo so che è lassù. Non mi crede nessuno. Otto fatte, otto da fare." L'unica volta che non scherza; il cappello regalato | sa dov'è, e non può andarci |
| Cannella | è tornata dove è successo. Il Lapras che conosceva, l'isola, la lettera. Le manca solo Blue | tutta la sua metà |

- **Quando c'è**: a Johto vale l'ordine della tabella. Ogni incontro sparisce dopo averle parlato, e **uno successivo cancella
  quelli prima**: non può chiedere che mese è dopo aver battuto Sandra. Saltarli non blocca niente, ma
  una battuta che ricorda il porto ("sei tu, quella volta del mese!") serve in due versioni.
- **Il protagonista può essere maschio o femmina**: nessuna battuta deve deciderlo.
- A Cannella arriva quando la madre ha raccontato **e Blue è partito**. Da lì gli incontri di Johto spariscono, e la scena deve
  reggere anche per chi non l'ha mai vista.
- **Con la 16ª medaglia già presa** la scena ha una variante: "BLUE mi aspetta, adesso tocca a me". In tutti e due i casi vai
  avanti tu: "se ci arrivi prima, non farlo scappare!".
- **Oggetti in `map.json`**: porto esterno 3, Percorso 26 16, Percorso 27 20, Ebanopoli 25, Cannella 20 (con
  Blaine e una recluta Rocket; Blue è già partito). Al massimo 16 vivi insieme: contare in emulatore, di notte.

**I ritagli.** La squadra di `TRAINER_RED_HNS` (`src/data/trainers_hns.party:10389`) è Pikachu 93,
Snorlax 77, Charizard, Venusaur e Blastoise 79, Espeon 80. Espeon è già nella foto della signora di
Azzurropoli (*Eevee in the Sun*: ricevuta poco dopo averle affidato l'Eevee: l'ha spedita Green, D19). Gli altri cinque, uno a testa:

| Bit | Testimone | Script (riga in `scripts.inc` della mappa) | Documento | Impresa (spunti) |
| --- | --- | --- | --- | --- |
| 8 | signore, Centro di Violapoli (12,5) | `VioletCity_PokemonCenter_EventScript_Gentleman` (85) | trafiletto di giornale | Venusaur batte Valerio, che lo rincorre con la medaglia in mano |
| 9 | marinaio, Olivinopoli (11,44) | `OlivineCity_EventScript_Sailor1` (180) | registro del porto | Blastoise traina in porto una nave in panne. Lui non vuole niente, lei un gelato |
| 10 | donna, Fiorlisopoli (18,47) | `CianwoodCity_EventScript_ChucksWife` (65) | attestato | Snorlax vince la gara di mangiate |
| 11 | allenatrice, Ebanopoli (44,31) | `BlackthornCity_EventScript_CoolTrainerF2` (117) | multa | Charizard scioglie un pezzo del Sentiero Gelato; Sandra dice che la sconfitta "non vale" |
| 12 | donna che cura, Percorso 26 (4,4) | `Route26_House1_EventScript_HealWoman` (4) | libro degli ospiti | **qualche settimana fa**: "Grazie per il letto e per il telefono. Mi resta l'ultima tappa. Red", con l'impronta di Pikachu. Ultima traccia |

- **La donna di Fiorlisopoli è la moglie di Furio**, non una passante: dà la MN Volo. La sua scena
  viene prima; il ritaglio dopo. Il signore di Violapoli racconta già del *"young kid"*.
- I primi quattro ritagli si trovano **in qualunque ordine**: nessun testo può dare per visto un altro. La pagina del
  Percorso 26 arriva sempre per ultima (D16).
- **Il ritorno di Red da solo** lo dicono in due, in modo diverso: a Violapoli ha chiesto se lei si fosse fatta viva, a Olivinopoli
  ha chiesto delle correnti. A Ebanopoli l'allenatrice ha invece visto **lei**, che pagava la multa.
  Mai "ieri": il ritaglio si può trovare anche molto dopo.
- I ritagli non scadono: i testimoni restano lì anche dopo la Lega. Chi ne ha saltato uno deve tornare a Johto.

**Gli indizi** (D22; bozze di Claude, testi dell'utente). Il libro ha due righe e un luogo per passo
(`struct QuestStep`, `include/quest_log.h:17`); il luogo può essere vago, come *"Somewhere in Kanto"* di *Blue Tea*.

| Dopo | Nel dialogo | Nel libro | Luogo |
| --- | --- | --- | --- |
| Violapoli | "lei voleva vedere il mare" | Cercavano il mare. Ma quale porto? | Da qualche parte a Johto |
| Olivinopoli | "chiese che isola fosse quella laggiù" | Guardavano un'isola, al largo. Ci saranno andati? | idem |
| Fiorlisopoli | "lei parlava di aria fredda e di draghi" | Aria fredda e draghi. Dove si trovano insieme? | idem |
| Ebanopoli | "andavano verso Kanto, a piedi: lei parlava di una montagna" | Verso Kanto a piedi. Li avrà visti qualcuno? | Verso Kanto |
| Percorso 26 | "Ha telefonato a casa, poi è ripartito prima dell'alba" | Ha telefonato a casa, prima di ripartire. Che cosa avrà detto? | Biancavilla |
| madre | "Green dice di sapere dov'è. Torna spesso a Cannella" | Green dice di sapere dov'è. E torna sempre dove si sono persi. | Da qualche parte a Kanto |
| Green | "lassù, e mi manca una medaglia" | Lei sa dov'è, e nessuno le crede. Il monte si apre con sedici medaglie. | ? |
| vetta | scendono insieme | Saranno arrivati a casa? | Biancavilla |

- **Ordine sparso**: il libro mostra l'indizio che porta al **primo ritaglio mancante**. Se quel dialogo non è
  ancora stato sentito, un testo generico: "La storia ha un buco. Dove sono stati, prima?".
- **La ragazza non compare mai nel libro** prima della madre: collegarla ai ritagli è compito del giocatore.
- **Prima delle 15 medaglie** Green non è a Cannella. Un abitante dice che un anno fa ha visto una ragazza sparire in mare, e che
  l'altro giorno gli ha bussato alla porta: "Mi è preso un colpo". Così chi ci va presto sa che deve ripassare.
- **L'epilogo**, la prima volta, funziona a qualunque ora; gli orari di D11 valgono dopo.

**La madre**: `PalletTown_RedsHouse_1F_EventScript_Mom`; oggi dice *"He hasn't called either"*.

**Il monte**: la tormenta c'è già (`WEATHER_SNOW`, `SE_M_BLIZZARD`). Ai piedi c'è un Centro Pokémon
(`MtSilver_PokemonCenter_hns`, con un'infermiera): per questo Oak dice di averlo chiamato. Il guardiano sta nel casello
(`ReceptionGate_EventScript_SilverGuard`), e Oak apre il passaggio a 16 medaglie (`PalletTown_Lab_Text_OakOpenMtSilver`: *"it's off
limits. But we can make an exception in your case"*).

**La vetta**: `data/maps/MtSilver_SummitDay_hns/scripts.inc`.
- Red parla (`.....`), poi `trainerbattle_no_intro` con `TRAINER_RED_HNS`, o `TRAINER_RED_POSTOBC_HNS`
  dopo Sinjoh. **Le due strade finiscono in `RedOnDefeat`**: l'arrivo di Green va lì, prima
  della dissolvenza che c'è già. Solo se il giocatore le ha parlato a Cannella; altrimenti la vetta è quella di oggi.
- Green entra in scena come oggetto nuovo della vetta: palette e conteggio da provare in emulatore, con la neve.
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

**Red's Path** (D10, D32). Gli aiutanti chiamano `RedsPath_EventScript_Aide`; tabella `sGyms` in `src/reds_path.c`. La squadra di
Red ha Lapras nelle sfide 7 e 8 (`battle_partners.party`), quella della vetta no: D33 parte da qui.

| Sfida | Racconta | Ricordo (spunti) | A che cosa serve |
| --- | --- | --- | --- |
| Brock | Brock | un Charmander contro la roccia: gli ha detto di cambiare Pokémon, e lui no | è testardo |
| Misty | Misty | ha ringraziato prima Pikachu, poi lei | di poche parole, non freddo |
| Surge | Surge | ha frugato in tutti i bidoni, per ore, senza chiedere aiuto (i bidoni ci sono ancora) | cerca finché non trova |
| Erika | Erika | "Mi sono addormentata mentre parlavo. Al risveglio era ancora lì, seduto" (oggi dice già *"I may doze off"*) | **sa aspettare** |
| Koga | Janine | era nascosta: l'ha vista solo lui, e non l'ha detto a suo padre | nota gli altri |
| Sabrina | Sabrina | "Ho provato a vedere dov'è. Vedo solo bianco. Sarò stanca" | è la neve; e spiega perché la sensitiva non l'ha trovato |
| Blaine | Blaine | un Lapras, in una palestra di fuoco! Dopo la Lega l'ha liberato qui, dove ce n'erano altri | D33 |
| Giovanni | Blue | "Ha battuto il capo del TEAM ROCKET e non me l'ha detto. L'ho letto sul giornale" | ti manda in vetta |

- **Niente flag nuovi**: il ricordo esce quando `RedsPath_GetAideState` vale `REDS_PATH_AIDE_OFFER`, poi il capopalestra rimanda
  all'aiutante. Negli altri stati valgono le battute di oggi (Dojo e Campione di Kanto compresi).
- **Solo Blaine può mancare**: gli altri restano in palestra anche dopo l'invito al Dojo (flag 0 in `map.json`). Lui lascia le
  Spumarine quando batti Blue (`ViridianCity_Gym_hns/scripts.inc:29`), e chi a quel punto non ha fatto la sfida 7 è un caso normale:
  il ricordo del Lapras lo racconta l'aiutante, in terza persona. È l'indizio più importante: non può andare perso.
- **Il premio è un regalo**: "figlio del mio ONIX di allora". Per Koga: l'ha lasciato alla figlia. Per Giovanni: "Era qui quando ho
  preso la PALESTRA. Nessuno è tornato a prenderlo". Specie, Lv. 70, Allenatore originale e consegna invariati.
- **Due battute dipendono dalla storia**: Sabrina dice "bianco" solo finché Red non è a casa (bit 16); Blue nomina Green solo dopo
  Cannella (bit 14). Le altre sono ricordi di tre anni fa e valgono sempre, **anche per chi non fa la missione**.
- **Nessun testo deve far pensare a un viaggio nel tempo** (`reds-path.md` §4). Nessuno dice "sta aspettando sul monte": Erika e
  Sabrina sono indizi, non risposte.

**Le altre missioni** (D34, fase 3d). Revisione della storia di tutte quelle con più passaggi, approvata dall'utente. Spunti:

| Missione | Che cosa non va | Battuta | Dove |
| --- | --- | --- | --- |
| *The Nameless Grave* | Agatha gli manda a dire che è più tosta, e Oak non reagisce mai | Oak: "Ha detto così? ...A che ora chiude la CASA DELLE ANIME?" | `PalletTown_Lab_hns`, stato `E4_STATE_DONE` (oggi c'è solo `NEW`) |
| *Lorelei's Watch* | "il primo uovo da quando sono tornati", ma lei sa già come sono "quelli nati dopo" | parla solo di questo: "Il guscio ha un altro colore. Sarà stato il mare caldo" | `EliteFour_Text_LoreleiEgg` |
| *The First Scale* | Sandra ti manda e poi non chiede niente | "Non dirmelo. ...Sembrava contento?" | `BlackthornCity_Gym_hns`, `E4_STATE_DONE` |
| *Mourning Marowak* | corpo mai trovato, ma nella tomba c'è il suo osso | "Abbiamo trovato solo l'osso che portava sempre" | `Marowak_Text_Story` |
| *Mourning Marowak* | "a good TRAINER" è Red, e nessuno lo dice | "un Allenatore col cappello rosso". **Mai il nome**: *Blue Tea* usa la stessa immagine | idem |
| *Rocket Infiltrators* | cinquanta agenti e nessuno dietro | Bellocchio, all'ultimo: "Li ha addestrati PETREL. Ecco perché sbagliavano tutti un dettaglio." A Mogania Petrel si finge Giovanni, malissimo | `RocketInfiltrator_Text_CountLast` |
| *The TcloneR* | era l'assistente di Elm, e dice "torno da Oak" | "vado a trovare OAK" | `tcloner.inc`, **due testi** (righe 458 e 464) |
| *Rebuilding Cinnabar* | tre consegne e nessun momento | dopo la terza, la posta di un anno: "Il postino non sapeva più a chi lasciarla. Una viene da un'isola che non conosco. Dice: abbiamo trovato una ragazza. Chissà chi è." | dopo `RebuildingCinnabar_Text_Given3` |

- **Oak e Sandra non hanno flag**: la battuta si **aggiunge** al dialogo di oggi quando la missione è finita, non lo sostituisce. Oak
  deve continuare a valutare il Pokédex e ad aprire il monte, Sandra a dire le sue battute da dopo la Lega.
- **La lettera** è arrivata **dopo** l'eruzione: la porta il postino, non si trova tra le macerie. Vale prima e dopo il finale, e per chi non conosce Green: Blaine non sa di chi parli. Se la missione è già finita
  non si rivede, come oggi.
- **Nel libro** la voce di questo piano viene **prima** dei quattro vecchi Superquattro, che si aprono tutti insieme alla 16ª
  medaglia: l'ordine lo decide la fase 1 (`quest_book.md`).
- La battuta su Petrel prepara la fase 3e, ma deve reggere anche da sola.

**Il finale dei Rocket** (D35, fase 3e). Scena proposta da Claude, battute dell'utente.

*Chi è Petrel e che cosa vuole.* Ha passato tre anni a insegnare a cinquanta reclute a travestirsi, e non si accorge di essere
pessimo: a Mogania si finge Giovanni, a Fiordoropoli il direttore della radio. Poi il Team Rocket si è sciolto, e a lui nessuno ha
detto che la scuola era chiusa. **Rivuole i suoi allievi**: è affezionato a loro, e vuole sapere da te dove li tengono.

1. Preso il cinquantesimo, il libro dice: "LOOKER aspetta a LAVANDONIA. È arrivato a piedi?"
2. A Lavandonia c'è Bellocchio con Abra, fermi. **Gli si parla quando si vuole**: nessuna lotta a sorpresa.
3. "Ottimo lavoro! Ricordami una cosa: gli agenti... dove li abbiamo messi?" Bellocchio non lo chiederebbe: è il dettaglio sbagliato,
   come per ogni recluta.
4. Scoperto, prova a scappare: "ABRA, TELETRASPORTO!" L'Abra dice "...ABRA?" **e se ne va a piedi**: è l'ultima recluta. Il giocatore
   ha sentito quella battuta quindici volte, e qui si rovescia.
5. Arriva il vero Bellocchio, con il vero Abra. Guarda il finto: "...Io non sto così." Due contro due.
6. Battuto, Petrel vuole solo sapere com'erano: "Almeno uno... era bravo?" Bellocchio, dopo una pausa: "Quello di {una città} mi ha quasi
   fregato". Premio, e TELETRASPORTO, stavolta vero.

*Obiezioni già chiuse.* **Cinquantuno agenti?** Il rapporto diceva "circa cinquanta", e l'ultimo non c'era: Petrel ha contato male.
**Perché Petrel è libero?** Battuto due volte, nessuno l'ha mai arrestato. **Perché serve Bellocchio?** Sono in due, e l'arresto è suo.
**Perché non lo arresta e basta?** È Pokémon: prima si lotta.

*Fatti verificati (01/01).*
- **Precedente**: la lotta con Lance al covo di Mogania (`RocketHideout_B2F_hns/scripts.inc:293-329`): `SavePlayerParty`,
  `ChooseHalfPartyForBattle`, `multi_2_vs_2` (che salva e rimette la squadra da sola: `battle_tower.inc:101-119`). Da copiare e poi provare: squadra rimessa a posto dopo vittoria **e** sconfitta (PS,
  esperienza e strumenti usati compresi), annullamento della scelta, meno di tre Pokémon sani.
- **Sconfitta**: a Mogania è uno svenimento scritto a mano (`SetCB2WhiteOut`). Qui uguale; Petrel resta a Lavandonia e si riprova.
- **Id in coda**: allenatori 683 (Petrel) e 684 (ultima recluta), `TRAINERS_COUNT_HNS` a 685 su 864; alleato
  `PARTNER_LOOKER_HNS` prima di `PARTNER_DUMMY`. Restano fuori dal TcloneR e dal conteggio dei cinquanta
  (`ROCKET_INFILTRATOR_COUNT` e i test di `story_quests.c:124` non cambiano).
- **Oggetti**: Bellocchio e Abra a Lavandonia ci sono già (`LOCALID_LAVENDER_TOWN_LOOKER`, `_ABRA`), ma servono **due coppie** insieme.
  Petrel smascherato ha il suo sprite (`OBJ_EVENT_GFX_PETREL_HNS`). Oggi la mappa ha 21 oggetti: al massimo 16 vivi.
- **Grafica che manca**: Bellocchio ha solo lo sprite sulla mappa. Servono il ritratto (64x64) e la **schiena** (64x256, come
  `lance_hns.png`). Ritratto trovato: "Looker Trainer Sprite" di DStar99-Sprites
  (<https://www.deviantart.com/dstar99-sprites/art/Looker-Trainer-Sprite-729058913>); **permessi da confermare** aprendo la pagina
  (da qui dà 403: il solo estratto di ricerca dice "credito se usato"). Nessuna schiena trovata: si disegna e **la approva l'utente**. **Ripiego senza grafica nuova**: l'alleato è **Lance**, che ha già schiena e ritratto, e ha mandato lui
  Bellocchio da te. Serve comunque una squadra più alta del suo Lv. 42.
- **Squadre**: Petrel oggi è a Lv. 30 e 38, le reclute a 55-60. Deciso (D37): Petrel 62-64 con Forretress,
  Tyranitar e Magcargo, recluta 60, tre Pokémon ciascuno.
- **Quando**: 15 reclute battute, **nessun premio arretrato** (`RocketInfiltrator_IsPrizeOwed`, che ha la precedenza) e Petrel non battuto.
  Lo stato è il flag di allenatore di Petrel: zero nei salvataggi vecchi, da verificare come per gli altri id. **La lotta a squadre non
  lo accende da sola** (`HandleSpecialTrainerBattleEnd`, `battle_special.c:30`): dopo la vittoria serve `settrainerflag` nello script, o
  Petrel torna ogni volta.
- **Libro**: con Petrel da battere la missione è **ancora aperta**. Chi l'aveva finita la ritrova con un passo in più, e i premi presi
  restano presi. Le quindici righe non cambiano.
- **Premio**: un flag dei due liberi (`0x4FD`), come quarta fascia di `sTiers` e di `PayPrizes` (vanno cambiate insieme): così la borsa
  piena è già gestita. È una **Master Ball** (D37).

**La skill dei dialoghi** (D36). `.claude/skills/story-check/`, in inglese come le altre. Fonte: `danjdewhurst/story-skills`, licenza MIT,
commit `4ad98b718e5788496a62898fcc2ddf3cc2742de0`. Quella raccolta serve a scrivere romanzi con un programma suo (`story`): **si copiano
solo le guide**, niente programma e niente script.

- `SKILL.md`, scritto da noi: quando si usa e che cosa si controlla. `LICENSE` originale, e in testa a ogni guida da dove viene.
- `references/`: `dialogue-subtext`, `exposition`, `try-fail` (da `scene-craft`), `supporting-characters` (`character-management`), `comedy` e
  `mystery-fair-play` (`genre-craft`), `prose-continuity` (`revision-continuity`), `translation` (`adaptation`). I comandi `story ...` citati lì dentro
  non esistono da noi: si tolgono.
- **Che cosa controlla, per ogni scena**: che cosa vuole chi parla; che cosa sa e che cosa non può sapere; se la battuta si riconosce
  senza il nome; se una coincidenza risolve qualcosa; se l'indizio è stato dato prima; se due scene vicine hanno lo stesso umore; se una
  risposta alle obiezioni del §1 è andata persa; se sta nelle caselle e regge in inglese.
- **Come risponde**: battuta per battuta, "va bene" oppure che cosa non va, perché, e una proposta. **Non riscrive al posto
  dell'utente** e non approva per cortesia.
- Si richiama anche da `/add-quest` §1, e si aggiunge all'elenco delle skill di `CLAUDE.md` §7.

## 4. Spazio misurato (30/12, `side-quests-3.md` §4 e `save.md`)

| Cosa | Libero | Serve |
| --- | --- | --- |
| Id di missione | 13 (59 su 72) | 1 |
| Slot propri del libro | **0** (26 su 26) | 0: vedi sotto |
| Bit di sottomissione | 24 (8-31) | 12 (ne restano 12: 20-31) |
| Flag | 2 (0x4FD-0x4FE) | 1, il premio della fase 3e |
| Id di allenatore | 181 (683 su 864) | 2, fase 3e |
| Var | 0 | 0 |
| ROM | 96,39 % (avviso della CI al 98 %) | solo testi e script |

**Nessuna migrazione.** La missione è `QUEST_SOURCE_FUNC` con sottomissioni
`QUEST_SOURCE_OWN`: lo stato si calcola dai bit, che nei salvataggi vecchi sono zero (missione mai
iniziata). Bit in coda, mai rinumerati:

| Bit | Significato |
| --- | --- |
| 8-12 | ritaglio 0-4 ricevuto |
| 13 | ritagli mostrati alla madre, che racconta e chiede aiuto |
| 14 | parlato con Green a Cannella |
| 15 | Red battuto dopo Cannella, Green arrivata in vetta: sono tornati a casa |
| 16 | epilogo visto, foto scattata: missione finita |
| 17-19 | Green incontrata a Johto (porto, Ebanopoli, Percorso 26-27) |

`QuestLog_SetSubquestDone` scrive solo i bit entro `numSubquests`: per 13-19, che nel libro non
sono righe, serve un accesso a parte in `quest_log.c`. **Non ancora provato**: è il primo lavoro della
fase 1. Ripiego: la coda di SaveBlock1 (112 byte liberi, `save.md`).

## 5. Fasi

Una fase, una sessione (3a e 3b sono due). Modelli per famiglia: mai sopra Opus, sforzo medio.

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 0 | **La skill `story-check`** (D36), poi la **pagina dei dialoghi** (niente codice): una voce per battuta come in `side-quests-3`, con scena, limiti di riga e chi sa che cosa. Ritagli, madre, Green, vetta, epilogo; capipalestra dopo. **La sezione `giardino` della pagina va tolta** (D9). **La pagina fatta prima dell'01/01 ha la storia vecchia**: vanno rifatte le voci di testimoni, madre, vetta, epilogo e capipalestra (D32), e aggiunti Green, l'abitante di Cannella e le battute della revisione (§2) quelle delle altre missioni (§3, D34) e la scena di Petrel (§3, D35), salvando ciò che l'utente ha già scritto | Sonnet | l'utente ha scritto le battute delle fasi 2 e 3 (capipalestra compresi); ogni voce passata da `story-check`, rivista e tradotta; scelti premio, squadre e grafica della fase 3e |
| 1 | **Fondamenta**: id e voce del libro (prima dei vecchi Superquattro), bit, `WhatRedLeft_GetState` unico lettore (script, libro, punti esclamativi), uno strumento chiave **in coda** (i ritagli) | Opus | build verde; test: ogni stato da bloccata a finita, ritagli in ordine sparso con l'indizio giusto a ogni combinazione, bit vecchi (0-7) intatti, e falliscono senza la modifica; `.sav` esistente: missione bloccata, *Living Fossils* e *Cat Burglars* invariate |
| 2 | **I cinque testimoni** con i loro punti esclamativi, **e i tre incontri con Green a Johto** | Sonnet | in emulatore ogni ritaglio si riceve una volta sola; Green con la palette giusta, incontri nell'ordine della §3, con quelli saltati che spariscono, al massimo 16 oggetti vivi; la moglie di Furio dà ancora Volo, la donna del Percorso 26 cura ancora e parla solo con i quattro ritagli; ogni passo del libro in chiaro e scuro; test sui punti esclamativi |
| 3a | **Madre e Green**, la madre prima della missione, e l'abitante di Cannella che accenna alla ragazza prima delle 15 medaglie | Sonnet | in emulatore dalla madre a Cannella, anche senza averla mai incontrata a Johto, con 15 e con 16 medaglie; Green a Cannella solo dopo la madre e dopo la partenza di Blue; *Oak's Starters* e *Blue Tea* invariate, a metà e finite; Rocket di Biancavilla e Cannella invariati. Test sugli stati |
| 3b | **Vetta ed epilogo**: arrivo di Green, titoli, casa, foto, Red fra casa e monte, battute di Biancavilla, Blue e Lorelei | Opus | in emulatore: Red battuto **senza** missione come oggi; con la missione, per tutte e due le sue squadre, e l'arrivo di Green; sconfitta e secondo tentativo; Red già battuto prima della missione; Red a casa e in vetta alle ore giuste; titoli, ricarica, epilogo; dopo, Red si trova e si risfida; Nuzlocke che si chiude ancora. Test sugli stati. **Serve il `.srm`** dell'utente vicino al Monte Argento |
| 3c | **Red's Path** (D10, D32, tabella in §3), la chiusa di Oak, la foto della signora di Azzurropoli | Sonnet | le otto palestre in emulatore: ricordo prima della sfida, battute di oggi dopo, fuori ordine, con il capopalestra già invitato al Dojo e **senza Blaine** (sfida 7 dopo la 16ª medaglia); Sabrina e Blue nelle due varianti; introduzione mostrata una volta sola; premi, Allenatore originale, squadra piena e ordine invariati; test esistenti di Red's Path verdi, test sulla scelta del ricordo. In pari: `reds_path.md`, FAQ |
| 3d | **Ritocchi alle altre missioni** (D34, tabella in §3) | Sonnet | in emulatore: Oak e Sandra con la missione aperta e finita, e Oak che valuta ancora il Pokédex e apre il monte; ultimo agente preso; terza consegna a Blaine a Cannella e al Dojo; il racconto di Fuji; uovo di Lorelei, anche senza posto. Nessuno stato, premio o flag cambiato; `quest_log` e smoke verdi. Solo testi e agganci negli script: nella PR si dice che cosa il runner non prova (§9 di `CLAUDE.md`) |
| 3e | **Il finale dei Rocket** (D35, §3): scena a Lavandonia, lotta due contro due, passo nel libro, premio | Opus | test: stato (14 e 15 reclute, premio arretrato, Petrel battuto), libro riaperto e poi chiuso, conteggio dei cinquanta invariato, e falliscono senza la modifica. In emulatore: vittoria (e Petrel non torna più), sconfitta e secondo tentativo, con la squadra del giocatore identica a prima; scelta dei Pokémon annullata; meno di tre sani; borsa piena; due coppie di Bellocchio e Abra con le palette giuste, di giorno e di notte; level scaling, Nuzlocke e randomizer accesi; un `.sav` con la missione già finita. **Serve il `.srm`** dell'utente con i Rocket finiti o quasi |
| — | **Sosta**: l'utente gioca le fasi 1-3e. Se l'effetto non c'è, si rivedono testi e scene prima della vetrina | — | decisione dell'utente |
| 4 | **Vetrina e documenti**: README, *At a glance*, FAQ, `RED_STORY.md` (testi veri al posto delle bozze, via gli avvisi "in the works" e "planned"), CHANGELOG, regola `what_red_left.md`, `test-coverage.md` | Haiku | l'utente approva l'apertura del README e il sottotitolo; `/doc-sync` senza mancanze |
| 5 | **Revisione finale** e PR in `master` | Opus | `/pr-review` sull'intero diff, `make check BUILD=hns TEST_SCOPE=core`, `smoke.py --maps`, ROM consegnata |

## 6. Scartato, e perché

- **Red's Path come festa annuale con premi** (01/01): un luna park, e una festa per un ragazzo che nessuno cerca (D32).
- **Green che sale su un Lapras qualunque** (01/01): imprudente lei, fortunata la storia (D33).
- **Lorelei che salva Green** (01/01): conosce Red, le sarebbe bastato dirglielo (D23).
- **Green sveglia da mesi mentre Red è ancora in viaggio** (01/01): madre, Oak, Blue e Lorelei l'avrebbero trovato.
- **Una prova che convince Oak** (01/01): arriverebbe a inizio Kanto, e tutti aspetterebbero sette palestre senza motivo (D20).
- **Red che la crede morta e si isola** (fino all'01/01): un eroe che sventa il Team Rocket non tace con la madre e con Oak per
  senso di colpa. Con lei: il cappello lasciato sul Percorso 26, la ricevuta come prova, i due giorni a letto.
- **L'equivoco della "prossima tappa"** (01/01): Red che aspetta un anno a un appuntamento capito male. Non convinceva.
- **Le visite mensili al monte** (01/01): vedi D27.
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
- **Il giardino di Bill** (31/12): i sei Pokémon del viaggio che aspettano Red. Tornato lui non aspettano più nessuno, e
  aperto alla 16ª medaglia durerebbe un solo passo della storia. Scartato anche aprirlo prima, dopo la madre: la storia non
  ne ha bisogno. L'idea di partenza resta in `new_quests.md` §1.
- **Missione obbligatoria per sfidare Red**: bloccherebbe i salvataggi attuali e chi salta le missioni.
- **Toccare TcloneR, censimenti e alfa**: restano com'erano, solo meno in vista nel README.
