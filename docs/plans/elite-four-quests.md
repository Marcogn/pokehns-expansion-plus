# Piano: missioni dei vecchi Superquattro

**Stato (23/12): chiuso.** Tutte le fasi in #259, in `master` con la PR #261, insieme
a `polish-1` su cui il codice poggia (id 22 del libro, smoke test): niente branch
proprio. Dialoghi (§8) approvati dall'utente il 22/12. **Non provata la difficoltà
delle quattro lotte**: se serve ritoccarla, squadre in `src/data/trainers_hns.party`.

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

Risposte dell'utente del 22/12 alle domande del §7:

| # | Decisione |
| --- | --- |
| D9 | L'idea comune ("che cosa resta quando si lascia un posto") va bene così. |
| D10 | Lorelei ha lasciato la Lega per i Lapras; Agatha ha ceduto il posto a Karen. |
| D11 | Gli strumenti **si consegnano**. Sono strumenti chiave: non si vendono, non si buttano, non si randomizzano. |
| D12 | La lotta è **in più** rispetto alla Lega, con le squadre originali. |

## 3. Fatti verificati

### 3.1 Superquattro: cosa c'è già (11/12)

- Sprite in campo nella ROM: `OBJ_EVENT_GFX_LORELEI`, `OBJ_EVENT_GFX_AGATHA`
  (grafica FRLG, `include/constants/event_objects.h:328-330`, puntatori in
  `object_event_graphics_info_pointers.h:875-877`), `OBJ_EVENT_GFX_BRUNO_HNS`,
  `OBJ_EVENT_GFX_LANCE_HNS`. **Da guardare** se lo stile FRLG di Lorelei e
  Agatha stona accanto agli sprite HnS (render, CLAUDE.md §2).
  **Corretto il 22/12**: non erano nella ROM, ma dietro `#if IS_FRLG` (al loro
  posto compariva il bambino ninja). Copiati nel blocco HnS; lo stile va bene.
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

## 7. Proposta per la fase 1 (22/12, **approvata lo stesso giorno**: D9-D12)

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

**Cosa è cambiato scrivendola**:

- **Blaine non è in palestra**: dopo la 16ª medaglia è a Cannella, poi al Dojo. Il
  ricordo lo dà in tutti e due. Lo stesso vale per Chuck (palestra o Dojo).
- Nomi veri nel gioco: `UNMELTING ICE`, `GRAVE TAG`, `WORN BELT`, `FIRST SCALE`,
  oggetti nuovi e non quelli già esistenti, che si possono vendere.
- Lo Spettrotarga non è "sparito" e basta: l'ha portato via il vento, e l'ha
  raccolto un vecchio di Lavandonia (il terzo personaggio della missione).
- **Il randomizzatore cambia la specie alla schiusa**, non alla consegna: il §3.4
  non lo diceva. Vedi `.claude/rules/elite_four_quests.md`.

**Verificato in emulatore (22/12)**: le quattro missioni dall'inizio alla fine
parlando davvero coi personaggi; prima della 16ª medaglia, ricordo, lotta, uovo,
schiusa shiny della specie giusta con randomizzatore acceso e spento (controprova: due
uova normali cambiano specie); Blaine e Chuck al Dojo; rifiuto, sconfitta e secondo
tentativo; squadra piena e poi anche PC pieno; Agatha assente a mezzogiorno; ogni passo
del libro. Non provato: la difficoltà delle quattro lotte, che va giocata.

## 8. Dialoghi (approvati il 22/12)

"/" = pagina nuova. Il testo del gioco è in
`data/scripts/elite_four_quests.inc`: una riga si cambia in tutti e due i posti.

### Comuni

| Riga | Testo |
| --- | --- |
| `EggReceived` | {PLAYER} received an EGG! |
| `EggToPC` | There was no room in the party. The EGG was sent to the PC. |
| `NoRoomForItem` | Your BAG is full. Make some room and come back. |

### Lorelei

| Riga | Testo |
| --- | --- |
| `FishermanBefore` | The sea south of here is colder than it used to be. Good for fish, bad for fingers. |
| `FishermanStory` | All those BADGES! Then you can hear a fisherman's story and not laugh. / When I fish at night, I see a woman out at sea, all alone. / She breaks the ice around the SEAFOAM ISLANDS, one block after another, and drops it in the water. / I asked her why. She only said: “They can't find their way home.” / BLAINE went quiet when I told him. Ask him who she is. / If he isn't on CINNABAR ISLAND, he's at the FIGHTING DOJO in SAFFRON. |
| `FishermanAfter` | She was out there again last night. BLAINE knows who she is. I could tell by his face. |
| `FishermanDone` | I heard singing out at sea last night. I put my rod down and just listened. |
| `BlaineIce` | A woman breaking ice at SEAFOAM? So she's still at it… / That's LORELEI! She was in the ELITE FOUR, and nobody was better with ICE-type POKéMON! / When my volcano erupted, it warmed the sea. The LAPRAS of SEAFOAM all fled. / She left the LEAGUE to bring them back. / Take her this. It was in the crater, and no fire of mine ever melted it! / My volcano owes her that much. |
| `BlaineIceAfter` | She'll be down in the caves of the SEAFOAM ISLANDS, where the water is deepest. |
| `LoreleiMeet` | Stop there. The ice is thin, and you're loud. / BLAINE sent you? What is that you're holding? |
| `LoreleiStory` | It doesn't melt. Not even in my hand. With this I can keep the whole cave cold. / I'm LORELEI. People say I must have lost, to leave the ELITE FOUR. I didn't. / The sea turned warm and the LAPRAS left. Somebody had to cool the water and call them, every night. / This week the first one answered. You can see it over there. / It doesn't trust weak TRAINERS. Neither do I. |
| `LoreleiAsk` | Show me what won you all those BADGES. Shall we begin? |
| `LoreleiNo` | Take your time. Ice has plenty of it. |
| `LoreleiDefeat` | LORELEI: So that is how it feels to thaw. |
| `LoreleiEgg` | You didn't hurry. I like that. / The LAPRAS laid this EGG here, the first one since they came home. / The ones born after the eruption have shells of another color. I don't know why. The sea doesn't explain itself. / This one should see more than a cave. Will you show it the world? |
| `LoreleiNoRoom` | You have no room for the EGG. I'll keep it cool until you do. |
| `LoreleiDone` | Two more came in last night. If you stay quiet, you can hear them sing. |

### Agatha

| Riga | Testo |
| --- | --- |
| `OakStory` | {PLAYER}, have you been to LAVENDER TOWN lately? / An old rival of mine lives there now. AGATHA, once of the ELITE FOUR. / We were young together. She was tough, and… ahem. Rather good-looking. / She hasn't spoken to me in years. She says the POKéDEX made me soft. / They say she spends her evenings at the SOUL HOUSE. MR.FUJI would know. / If you see her, tell her… No. Don't say I asked. |
| `FujiStory` | You are looking for AGATHA? She comes after dark, when the others have gone home. / She sits by a grave that has no name. Nobody else has ever visited it. / The wind took the tag that hung on it. She won't admit it, but it troubles her. / An old man here in town picks up whatever the wind leaves. Would you ask him? |
| `FujiWait` | An old man in town picks up whatever the wind leaves. He may have found the tag. |
| `FujiItem` | You found it. AGATHA comes here after dark. I think you should give it to her yourself. |
| `GrampsTag` | This tag? I found it by the fence, after a windy night. / There's no name on it, but I couldn't throw it away. It felt as if somebody was watching me. / It's from the SOUL HOUSE? Then please, take it back. |
| `AgathaMeet` | A child, at this hour? Hah! And not even shaking. / What's that in your hand? |
| `AgathaStory` | So it came back. / There's no name on it because nobody remembers it. That's why I come. / I'm AGATHA. They say I got too old for the LEAGUE. Nonsense! / I told KAREN: beat my GENGAR, and my seat is yours. It took her eleven tries. / I was never so pleased to lose. / OAK sent you, didn't he? That old duff could come himself. |
| `AgathaAsk` | My GENGAR hasn't had a good fright in ages. Care to give it one? |
| `AgathaNo` | Afraid of the dark after all? Come back when you are bored of it. |
| `AgathaDefeat` | AGATHA: Hah! Now that was a proper fright! |
| `AgathaEgg` | KAREN had that same look the night she won. / Here. This EGG turned up among the graves one night. No nest, no parents. / A GHOST born of nobody has a color of its own. All it needs is someone who will remember its name. / That's you, child. |
| `AgathaNoRoom` | No room for one little EGG? Then make some. It has waited longer than you have. |
| `AgathaDone` | Visit the ones who have nobody. It costs you nothing. / And tell OAK I'm still tougher than he is. |

### Bruno

| Riga | Testo |
| --- | --- |
| `MasterBefore` | Bow when you come in, bow when you leave. What you do in between is up to you. |
| `MasterStory` | You have every BADGE there is. Then you will understand this story. / Years ago a boy came to this DOJO and lost his first trial in ten seconds. / He was back the next morning, and lost. And the next, and the next. / On the hundredth day he won. He bowed and left. / That boy was BRUNO of the ELITE FOUR. / He trained here with CHUCK of CIANWOOD. They swapped belts when they parted. / If BRUNO's belt came back to this DOJO, I believe that he would, too. |
| `MasterAfter` | CHUCK still has BRUNO's belt, in CIANWOOD. He would never throw it away. |
| `MasterItem` | That is the belt. And look who is standing on our floor. |
| `MasterDone` | He lost again, and he left smiling. That is the whole lesson. |
| `ChuckBelt` | WAHAHAH! BRUNO's old belt? Of course I have it! / We swapped them when we left the DOJO. He told me: “Give it to someone who knows how to lose.” / You don't lose much, do you? Never mind! Someone has to teach him! / Take it to the DOJO in SAFFRON! |
| `BrunoMeet` | My master said that somebody would come. / That belt… |
| `BrunoStory` | CHUCK kept it all this time. / At the LEAGUE I am BRUNO of the ELITE FOUR. Here I am the boy who lost. / I come back so that I don't forget him. Strength that forgets where it began is only weight. |
| `BrunoAsk` | This floor has seen me lose ninety-nine times. Will you try to make it a hundred? |
| `BrunoNo` | Then breathe. I will be here. |
| `BrunoDefeat` | BRUNO: One hundred. HOO HAH! |
| `BrunoEgg` | Good. I needed that. / This EGG is from my MACHAMP's family. Once in a generation, one is born with skin of another color. / We never keep it. It goes to the one who won. / Train it well. And let it lose, sometimes. |
| `BrunoNoRoom` | You have no room for the EGG. Go and make some. I am used to waiting. |
| `BrunoLeaves` | I return to the LEAGUE. We will meet there, too. |

### Lance

| Riga | Testo |
| --- | --- |
| `ClairStory` | You again. Fine. I'll tell you something, and you'll forget who said it. / As children, LANCE and I battled every day by the lake in the DRAGON'S DEN. I never won. Not once. / People said it was in his blood. We have the same blood! He just never stopped training. / These days he goes to the DEN alone, and he won't say why. / Our grandfather knows. He's at the SHRINE. Go and ask him. I certainly won't. |
| `ElderScale` | LANCE? Yes, he comes to the lake. A CHAMPION has nobody to ask, so he asks the water. / When one of our DRAGONS sheds its first scale, we give it back to the lake. / This one is from his DRATINI. He was ten. He told me that he had lost it. / He had hidden it, of course. I found it that same night. / Take it to him. It's time he gave it back himself. |
| `ElderAfter` | He is by the lake, near the entrance of the DEN. Give him the scale. |
| `LanceMeet` | {PLAYER}! I didn't expect to see you here. / Wait. That scale… |
| `LanceThrow` | LANCE let the scale go. It sank without a sound. |
| `LanceStory` | So my grandfather knew all along. / I told him that I'd lost it. I was afraid that DRATINI would belong to the lake, and not to me. / Everyone else sees the CHAMPION's cape. Here I'm the elder's grandson, who told a lie. |
| `LanceAsk` | I have nothing left to hide. Will you battle me, with the team I had when I joined the ELITE FOUR? |
| `LanceNo` | Of course. The lake isn't going anywhere, and today neither am I. |
| `LanceDefeat` | LANCE: I lost… and I feel lighter for it. |
| `LanceEgg` | Our clan says that a DRATINI of this color isn't for the one who leads, but for the one who is chosen. / Mine was born blue. I know which of the two I am. / I think that you're the other. Please, take this EGG. |
| `LanceNoRoom` | You have no room for the EGG. Go and make some. I'll wait here. |
| `LanceLeaves` | I should get back to the LEAGUE. Come and see me there, with everything you have! |
