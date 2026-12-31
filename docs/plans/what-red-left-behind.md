# Piano: What Red Left Behind

**Stato (31/12): fase 0 in corso**, la pagina è pronta e l'utente deve scrivere. Branch:
`plan/what-red-left-behind`. Alla fine della fase 0: revisione, traduzione e la sezione
"Fase 0, com'è stata fatta".

**Pagina**: artifact `de7fc4df-935a-4e82-bc47-9dd77b02fd5c`
(<https://claude.ai/artifact/UUZMxnCUckFgHp1eW64Jfu>), collezione `dialoghi`, un documento per
voce: `<sezione>-<battuta>`, `<sezione>-<nome>`, `<sezione>-scelta-<chiave>`, con `text`,
`claude` ("la scrive Claude"), `note`. Sezioni: `base`, `violet`, `olivine`, `cianwood`,
`blackthorn`, `route26`, `madre`, `vetta`, `epilogo` (parte 1, serve alle fasi 2 e 3);
`giardino`, `path` (parte 2, fasi 4-6). Si legge con `db_list`. **Non ripubblicarla mentre
l'utente scrive.**

## 1. Cosa si fa

Dare alla hack un'identità che si racconti in una frase: **tre anni fa Red salvò Kanto, poi
sparì; il giocatore raccoglie quello che ha lasciato**. Gran parte c'è già (Red's Path, *Oak's
Starters*, *Eevee in the Sun*, *Blue Tea*, i vecchi Superquattro): mancano il filo e il finale.

1. **Le foto.** Red non parla e non scrive: fotografa. Prima di salire sul monte ha attraversato
   Johto e ha lasciato cinque foto mai spedite, per sua madre. In ognuna c'è un suo Pokémon, mai lui.
2. **La madre** (Biancavilla) riceve le cinque foto e affida al giocatore una risposta.
3. **La vetta.** Red legge, resta muto, lotta. Dopo la sconfitta porge la macchina: la foto la scatta
   il giocatore, ed è la prima con Red dentro. Titoli di coda, poi la si porta alla madre.
4. **Il giardino di Bill**: i sei Pokémon del viaggio di Red che lo aspettano ancora.
5. **Red's Path** raccontato come ricordo dei capipalestra, non come attrazione.
6. **La vetrina**: README e *At a glance* aprono con la storia, le comodità dopo.

**Perché Red è lassù** (non si spiega mai nel gioco; ognuno dà la sua versione): impotenza. Aveva
battuto tutti, è corso ad aiutare Cannella dopo l'eruzione e lì vincere non serviva a niente. È
partito, e non ha più saputo come tornare.

## 2. Decisioni prese (utente, 30/12)

| # | Decisione |
| --- | --- |
| D1 | Finale: dopo la lotta Red **dà la macchina** al giocatore. Resta sul monte e si risfida come oggi |
| D2 | La prima foto si trova **da Violapoli, subito** |
| D3 | Le foto sono **solo testo e libro**: nessuna schermata nuova |
| D4 | **I dialoghi li scrive l'utente** in italiano nella pagina; Claude traduce e rivede con franchezza (`/add-quest` §1) |
| D5 | **Cinque testimoni** già presenti a Johto (§3) |
| D6 | Giardino **dopo la 16ª medaglia** |
| D7 | I Pokémon di Red **restano** nel giardino e si risfidano; premio, un Uovo della loro progenie |
| D8 | Red's Path: **racconta il capopalestra**, l'aiutante **resta con il visore**, che è solo il mezzo per mostrare la lotta. Via i "great prizes" annunciati. Lotte, premi e salvataggi uguali |

Paletti concordati prima delle decisioni: Red resta **battibile senza foto**; le foto sono
sottomissioni di **una sola voce** del libro; il resto del gioco non si tocca.

**Da confermare con l'utente prima della fase 4**: il giardino come seconda voce del libro (sei
righe, una per Pokémon) invece che come tappa della prima. Consigliata la voce a parte: è
facoltativo, e il finale deve reggere senza.

### Tono (utente, 31/12)

**Deve far sorridere con un nodo in gola, non far piangere.** Il rischio non è tanto la tristezza
quanto la monotonia: cinque persone che sospirano pensando a Red stancano alla terza. Il modello è
*Blue Tea* (Blue: il tè era troppo dolce; Daisy: finisce sempre la tazza). Vale per chi scrive, chi
rivede e chi traduce; le battute tra virgolette sono esempi, non testi da usare.

1. **Foto buffe o tenere, mai tristi**: Snorlax che dorme e blocca la spiaggia, Charizard che si
   scalda dopo il Sentiero Gelato, Pikachu troppo vicino all'obiettivo.
2. **I testimoni lo ricordano con simpatia**, ognuno a modo suo: "non ha detto una parola in tre
   giorni, ha mangiato per quattro".
3. **La madre non piange**: pratica, ironica, un po' offesa. La risposta è cortissima.
4. **L'impotenza resta sottotraccia**: chi collega Cannella capisce, nessuno la spiega.
5. **Il finale è un sollievo**: la foto riesce, la madre la appende e ha da ridire sui capelli.
6. **Il resto del gioco resta leggero**: TcloneR, Bellocchio e i Rocket travestiti fanno da
   contrappeso, non vanno resi più seri.

Niente morti, traumi o Red che si confida. **Nella revisione** (fine fase 0) si rileggono le cinque
foto di fila: se due hanno lo stesso umore, una si cambia.

## 3. Fatti verificati (codice a `b55046b0`)

**Cronologia.** Team Rocket sciolto **tre anni** fa (Giovanni, Kurt, Centro di Violapoli). Eruzione
**un anno** fa (`CinnabarIsland_PokemonCenter_hns/scripts.inc:24`). Dopo la Lega Red va ad aiutare
Cannella (`PalletTown_Lab_hns`, storia di Charmander). Quindi è passato da Johto **circa un anno fa**.

**Le foto.** La squadra di `TRAINER_RED_HNS` (`src/data/trainers_hns.party:10389`) è Pikachu 93,
Snorlax 77, Charizard, Venusaur e Blastoise 79, Espeon 80. La foto di Espeon l'ha già la signora
della Villa di Azzurropoli (*Eevee in the Sun*). Ne restano cinque:

| Bit | Testimone | Script (riga in `scripts.inc` della mappa) | Foto proposta |
| --- | --- | --- | --- |
| 0 | signore, Centro di Violapoli (12,5) | `VioletCity_PokemonCenter_EventScript_Gentleman` (85) | Venusaur |
| 1 | marinaio, Olivinopoli (11,44) | `OlivineCity_EventScript_Sailor1` (180) | Blastoise |
| 2 | donna, Fiorlisopoli (18,47) | `CianwoodCity_EventScript_ChucksWife` (65) | Snorlax |
| 3 | allenatrice, Ebanopoli (44,31) | `BlackthornCity_EventScript_CoolTrainerF2` (117) | Charizard |
| 4 | donna che cura, Percorso 26 (4,4) | `Route26_House1_EventScript_HealWoman` (4) | Pikachu |

- **La donna di Fiorlisopoli è la moglie di Furio**, non una passante: dà la MN Volo. La sua scena
  viene prima; la foto dopo. Il signore di Violapoli racconta già del *"young kid"*.
- Le foto si trovano **in qualunque ordine**: nessun testo può dare per vista un'altra foto.

**La madre**: `PalletTown_RedsHouse_1F_EventScript_Mom`; oggi dice *"He hasn't called either"*.

**La vetta**: `data/maps/MtSilver_SummitDay_hns/scripts.inc`.
- Red parla (`.....`), poi `trainerbattle_no_intro` con `TRAINER_RED_HNS`, o `TRAINER_RED_POSTOBC_HNS`
  dopo Sinjoh. **Le due strade finiscono in `RedOnDefeat`**: la scena della macchina va lì, prima
  della dissolvenza.
- `RedOnDefeat` dà il fiocco, nasconde Red, accende `FLAG_DEFEATED_RED` e `FLAG_END_NUZLOCKE`, chiama
  `GameClear`. Lo stato nuovo e lo strumento vanno dati **prima di `GameClear`**, che salva.
- Red ricompare sempre (`clearflag FLAG_HIDE_MTSILVER_RED`): chi l'ha già battuto può fare la missione.

**Contraddizioni da sistemare**
- Biancavilla, dopo `FLAG_DEFEATED_RED`: *"Somebody climbed the mountain and told her that he's
  well"*. Falsa se la foto non è ancora arrivata: va legata alla consegna.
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
| Bit di sottomissione | 24 (8-31) | 17 |
| Flag | 2 (0x4FD-0x4FE) | 0 |
| Var | 0 | 0 |
| ROM | 96,39 % (avviso della CI al 98 %) | una mappa piccola e testi |

**Nessuna migrazione.** Le due missioni sono `QUEST_SOURCE_FUNC` con sottomissioni
`QUEST_SOURCE_OWN`: lo stato si calcola dai bit, che nei salvataggi vecchi sono zero (missione mai
iniziata). Bit in coda, mai rinumerati:

| Bit | Significato |
| --- | --- |
| 8-12 | foto 0-4 ricevuta |
| 13 | foto consegnate, risposta della madre ricevuta |
| 14 | Red ha letto la risposta |
| 15 | macchina ricevuta |
| 16 | foto di Red consegnata: missione finita |
| 17 | Bill ha raccontato del giardino |
| 18-23 | Pokémon 0-5 del giardino battuto |
| 24 | Uovo ricevuto |

`QuestLog_SetSubquestDone` scrive solo i bit entro `numSubquests`: per 13-17 e 24, che nel libro non
sono righe, serve un accesso a parte in `quest_log.c`. **Non ancora provato**: è il primo lavoro della
fase 1. Ripiego: la coda di SaveBlock1 (112 byte liberi, `save.md`).

## 5. Fasi

Una fase, una sessione. Modelli per famiglia: mai sopra Opus, sforzo medio.

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 0 | **Pagina dei dialoghi** (niente codice): una voce per battuta come in `side-quests-3`, con scena, limiti di riga e chi sa che cosa. Foto, madre, vetta, epilogo; giardino e capipalestra in una seconda parte | Sonnet | l'utente ha scritto le battute delle fasi 2 e 3; ogni voce rivista e tradotta |
| 1 | **Fondamenta**: id e voce del libro, bit, `WhatRedLeft_GetState` unico lettore (script, libro, punti esclamativi), tre strumenti chiave **in coda** (foto, risposta, macchina) | Opus | build verde; test: ogni stato da bloccata a finita, foto in ordine sparso, bit vecchi (0-7) intatti, e falliscono senza la modifica; `.sav` esistente: missione bloccata, *Living Fossils* e *Cat Burglars* invariate |
| 2 | **I cinque testimoni** e i loro punti esclamativi | Sonnet | in emulatore ogni foto si riceve una volta sola; la moglie di Furio dà ancora Volo, la donna del Percorso 26 cura ancora; ogni passo del libro in chiaro e scuro; test sui punti esclamativi |
| 3 | **Madre, vetta, epilogo**, e la battuta di Biancavilla | Opus | in emulatore: Red battuto **senza** foto come oggi; con la risposta, per tutte e due le squadre di Red; sconfitta e secondo tentativo (la risposta non si rilegge); scena, titoli, ricarica con la macchina in borsa, consegna; Nuzlocke che si chiude ancora. Test sugli stati. **Serve il `.srm`** dell'utente vicino al Monte Argento |
| — | **Sosta**: l'utente gioca le fasi 1-3. Se l'effetto non c'è, si passa alla 6 e si chiude: la storia regge da sola | — | decisione dell'utente |
| 4 | **Mappa del giardino**, Bill in casa, porta sul retro | Sonnet | screenshot giorno e notte; si entra e si esce da ogni casella dei warp; porta chiusa prima della 16ª medaglia; nonno, teletrasporto e *A Shadow in the Fog* invariati; ROM sotto il 98 % |
| 5 | **I sei Pokémon**: lotte senza cattura, rivincita, Uovo, voce del libro | Opus | ognuno battuto, perso e fuggito; non si catturano (Ball in lotta e lancio sulla mappa); randomizer e level scaling non li cambiano; Uovo con squadra e box pieni; test su stati e premio dato una volta |
| 6 | **Red's Path** (D8) e la storia di Oak | Sonnet | le otto palestre in emulatore, prima e dopo la sfida; capopalestra al Dojo; premi e ordine invariati; test esistenti di Red's Path verdi |
| 7 | **Vetrina e documenti**: README, *At a glance*, FAQ, CHANGELOG, regola `what_red_left.md`, `test-coverage.md` | Haiku | l'utente approva l'apertura del README e il sottotitolo; `/doc-sync` senza mancanze |
| 8 | **Revisione finale** e PR in `master` | Opus | `/pr-review` sull'intero diff, `make check BUILD=hns TEST_SCOPE=core`, `smoke.py --maps`, ROM consegnata |

## 6. Scartato, e perché

- **Schermata delle foto**: scelta dall'utente (D3). Si può aggiungere dopo senza toccare i bit.
- **Lettere al posto delle foto**: Red non parla; le foto esistono già in *Eevee in the Sun* e *Blue Tea*.
- **Red che torna a casa**: chiude troppo, e bisognerebbe spostare la rivincita.
- **Prendersi i Pokémon di Red** (prima idea del giardino): aspettano lui, non un altro allenatore.
- **Red obbligatorio con le foto**: bloccherebbe i salvataggi attuali e chi salta le missioni.
- **Toccare TcloneR, censimenti e alfa**: restano com'erano, solo meno in vista nel README.
