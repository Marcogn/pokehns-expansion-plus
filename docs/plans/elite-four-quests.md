# Piano: missioni dei vecchi Superquattro

**Stato (13/12): decisioni dell'utente del 12/12-13/12 prese (§2, uova approvate
e non randomizzate); nessuna fase fatta. Si passa alla fase 1 in una sessione futura. Restano da inventare, in fase 1, le ragioni dell'assenza di Lorelei e Agatha e
le quattro spiegazioni delle uova. Branch: `plan/elite-four-quests` (non esiste
ancora: lo crea la prima `/next-phase`). Proposta completa per la fase 1 in §7
(22/12): aspetta le risposte dell'utente.**

Missioni nuove, non un port. Prima di toccare il codice leggere
`.claude/rules/quest_book.md`, la ricetta `/add-quest` e
`docs/plans/side-quests.md` §2 (D1, regola dei dialoghi).

## 1. Cosa si fa

Quattro missioni, una per **Lorelei, Bruno, Agatha e Lance** (i Superquattro
di Rosso/Blu), per onorarli. Ognuna chiede di **parlare con 2-3 NPC nuovi e
ottenere qualche strumento**, anche fuori dal luogo della missione; gli NPC
raccontano qualcosa della loro vita. Nel luogo della missione ci sono **la
lotta finale, con la squadra di Rosso/Blu**, e il premio: **un uovo che
schiude lo shiny base del loro ace**. Lorelei e Agatha spiegano perché non
sono più nella Lega; Bruno e Lance ci sono ancora e sono solo i protagonisti
della loro storia. Si aprono dopo le 16 medaglie; nel quest book vanno in
fondo all'ordine di storia (`story-quests.md`, D5).

## 2. Decisioni prese

Risposte dell'utente (10-12/12). Il 12/12 l'utente ha annullato l'idea del
"pensionamento" per tutti e quattro e la scelta fra TcloneR e ace (vecchia D6).

| # | Decisione |
| --- | --- |
| D1 | **Aperte dopo le 16 medaglie**: soglia = `FLAG_BADGE16_GET` (Blue, stessa soglia della chiamata di Oak per il Monte Argento). |
| D2 | **Lotta finale con la squadra di Rosso/Blu** (12/12): le specie e l'ordine di Rosso/Blu (riferimento nel repo: `src/data/trainers_frlg.party`, §3.1), con mosse, strumenti, nature e livelli da post-game. |
| D3 | **2-3 NPC nuovi per missione e qualche strumento da ottenere** (12/12), anche fuori dal luogo scelto; gli NPC raccontano la vita del Superquattro. **Lotta finale e premio nel luogo della missione.** NPC e strumenti precisi: fase 1. |
| D4 | **Dialoghi: li scrive l'utente alla fine** (12/12), come per Rocket e PokeRide: la sessione elenca i dialoghi che servono (NPC, mappa, situazione, condizione), prepara una **pagina artifact** in cui l'utente scrive (accetta/riscrivi), poi impagina e traduce. Fino ad allora restano segnaposto inglesi `TODO(dialoghi)`: il codice non li aspetta. |
| D5 | **Nessun luogo nuovo**: solo mappe `_hns` già nel gioco. **Luoghi approvati** (12/12): Lorelei alle Isole Spumarine, Bruno al Dojo di Zafferanopoli, Agatha a Lavandonia, **Lance alla Tana del Drago** (è a Johto, ma va bene per la sua doppia natura Kanto-Johto: unica eccezione a "tutte a Kanto"). |
| D6 | **Chi è in pensione** (12/12): **Bruno e Lance no**, sono ancora nella Lega di HnS e restano lì invariati; sono solo i protagonisti della missione. **Lorelei e Agatha hanno una piccola spiegazione** della loro assenza dalla Lega: **da inventare** (fase 1, con l'utente). |
| D7 | **TcloneR spento** sui 4 id nuovi (12/12), come per Rocket e Red's Path: nessun byte nuovo nel salvataggio (§3.3). |
| D8 | **Premio: uno shiny base dell'ace di ognuno**, nella forma che l'utente ha proposto: **un uovo sicuramente shiny, approvato dall'utente il 13/12**, **non randomizzato** (la specie resta quella dell'ace): Lorelei **Lapras**, Bruno **Machop**, Agatha **Gastly**, Lance **Dratini**. Quattro uova shiny da quattro allenatori fortissimi vogliono **quattro spiegazioni diverse** (fase 1, §3.4). |

## 3. Fatti verificati

### 3.1 Superquattro: cosa c'è già (11/12)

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


### 3.2 Lore e luoghi

Fonti (lette il 12/12): Bulbapedia, [Lorelei](https://bulbapedia.bulbagarden.net/wiki/Lorelei),
[Bruno](https://bulbapedia.bulbagarden.net/wiki/Bruno),
[Lance](https://bulbapedia.bulbagarden.net/wiki/Lance),
[Agatha](https://bulbapedia.bulbagarden.net/wiki/Agatha),
[Elite Four](https://bulbapedia.bulbagarden.net/wiki/Elite_Four). Canone:
Bruno è l'unico che resta nella Lega fra Gen I e Gen II, Lance passa da
Superquattro a Campione; di Lorelei e Agatha non c'è un "dopo" nei giochi
(Agatha: solo una vecchia foto con Oak e Kurt). **L'assenza di Lorelei e
Agatha è quindi invenzione nostra** (D6).

**Nel gioco oggi** (verificato sul repo il 12/12): **Lance è il Campione**
(`PokemonLeague_ChampionsRoom_hns`: `TRAINER_LANCE_1/2`, `LANCE_POSTOBC`),
**Bruno è nella Lega** (`PokemonLeague_BrunosRoom_hns`: `TRAINER_BRUNO_1/2`,
`BRUNO_POSTOBC`); queste lotte non si toccano (D6). Lorelei e Agatha non hanno
nessuna mappa `_hns`, solo stanze `_Frlg` non usate.

| Chi | Lotta finale e premio (D5) | Mappe `_hns` |
| --- | --- | --- |
| Lorelei (Ghiaccio) | Isole Spumarine | `SeafoamIslands_1F/B1F_hns` (c'è anche la palestra di Blaine, `SeafoamIslands_Gym_hns`) |
| Bruno (Lotta) | Dojo di Zafferanopoli | `SaffronCity_FightingDojo_hns`, `SaffronCity_FightingDojoVIP_hns` |
| Agatha (Spettro) | Lavandonia | `LavenderTown_hns`, `LavenderTown_House1..3_hns`, `LavenderTown_SoulHouse_hns` (Bellocchio è già in città: `rocket_infiltrators.md`) |
| Lance (Drago) | Tana del Drago (Johto) | `DragonsDen_Entrance/Cavern/Shrine_hns` |

**Da guardare in fase 1**: la casella precisa e le `object_events` libere in
ogni mappa (e in quelle degli NPC, D3); se la casa di Kurt in HnS mostra la
foto con Agatha; lo stile degli sprite FRLG di Lorelei e Agatha accanto a uno
HnS (render, CLAUDE.md §2); che la Tana del Drago dopo la storia di Lance non
abbia già script che si sovrappongono (Ascia d'Ascesa, prova del drago).

### 3.3 TcloneR spento (D7)

`CanCatchTrainerMon` (`src/battle_util.c:10990`) rifiuta già Red's Path e i
Rocket con `Is*Trainer`: i 4 id nuovi (676-679) si aggiungono lì. Restano
oltre i 664 bit di `tclonerTrainerFlags` (`include/constants/tcloner.h:27`),
quindi nessun byte nuovo; l'assert `TClonerUncatchableTrainersAreLast`
(`src/tcloner.c:51`) va riscritto sull'ultimo dei nuovi id. Scartata
l'alternativa (TcloneR attivo): avrebbe chiesto 2 byte dal filler di
`SaveBlock2` (`global.h:478`) e avrebbe permesso di clonare tutta la loro
squadra.

### 3.4 L'uovo shiny (D8)

- **Si può fare con poco codice nuovo**: `giveegg` (`asm/macros/event.inc:1221`)
  chiama `ScriptGiveEgg` (`src/script_pokemon_util.c:85`: `CreateEgg` +
  `GiveCapturedMonToPlayer`, con il caso del limite di squadra 1 che manda al
  PC). Non ha un'opzione shiny: serve uno special accanto (stesso `CreateEgg`,
  poi `SetMonData(MON_DATA_IS_SHINY)`, il bit `shinyModifier` della
  `BoxPokemon`, `include/pokemon.h:278`). **Da verificare in emulatore** che lo
  shiny sopravviva alla schiusa (la schiusa non deve rigenerare la personality).
- **Conta per l'Egg Survey** (missione I, `SideQuests_OnEggHatched`): è un
  effetto collaterale innocuo, da scrivere in `quest_book.md`.
- **Randomizzatore: decisione dell'utente (13/12), le uova NON si
  randomizzano.** Gli altri doni fissi passano da `RandomizeMon`
  (`Oak_GiveStarter`, `src/side_quests.c:547`); qui no, perché la specie è parte
  della storia. Lo special dell'uovo non chiama `RandomizeMon`; da scrivere in
  `quest_book.md` come eccezione.
- **Le quattro spiegazioni** (D8): vanno inventate con l'utente in fase 1. Un
  uovo regge meglio di un Pokémon adulto: non danno via il loro compagno, ma
  un figlio della sua linea. Lo shiny resta da giustificare ognuno a modo suo.

## 4. Spazio misurato

- **ROM**: 95,46 % al 11/12 (CI di `master` 5aaefb67, 1 523 052 byte
  liberi; ~852 KB alla soglia del 98 %). Quattro squadre e i testi: decine
  di KB al massimo; nessuno sprite nuovo previsto. **Da rimisurare** a
  inizio piano: prima arrivano gli altri due.
- **Salvataggio**: flag dalla riserva 0x4D4-0x4FF (stima 4-6 per missione, con NPC e strumenti di D3)
  e i flag "battuto" dei 4 id nuovi (già nella tabella dei 864). Da
  ricontrollare che la riserva sia ancora libera dopo gli altri piani.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Progetto con l'utente** (niente codice): assenza di Lorelei e Agatha (D6), spiegazione di ogni uovo (D8), NPC e strumenti di ogni missione (D3) con le mappe, casella esatta di NPC e lotta, squadre di Rosso/Blu potenziate (D2), uovo e randomizzatore (§3.4); render degli sprite FRLG di Lorelei e Agatha accanto a uno HnS; **elenco dei dialoghi** (D4) | **Opus 5.5** | §2 aggiornato con le scelte; passi, NPC e squadre scritti nel piano; immagine dello sprite guardata; elenco dei dialoghi pronto |
| 2 | **Fondamenta + Lorelei e Agatha**: id allenatori 676-677 (TcloneR spento, §3.3), squadre, flag dalla riserva, special dell'uovo shiny, `QUEST_E4_*` nel libro e nell'ordine di storia, script e NPC nelle mappe, punti esclamativi (`side_quest_marks.c`) | **Sonnet 5.5** | build verde; in emulatore con 16 medaglie (debug): missione bloccata prima, passi in ordine, lotta vinta → uovo una volta, **schiuso shiny**; TcloneR rifiutato; un `.sav` vecchio legge i flag nuovi a zero |
| 3 | **Bruno e Lance** (id 678-679) | **Sonnet 5.5** | come la 2 per i due nuovi; nessuna interferenza con le lotte della Lega di HnS né con gli script della Tana del Drago |
| 3b | **Pagina dei dialoghi** (artifact in cui l'utente scrive, come per Rocket e PokeRide); poi impaginazione e traduzione | **Sonnet 5.5** | testi approvati dall'utente nel piano; nessun `TODO(dialoghi)` rimasto |
| 4 | **Documenti e revisione finale**: `CHANGELOG.md`, `quest_book.md`, FAQ; `/code-review` medio sull'intero diff; ROM consegnata | **Opus 5.5** | CI verde, ROM sotto il 98 %; le quattro missioni nel libro in tutti e due i temi col `.srm` dell'utente. **Serve il `.srm`** |

## 6. Scartato, e perché

- **Pensionamento per tutti e quattro** (proposta del 12/12): l'utente lo
  tiene solo per Lorelei e Agatha; Bruno e Lance restano nella Lega.
- **TcloneR attivo sui quattro** (§3.3) e **ace adulto in regalo**: sostituiti
  da TcloneR spento e uovo shiny (D7, D8).

- **Mappe nuove per Lorelei** (Four Island, Isole Sevii): spazio e lavoro
  sproporzionati per una missione piccola.
- **Nella stessa fase della storia**: separato su richiesta dell'utente
  (11/12), si fa dopo storia e issue.

## 7. Proposta per la fase 1 (22/12, **da approvare**)

Un'idea sola tiene insieme le quattro storie: **che cosa resta quando si lascia
un posto**. Ognuno dà via un uovo, non il compagno, e ogni shiny ha la sua ragione.
Tutto ciò che segue è **invenzione nostra**, tranne dove c'è scritto "nel gioco".

**Lorelei, Isole Spumarine.** *Perché non è più nella Lega*: nel gioco il vulcano
di Cannella ha eruttato e Blaine si è spostato alle Spumarine. L'eruzione ha
scaldato il mare: i Lapras se ne sono andati, e lei ha lasciato il posto per
riportarli. *Passi*: (1) un pescatore a Fucsiapoli racconta di una donna che ogni
notte rompe il ghiaccio in mare; (2) Blaine, in palestra, dà un **Gelomai**: "il mio
vulcano le deve almeno questo"; (3) Lorelei in fondo alla grotta, lotta. *L'uovo*:
**Lapras**, il primo deposto da quando la colonia è tornata; i nati dopo l'eruzione
hanno il guscio di un altro colore.

**Agatha, Lavandonia.** *Perché non è più nella Lega*: non ha perso. Ha chiesto a
Karen di battere il suo Gengar, e quando è successo le ha lasciato la sedia. Ora sta con
i Pokémon che nessuno viene più a trovare. *Passi*: (1) il Prof. Oak a Biancavilla
parla, con imbarazzo, di una vecchia rivale; (2) alla Casa delle Anime manca lo
**Spettrotarga** di una tomba senza nome; (3) la sera, Agatha a quella tomba, lotta.
*L'uovo*: **Gastly**, "nato da nessuno": è comparso fra le tombe una notte.

**Bruno, Dojo di Zafferanopoli.** È ancora nella Lega: qui torna da allievo.
*Passi*: (1) il maestro del Dojo ricorda un ragazzo che perse la prima prova e tornò ogni
giorno; (2) Chuck, che al Dojo c'è già, dà la **Cinturanera** che si scambiarono; (3)
Bruno al Dojo, lotta. *L'uovo*: **Machop**, della linea del suo Machamp: ogni
generazione un piccolo nasce di quel colore, e per tradizione va a chi ha vinto.

**Lance, Tana del Drago.** È il Campione: qui è il nipote dell'anziano.
*Passi*: (1) Clair ammette che da piccola perdeva sempre contro il cugino; (2)
l'anziano del Santuario affida una **Squama Drago** da riportare all'acqua; (3) Lance
sul lago, lotta. *L'uovo*: **Dratini**, colore che il clan attribuisce a chi "è stato
scelto, non a chi comanda"; il suo Dragonite nacque blu, e lui lo sa.

**Da decidere** (una risposta per riga basta):

1. L'idea comune va bene, o preferisci quattro storie indipendenti?
2. Lorelei via per i Lapras: sì, o un'altra ragione?
3. Agatha che cede il posto a Karen: sì? (Cambia come si legge Karen nella Lega.)
4. Gli strumenti si **tengono** o si consegnano? (Proposta: si consegnano, come prova.)
5. Per Bruno e Lance: la lotta è **in più** rispetto a quelle nella Lega, D2: confermi?
