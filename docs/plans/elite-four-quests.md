# Piano: missioni dei vecchi Superquattro

**Stato (12/12): piano riscritto con le richieste dell'utente (retroscena del
"pensionamento", tutto a Kanto, niente luoghi nuovi); nessuna fase fatta. Non è
più in coda: `story-quests` e `open-issues-1` sono in `master` (#172, #185).
Aperta una sola scelta, D6 (TcloneR o ace in eredità). Branch:
`plan/elite-four-quests` (non esiste ancora: lo crea la prima `/next-phase`).**

Missioni nuove, non un port. Prima di toccare il codice leggere
`.claude/rules/quest_book.md`, la ricetta `/add-quest` e
`docs/plans/side-quests.md` §2 (D1, regola dei dialoghi).

## 1. Cosa si fa

Quattro missioni piccole, una per **Lorelei, Bruno, Agatha e Lance** (i
Superquattro di Rosso/Blu), per onorarli. Raccontano **perché non sono più i
Superquattro di Kanto**: ognuno si è ritirato in un posto che il giocatore già
conosce. Si aprono dopo le 16 medaglie e finiscono, ognuna per conto suo, con
una lotta contro di loro (squadra classica potenziata) e con un lascito (D6).
Nel quest book vanno in fondo all'ordine di storia (`story-quests.md`, D5).

## 2. Decisioni prese

Risposte dell'utente (10-11/12).

| # | Decisione |
| --- | --- |
| D1 | **Aperte dopo le 16 medaglie**: soglia = `FLAG_BADGE16_GET` (Blue, stessa soglia della chiamata di Oak per il Monte Argento). |
| D2 | **Squadre "classiche potenziate"**: le specie della loro squadra di Rosso/Blu/FRLG (riferimento nel repo: `src/data/trainers_frlg.party`), con mosse, strumenti, nature e livelli da post-game. |
| D3 | **Non troppo grosse**: 2-3 passi ciascuna, l'ultimo è la lotta. |
| D4 | **Dialoghi: li scrive l'utente alla fine** (12/12), come per Rocket e PokeRide: la sessione elenca i dialoghi che servono (NPC, mappa, situazione, condizione), prepara una **pagina artifact** in cui l'utente scrive (accetta/riscrivi), poi impagina e traduce. Fino ad allora restano segnaposto inglesi `TODO(dialoghi)`: il codice non li aspetta. |
| D5 | **Tutte a Kanto, nessun luogo nuovo** (12/12): si usano mappe `_hns` già nel gioco (§3.2). Ogni missione dà **contesto sul loro ritiro** dai Superquattro. |

**D6, APERTA (scelta dell'utente)**: che fine fa il Pokémon più forte di
ognuno. Analisi e raccomandazione in §3.3.

**Da decidere con l'utente nella fase 1**: conferma di luoghi e trame (§3.2),
premi, e il conflitto di Bruno e Lance (§3.2).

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

### 3.2 Lore, luoghi e proposta di partenza (da approvare in fase 1)

Fonti (lette il 12/12): Bulbapedia, [Lorelei](https://bulbapedia.bulbagarden.net/wiki/Lorelei),
[Bruno](https://bulbapedia.bulbagarden.net/wiki/Bruno),
[Lance](https://bulbapedia.bulbagarden.net/wiki/Lance),
[Agatha](https://bulbapedia.bulbagarden.net/wiki/Agatha),
[Elite Four](https://bulbapedia.bulbagarden.net/wiki/Elite_Four). Canone:
Bruno è l'unico che resta nella Lega fra Gen I e Gen II, Lance passa da
Superquattro a Campione; di Lorelei e Agatha non c'è un "dopo" nei giochi.
**Il pensionamento è quindi invenzione nostra**: va scritto come tale, senza
attribuirlo al canone.

**Come stanno oggi nel gioco** (verificato sul repo il 12/12):

- **Lance è il Campione** (`PokemonLeague_ChampionsRoom_hns`: `TRAINER_LANCE_1/2`
  e `LANCE_POSTOBC`), **Bruno è nella Lega** (`PokemonLeague_BrunosRoom_hns`:
  `TRAINER_BRUNO_1/2` e `BRUNO_POSTOBC`). **Lorelei e Agatha non hanno nessuna
  mappa `_hns`**: esistono solo stanze `_Frlg` non usate.
- **Conflitto da risolvere con l'utente**: "ex Superquattro" vale al volo per
  Lorelei e Agatha, ma Bruno e Lance sono ancora nella Lega di HnS e restano lì
  (le loro lotte e rivincite non si toccano). Due modi di raccontarlo, il
  secondo è la mia raccomandazione: **(a)** dopo che il giocatore è Campione
  lasciano la Lega e le due stanze restano com'erano (incoerente se si rientra);
  **(b)** il "pensionamento" è dalla **vecchia Lega di Kanto** (quella di
  Rosso/Blu, sciolta da tempo), non dalla Lega di oggi: la missione è una
  rivincita con la **squadra di allora** in un luogo di Kanto, senza dire che
  hanno lasciato il posto. Con (b) nessuna stanza della Lega cambia.

| Chi | Luogo proposto (mappe `_hns` esistenti) | Ritiro, in breve | Passi |
| --- | --- | --- | --- |
| Lorelei (Ghiaccio) | Isole Spumarine (`SeafoamIslands_1F/B1F_hns`) | torna al freddo dell'isola dopo la Lega; chiede un favore legato al ghiaccio | 2-3 |
| Bruno (Lotta) | Dojo di Zafferanopoli (`SaffronCity_FightingDojo_hns`, o la sala VIP) | si allena "come ai tempi della vecchia Lega" | 2-3 |
| Agatha (Spettro) | Lavandonia (una delle `LavenderTown_House*_hns`, poi la Torre, se c'è) | ritirata fra i fantasmi; aggancio dalla foto in casa di Kurt (Bulbapedia: Agatha, Oak e Kurt giovani) | 2-3 |
| Lance (Drago) | Altopiano Indaco / Via Vittoria di Kanto (`IndigoPlateau_hns`, `VictoryRoadKanto_*_hns`) | Tana del Drago e Lago d'Ira sono a Johto, quindi fuori; rivincita con la squadra di quando era Superquattro | 2-3 |

I luoghi **non sono scelti dall'utente** e la **mappa precisa e la casella
dell'NPC** vanno guardate in fase 1 (quante `object_events` libere, se la casa
di Kurt in HnS mostra davvero la foto). Sprite: `OBJ_EVENT_GFX_LORELEI` e
`_AGATHA` sono FRLG (§3.1), da affiancare a quelli HnS prima di scegliere.

### 3.3 D6: TcloneR attivo o ace in eredità (da decidere)

Costi **verificati sul codice** (12/12):

- **Ace in eredità**: nessun costo di salvataggio. Si fa come per Rocket e
  Red's Path: `CanCatchTrainerMon` (`src/battle_util.c:10990`) rifiuta i 4 id
  (676-679, oltre i 664 bit di `tclonerTrainerFlags`), e l'assert di
  `src/tcloner.c:50` si estende ai nuovi "ultimi allenatori". Il regalo si
  scrive come `Oak_GiveStarter` (`src/side_quests.c:547`): `CreateMon` + OT col
  nome del Superquattro, ID fisso, Ball scelta, `GiveScriptedMonToPlayer`,
  squadra piena = PC, randomizzatore come ogni dono.
- **TcloneR attivo**: serve allargare `TCLONER_TRAINER_FLAGS_BYTES` da 83 a 85
  (`include/constants/tcloner.h:27`; 680 bit coprono fino all'id 679). Il campo
  sta in `SaveBlock2` e dopo di lui c'è `filler[0x68 - 83]` (`global.h:478`, 21
  byte "ex Dex Flags"): due byte si prendono da lì, senza spostare il layout.
  **Da verificare** che quei byte leggano zero in un `.sav` vecchio e che nulla
  li usi, e **si perde** la regola "gli infiltrati sono gli ultimi" (le reclute
  661-675 finirebbero dentro il campo: innocuo, ma l'assert va riscritto).
- **Effetto sul gioco**: col TcloneR si può clonare **tutta** la loro squadra
  (5 specie ciascuno: Lapras, Machamp, Gengar, Dragonite…), anche senza
  vincere la lotta della missione, e vale 4 punti in più sul contatore (che si
  ferma a 100, `tcloner.c:30-40`: nessun premio nuovo). Con l'eredità prendi
  **uno** Pokémon, il loro, con una storia.

**Raccomandazione: ace in eredità, TcloneR spento su di loro.** Motivi: (1) è
l'unica che dà un significato al "ritiro": passare il proprio compagno di
battaglia è la chiusura naturale della storia; (2) zero rischio sul
salvataggio, come per Rocket (D6 di quel piano) e Red's Path; (3) clonare 5
Pokémon da ciascuno li farebbe diventare squadre da rubare, non persone.
**Contro, onesto**: chi usa il TcloneR perde la scorciatoia; la squadra
"classica" si vede ma non si porta via, e un regalo fisso è meno flessibile di
una cattura (specie bloccata, salvo randomizzatore). **Da decidere dell'utente**:
quale Pokémon è l'ace di ognuno (candidati dalle squadre FRLG di §3.1:
Lapras, Machamp, Gengar, Dragonite, ma Lance in HnS ha anche Gyarados e
Charizard) e se il regalo è al livello della squadra potenziata o più basso.

## 4. Spazio misurato

- **ROM**: 95,46 % al 11/12 (CI di `master` 5aaefb67, 1 523 052 byte
  liberi; ~852 KB alla soglia del 98 %). Quattro squadre e i testi: decine
  di KB al massimo; nessuno sprite nuovo previsto. **Da rimisurare** a
  inizio piano: prima arrivano gli altri due.
- **Salvataggio**: flag dalla riserva 0x4D4-0x4FF (stima 3-4 per missione)
  e i flag "battuto" dei 4 id nuovi (già nella tabella dei 864). Da
  ricontrollare che la riserva sia ancora libera dopo gli altri piani.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Progetto con l'utente** (niente codice): D6, conflitto di Bruno e Lance (§3.2), luogo esatto e NPC libero in ogni mappa, ace e premi, squadre (D2) di tutti e quattro; render degli sprite FRLG di Lorelei e Agatha accanto a uno HnS; **elenco dei dialoghi** (D4) | **Sonnet 5.5** | §2 aggiornato con le scelte; squadre e ace scritti nel piano; immagine dello sprite guardata; elenco dei dialoghi pronto |
| 2 | **Fondamenta + Lorelei e Agatha**: id allenatori 676-677, squadre, flag dalla riserva, `QUEST_E4_*` nel libro e nell'ordine di storia, script e NPC nelle mappe, punti esclamativi (`side_quest_marks.c`) | **Sonnet 5.5** | build verde; in emulatore con 16 medaglie (debug): missione bloccata prima, aperta dopo, lotta vinta → completata, premio una volta; un `.sav` vecchio legge i flag nuovi a zero |
| 3 | **Bruno e Lance** | **Sonnet 5.5** | come la 2 per i due nuovi; nessuna interferenza con le lotte della Lega di HnS (Bruno e Lance in Lega invariati) |
| 3b | **Pagina dei dialoghi** (artifact in cui l'utente scrive, come per Rocket e PokeRide); poi impaginazione e traduzione | **Sonnet 5.5** | testi approvati dall'utente nel piano; nessun `TODO(dialoghi)` rimasto |
| 4 | **Documenti e revisione finale**: `CHANGELOG.md`, `quest_book.md`, FAQ; `/code-review` medio sull'intero diff; ROM consegnata | **Opus 5.5** | CI verde, ROM sotto il 98 %; le quattro missioni nel libro in tutti e due i temi col `.srm` dell'utente. **Serve il `.srm`** |

## 6. Scartato, e perché

- **Mappe nuove per Lorelei** (Four Island, Isole Sevii): spazio e lavoro
  sproporzionati per una missione piccola.
- **Nella stessa fase della storia**: separato su richiesta dell'utente
  (11/12), si fa dopo storia e issue.
