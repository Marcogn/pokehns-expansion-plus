# Backlog: missioni nuove (idee dell'utente)

**Stato (24/12):** la 2 e la 3 sono diventate D (*Oak's Starters*) e C (*Eevee in the Sun*) di [`side-quests.md`](side-quests.md). La 1 è scartata (31/12). Restano la 4 (Snowveil) e la 5 (in standby): per farle serve prima un piano (`/new-plan`).

**Capienza**: 72 id (`QUEST_SAVE_MAX_QUESTS`), usati 59 a `side-quests-3` finito. Oltre serve altro posto nel salvataggio. Ordine di storia rifatto il 23/12.

| # | Missione | Cosa racconta | Dipende da | Note per il quest book |
| --- | --- | --- | --- | --- |
| 1 | **Scartata (31/12)**. **Il giardino segreto di Bill**: i Pokémon del viaggio di Red (le panchine di Red's Path), da vedere o da affrontare | dove finisce la squadra del viaggio | motore di lotta di Red's Path (sessione A) se c'è una lotta | flag propri (missione inventata) |
| 2 | **Gli starter di Oak**: Red torna da Oak per Bulbasaur e Squirtle; il giocatore porta a Red un oggetto di Oak fino al Monte Argento | Venusaur e Blastoise | progressione verso il Monte Argento: va controllata | var a passi: bersaglio naturale di `complex_quests` |
| 3 | **Eevee al sole**: la signora della Villa riceve la foto di un Espeon, o un indizio in Johto | Espeon | — | flag propri |
| 4 | **Snowveil**: tutto il contenuto della hack omonima (repo a parte, un paio d'ore di gioco), con una catena di scambi. Sostituisce la 23 di `side-quests-2` (24/12) | da scrivere nel piano | **spazio**: ROM al 96,3 % il 23/12, avviso della CI al 98 % (circa 0,55 MB), errore al 99,5 % (circa 1 MB) | **misurata il 30/12** (versione 0.2.0 in lavorazione): circa 157 KB senza la schermata del titolo, forse 190 con gli sprite che qui mancano (ROM al 97 %); circa 40 flag e 2 var, da mettere in coda a SB1 (`save.md`); 4 allenatori; motore 1.17.2. Da adattare: ora ferma e neve per atto, soglia di PS e mosse fisse di Froslass, livelli. Da decidere: da dove si arriva e quando si apre; poi `/new-plan` |
| 5 | **Lettere sul mare** (24 di `side-quests-2`): consegne fra Olivinopoli e Aranciopoli | — | in standby (24/12) | — |

**1: Il giardino segreto di Bill.**
**Scartata il 31/12**: era nel piano [`what-red-left-behind.md`](what-red-left-behind.md), che spiega perché (§6). Sotto, l'idea di partenza.

Si sblocca dopo la medaglia di Misty, se il giocatore entra nella casa di Bill.
Verificare se Bill è presente, altrimenti mettercelo per raccontare questa storia.
Modificare la casa di Bill per mettere una uscita dalla parte opposta della porta di ingresso.
NUOVA MAPPA: Un giardino quadrato, di medie dimensioni, con acqua, alberi e erba e sassetti, molto ameno, senza pokemon selvatici nell'OW per ora. 
Lì nell'erba e nell'acqua si troveranno, 1 per tipo, con relativo sprite OW (se disattivati generalmente, altrimenti non cambia nulla rispetto al resto)
i pokèmon di Red esclusi dalla squadra di Monte Argento, circa al livello 80, all'ultimo stadio evolutivo disponibile (vedi sotto).
Una volta sconfitti tutti, Bill ti chiederà di prenderti cura di loro. 
Se accetti i pokemon di Red diventeranno automaticamente tuoi, con OT RED e OT-NUMBER 28998.
Altrimenti, se non accetti, i pokemon di RED continueranno a stare nel giardino di red, pronti per una rivincita.
Sia che il giocatore accetti o no, dopo la sconfitta, cominceranno ad apparire nell'erba alta le versioni normali della loro progenie (vedi sotto).

I pokèmon in questione da sfidare sono: Primeape, Butterfree, Vileplume, Dugtrio (KANTO), Poliwrath, Lapras.
Che liberano nell'erba alta o nell'acqua: Mankey, Caterpie, Metapod, Oddish, Gloom, Diglett, Poliwag, Poliwhirl, Lapras.

Se me ne sono dimenticato qualcuno aggiungiamo e sistemiamo. Potremmo rendere le cose più interessanti mettendo qualche altro pokèmon più raro o tipico.

L'idea è che Bill, che ha creato il sistema PC, è diventato amico di RED e gli ha sempre lasciato i suoi pokemon mentre 
si allenava con altri, poi non si sono più avute notizie e quindi se ne è preso cura lui.


**2: Gli starter di Oak**

**Parte 1**: Si sblocca parlando con OAK nel suo laboratorio a PALLET avendo terminato 3 capi palestra di RED'S PATH.

Oak racconta di quando RED, dopo essere divenuto campione di Kanto, 
gli avesse chiesto di prendersi cura dell'ultimo starter rimasto, Bulbasaur.
Oak racconta che molto tempo, quando ormai a RED rimane da battere la LEGA e il Bulbasaur è diventato Venusaur, 
Red gli ha detto che quel Bulbasaur era estremamente legato al Bosco Smeraldo. Oak riferisce che non ci sono mai stati Bulbasaur in quel posto però. 
Molto tempo dopo Oak ha mandato un assistente ed effettivamente ha trovato una colonia 
di Bulbasaur, evidentemente discendente dal Venusaur di RED. Ti chiede se vuoi prenderti cura di uno di loro che è rimasto ferito 
in uno scontro con un Pidgey. Accettando, ricevi un Bulbasaur di livello 5 con OT OAK e OT-Num 15196.
_Parte 1 conclusa._

**Parte 2**: Si sblocca parlando con OAK nel suo laboratorio a PALLET avendo terminato 5 capi palestra di RED'S PATH.

Oak riferisce che RED aveva partecipato ad uno scontro con una banda di centauri che maltrattavano i loro pokèmon.
Oak stesso, quando era giovane aveva avuto dei grattacapi con quella banda a Lavandonia, tanto da averli fatti fuggire dalla parte opposta di 
Azzurropoli. Fuggendo avevano lasciato cadere una pokè ball, contenente uno Squirtle in gravi condizioni.
Ha contattato le autorità e nel frattempo lo ha dato a RED che si è preso cura lui, fino a che è diventato un Blastoise 
che a sua volta ha dato alla luce uno Squirtle che ha affidato a OAK. Ora quello Squirtle aspetta un allenatore che gli tenga testa.
Se il giocatore accetta, ottiene uno Squirtle a liv 10 con OT OAK e OT-Num 15196.
_Parte 2 conclusa._

**Parte 3**: Si sblocca parlando con OAK nel suo laboratorio a PALLET avendo terminato 7 capi palestra di RED'S PATH.

Oak chiede al giocatore quale sia stato il suo primo Pokèmon. Poi Oak ripensa alla volta che ha dato Charmander a RED.
Oak racconta che RED, dopo aver vinto la Lega, si è messo in cammino verso l'isola Cannella, dove è corso a prestare aiuto dopo 
l'eruzione del vulcano. Mentre aiutava le persone, i lsuo Charizard ha trovato e salvato un Charmander tra le macerie. Visto che nessuno 
lo ha reclamato, ha pensato fosse selvatico e lo ha portato a Oak paffinchè ne prendesse cura. 
Ora è tornato in forze e cerca un allenatore che lo aiuti a diventare un Charizard. 
Se il giocatore accetta, ottiene un Charmander a liv 5 con OT OAK e OT-Num 15196.
_Parte 3 conclusa._

Dopo aver ottenuto i tre starter, la missione di Oak si chiude.


**3: Eevee al sole**
Si sblocca parlando con la signora della Villa, dopo aver completato la missione RED's PATH. 
La signora racconta che ha ricevuto da RED una foto di un Espeon, evoluto dal suo Eevee, e chiede al giocatore di vedere dal vivo un UMBREON, 
perché vuole capire quale sia il suo preferito.
Una volta che il giocatore ha catturato un Umbreon, può tornare dalla signora della Villa e mostrarlo.
La ricompensa sarà un Eevee a livello 5 con OT del giocatore e amicizia vicina alla soglia (Espeon si ottiene con l'amicizia di giorno, non con la Pietra Splendore: `docs/plans/side-quests.md` D6).


**6: La faccia di Petrel** (idea del 01/01, non approvata)
Il vero finale di *Rocket Infiltrators*. Presi i cinquanta agenti, Bellocchio dice che li ha addestrati PETREL (fase 3d di
`what-red-left-behind.md`), e qui lo si trova: due contro due, il giocatore e Bellocchio contro Petrel e l'ultima recluta, travestiti
anche loro. Lo smascheri da un dettaglio sbagliato, come le reclute.

Da sapere prima di farne un piano: la lotta a squadre c'è già al covo di Mogania (`RocketHideout_B2F_hns`); le squadre di Petrel sono al
Lv. 30 e 38 (`TRAINER_PETREL_1_HNS`, `_2_HNS`), quindi ne serve una nuova; Bellocchio ha solo lo sprite sulla mappa, quindi
mancano la schiena e una squadra. Alternativa più semplice: uno contro uno con Petrel, e Bellocchio che arriva a prenderlo.
