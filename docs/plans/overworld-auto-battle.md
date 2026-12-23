# Piano: lotta automatica nel campo

**Stato (23/12): piano scritto, nessuna fase fatta.** Branch:
`plan/overworld-auto-battle` (da creare dopo il merge del piano in `master`).

Nata da #170 (la modalità Pokémon di OVERWORLD CATCH, spenta con
`THROW_MON_MODE`). Ispirata alla modalità Vai di Scarlatto e Violetto (SV).

## 1. Cosa si fa

Con un tocco di L si passa dalla Ball al Pokémon che ti segue; R lo manda
contro il selvatico davanti, entro 5 caselle: rientra nella Ball, la Ball
vola e lui esce accanto al bersaglio. I due si scontrano sulla mappa
(due "saltelli" a testa), senza schermata di lotta:

- **vince**: il selvatico sparisce, il nostro torna e un banner dice quanta
  Esp. ha preso (un terzo della normale, solo a lui), con l'eventuale salita
  di livello; può aver perso qualche PS. Torna di corsa;
- **perde**: torna con metà dei PS massimi in meno (mai sotto 1) e la
  faccina triste; il selvatico resta dov'è.

## 2. Decisioni prese

Utente, 23/12.

| # | Decisione |
| --- | --- |
| D1 | **Si lancia chi ti segue.** La scelta di un altro della squadra (L tenuto + sinistra/destra) è la fase 4, tagliabile. |
| D2 | **Esclusi shiny, alfa, roamer e sciami**: il Pokémon rifiuta e non succede niente al selvatico. |
| D3 | **Nessuna evoluzione nel campo**, come in SV: arriva al primo livello preso in una lotta vera (o con una Caramella Rara). |
| D4 | **Mosse nuove**: non si imparano sul posto; il banner avvisa e si recuperano dal ricorda mosse. |
| D5 | **Nuzlocke: sconfiggere un selvatico così consuma la zona**, se no si eliminano gratis gli incontri sgraditi. Una sconfitta non la consuma. |
| D6 | **Esp.: un terzo** di quella della lotta vera, solo a chi ha combattuto. Niente EV, niente PP (come SV). |
| D7 | **Zona Safari protetta**: lì la modalità non si attiva. Vale per tutti i luoghi già vietati al lancio della Ball (`IsThrowDisabledHere`: Safari, Gara Pigliamosche, Pike, Piramide, Trainer Hill). |
| D8 | **ARCEUS FORMULAS non cambia la formula di questa lotta**: danno, STAB, tipi e riduzione dei selvatici di inizio gioco restano fuori. Le **statistiche** invece sono quelle vere del Pokémon, che con l'opzione accesa sono già quelle di Arceus: effetto indiretto, misurato nel §3.3. |
| D9 | **Parte dalla Ball** (rientro del follower, volo, uscita accanto al selvatico) e **torna di corsa**: chi ti segue di solito è dietro di te, e correndo ti attraverserebbe. |
| D10 | **Il pannello in basso sparisce al lancio**: durante lo scontro ingombra. |
| D11 | **Testi dei banner**: `{nome} gained N Exp. Points!` + `HP x/y`; `{nome} grew to Lv. N!` + `It can now relearn {mossa}.` se c'è una mossa nuova; `{nome} lost and came back!` + `HP x/y`. |

D9-D11 dai mockup del 23/12 (motore vero in posa sul Percorso 29: pannello,
Ball, `EXIT_POKEBALL`, salti, faccina e banner esistono già tutti).

**Scelte di implementazione** (proposte, non ancora dette dall'utente una per
una: si cambiano in fase se non piacciono). SV non le documenta:

- P1. Colpisce per primo il più veloce; a pari velocità, a caso.
- P2. La simulazione parte dai PS **massimi** di tutti e due; la perdita si
  toglie dai PS veri, minimo 1.
- P3. Con 1 PS il Pokémon non parte (tranne chi ha 1 PS massimo, Shedinja).
- P4. A = la più alta fra Attacco e Att. Speciale, D = la difesa
  corrispondente; tipo = il migliore fra quelli dell'attaccante.
- P5. CANDY JAR, catena DexNav, missioni e Pokédex non si muovono.
- P6. Tocco di L in un luogo vietato: la modalità resta su Ball; entrando in
  un luogo vietato con la modalità Pokémon accesa, torna su Ball.
- P7. **Un altro selvatico tocca te durante lo scontro**: parte la lotta
  vera. Prima della transizione la lotta automatica si chiude da sola con
  l'esito già deciso (PS, Esp., livello, selvatico tolto se sconfitto) e il
  Pokémon torna disponibile, come fanno oggi le Ball a terra. È di solito il
  primo della squadra: entra in lotta **con i PS che gli sono rimasti**. Il
  banner esce dopo la lotta. Con la Ball ancora in volo il lancio è
  annullato, senza effetti.
- P8. **Un altro selvatico tocca il Pokémon che sta lottando** (o tu tocchi il
  suo avversario): non succede niente, i due sono un ostacolo. Mai due contro
  uno. Gli altri selvatici continuano a girare, notarti e inseguirti.
- P9. **Uno scontro per volta**: finché il Pokémon non è tornato R non lancia
  niente, nemmeno una Ball, e Start resta chiuso.

## 3. Fatti verificati (23/12, `master` a98b712e)

### 3.1 Scarlatto e Violetto

Fonte: pagina *Let's Go!* di Bulbapedia (screenshot dell'utente: il sito
rifiuta la lettura automatica); esclusione degli shiny e assenza di EV
confermate da [Serebii](https://www.serebii.net/scarletviolet/letsgo.shtml).
La pagina si dichiara incompleta su Esp. e su che cosa voglia dire "vincere".

`danno = (2 × Livello / 5 + 2) × A × Potenza / (50 × D + 2) × rand × 1,5 × Tipo`

- Potenza 40; 30 se il tipo scelto è inefficace contro entrambi i tipi del
  difensore. `rand` 0,85-1. Tipo ×2 superefficace, ×0,5 poco efficace **o
  inefficace** (mai 0: la simulazione finisce sempre).
- Il `+2` sta **al denominatore**, come stampato. La formula classica lo
  somma fuori: può essere un errore della pagina, l'effetto è piccolo.
- PS persi, sul massimo: 0 con almeno il 75% di PS rimasti nella
  simulazione, 5% con 50-74, 10% con 25-49, 25% con 1-24, 50% se perde.

### 3.2 Codice

- `src/overworld_catch.c`: `THROW_MON_MODE` (`:62`), `CanMonBeThrown`,
  `ScrollMon`, `FindThrowTarget` (salta il follower: qui è lui a partire),
  ramo `monMode` di `OverworldCatch_TryThrow` che oggi avvia la lotta vera
  (D17 di `overworld-catch.md`): **lo sostituisce la lotta automatica**, e
  con lui cade `gOverworldThrowLeadSlot`. In quella funzione il controllo
  `IsThrowDisabledHere` viene **prima** del ramo `monMode`: D7 è quasi già
  fatto, manca solo il tocco di L (P6).
- `CreateMonFromOWE` (`src/wild_encounter_ow.c`) crea il selvatico completo
  senza lotta. **Sullo stack, mai in `gEnemyParty`** (`overworld_catch.md`).
- `HoldOWEForThrow`, `RemoveCaughtOWE`, `ForceOWEToNoticePlayer`: tenere,
  togliere e allertare un selvatico, già usati dalla cattura.
- `GetTypeModifier` (`battle_util.h:269`) funziona fuori dalla lotta.
- **Esp.**: il conto sta dentro `Cmd_getexp`; `ApplyExperienceMultipliers`
  prende un battler e legge `gBattleMons` per il livello. Va separata una
  versione senza battler, usata da tutti e due. `B_SCALED_EXP` è GEN_3: base =
  `expYield × livello / 7`, niente scala col livello. Rispettare
  `tx_Challenges_ExpMultiplier` (0X = niente Esp.), `FLAG_DISABLE_EXP_GAIN`,
  il level cap (come in `Cmd_getexp`, **mai abbassare** chi è sopra) e il
  livello 100.
- `TryIncrementMonLevel` (`src/pokemon.c:8167`) sale di un livello e rispetta
  il cap, ma **non** ricalcola le statistiche: serve `CalculateMonStats`, e
  `AdjustFriendship(FRIENDSHIP_EVENT_GROW_LEVEL)`.
- **Zona Nuzlocke**: stesse condizioni di `GiveCaughtMon` (niente zona con
  Species Clause, One Type o regola sospesa).
- **Faccina triste già presente**: `FOLLOWER_EMOTION_SAD`, fotogrammi 4 e 5 di
  `graphics/misc/emotes.png` (HGSS); si mostra con `ObjectEventEmote`
  (`static`) → `FLDEFF_EMOTE`. Niente da prendere da Team Aqua.
- **Follower**: `MOVEMENT_TYPE_FOLLOW_PLAYER` copia i passi del giocatore, e
  `RemoveObjectEventsOutsideView` non lo toglie mai. Va sganciato per la
  durata della lotta e riagganciato. Manca (`UpdateFollowingPokemon`) con
  l'opzione spenta, NPC al seguito, PokeRide, sprite grandi al chiuso; in
  Surf è invisibile. È `GetFirstLiveMon()`, non per forza lo slot 0.
- **VRAM**: ogni oggetto tiene tutto il suo foglio (10 tile libere su 1024
  misurate nel Safari). Il follower è già caricato, un altro membro no: per
  questo la scelta è l'ultima fase.
- **Contatto** (`TryTriggerOverworldWildEncounter`, `wild_encounter_ow.c:1552`):
  oggi fa partire la lotta sia se un selvatico tocca il giocatore sia se tocca
  **il follower** (`OBJ_EVENT_ID_FOLLOWER`). Il Pokémon in campo, lontano dal
  giocatore, la farebbe partire a distanza: serve una guardia accanto a
  `OverworldCatch_IsOWEInBall` (P8), per lui e per il suo avversario.
- **Fra il contatto e la lotta** c'è uno script (`lock`, avvicinamento, "!",
  verso): i controlli sono bloccati, quindi lo scontro sta fermo; si chiude in
  `OverworldCatch_OnBattleStart`, che gira **prima** che la lotta legga la
  squadra. L'esito va deciso all'impatto, come `ResolveImpact`.
- Tetto di 3 selvatici a terra (2 in grotta e in acqua): l'avversario conta,
  quindi in giro ce ne sono al massimo altri due.
- **Cose che possono succedere a metà**: lotta che parte
  (`OverworldCatch_OnBattleStart`), warp, script, cambio di mappa a piedi.
  Start è già bloccato con una Ball fuori (`OverworldCatch_IsBallOut`).

### 3.3 Bilanciamento (simulazione fuori dal gioco)

Formula di §3.1 con P1-P4, IV 15, niente EV, natura neutra, basi 70 contro
70, 8000 prove per caso. Perdita di PS tipica:

| Caso | Statistiche classiche | Statistiche di Arceus |
| --- | --- | --- |
| Pari livello | 50% sconfitta, 50% −25% | uguale |
| Lv 20, +2 livelli | −10% | −25% |
| Lv 20, +5 livelli | −5% | −10% |
| Lv 20, +10 livelli | 0 | −5% |
| Lv 20, −2 livelli | sconfitta | uguale |
| Pari livello, superefficace | −5% o −10% | uguale |
| Lv 10, −5 livelli, basi 80 contro 50 | sconfitta | −10% |

L'esito è quasi deterministico: contano livello e tipo, non la fortuna. Con le
statistiche di Arceus il **livello pesa meno e la specie di più**; chi vince
resta quasi sempre lo stesso. Niente da correggere a parte.

## 4. Spazio misurato

- **ROM**: `make hns` pulita, 32 260 324 byte, **96,14%**. Fino all'avviso del
  98% restano circa 620 KB: qui serve solo codice e qualche stringa.
- **Salvataggio: zero byte.** Modalità e lotta in corso stanno in EWRAM;
  l'interruttore è quello di OVERWORLD CATCH. Nessun passo di `saveVersion`.
- **EWRAM**: 95,36% (249 972 byte su 256 KB), restano circa 12 KB: basta un record
  di poche decine di byte, i due Pokémon della simulazione stanno sullo stack.
- **VRAM**: zero col follower (fasi 1-3); un foglio in più nella fase 4.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Esito ed Esp.**: modulo `src/overworld_auto_battle.c` con formula, fasce di PS, Esp. e livelli; `ApplyExperienceMultipliers` separata dai battler. Niente grafica, modalità ancora spenta | **Opus** | build verde; test in `test/` su danno, fasce, minimo 1 PS, tipo inefficace, level cap, 0X; `make check BUILD=hns TEST_SCOPE=core` verde; in emulatore l'Esp. di una lotta vera è **identica** prima e dopo |
| 2 | **Andata, scontro e ritorno** del follower: rientro nella Ball, volo, uscita (D9), pannello giù (D10), due saltelli a testa, ritorno di corsa e riaggancio; guardia sui contatti (P8); il selvatico resta tenuto fino all'esito. `THROW_MON_MODE` acceso, D2 e D7 dentro | **Opus** | emulatore: vittoria e sconfitta fotografate; camminando durante lo scontro il follower si riaggancia; **un selvatico spinto contro il Pokémon che lotta non fa partire niente**; shiny e alfa rifiutati; **in Safari L non cambia modalità e R non manda nessuno**; OVERWORLD CATCH spenta = nulla cambia; il lancio della Ball funziona come prima |
| 3 | **Banner, faccina e casi limite**: Esp., livello, mossa nuova (D4), faccina triste; lotta che parte, warp, script, cambio mappa a metà; follower assente (messaggio); Nuzlocke (D5) | **Sonnet** | emulatore: banner nei due temi; ogni interruzione provata senza follower perso né selvatico congelato; **un secondo selvatico che tocca il giocatore a metà scontro: PS ed Esp. giusti già in lotta, banner dopo** (P7); la zona Nuzlocke si segna solo con la vittoria; salva e ricarica dopo una lotta |
| 4 | **Scelta di un altro della squadra** (tagliabile): L tenuto + sinistra/destra, sprite temporaneo che esce dalla Ball e rientra. Senza VRAM: esito senza animazione, mai un assert | **Opus** | emulatore: scelta e lancio di uno slot diverso dal primo; su una mappa con molti oggetti (Grotta dell'Unione 1F) il ripiego scatta senza blocchi |
| 5 | **Documenti**: regola `overworld_auto_battle.md` e indice di `CLAUDE.md`, `overworld_catch.md` (D17 caduto), `game_modes.md`, FAQ, `OPTIONS.md` se cambia la descrizione, `CHANGELOG.md` | **Haiku** | ogni frase riletta sul codice; CI dei documenti verde |
| 6 | **Revisione finale**: `/code-review` medium sull'intero diff, punti aperti, taratura della frazione di Esp. con l'utente, ROM consegnata, PR di chiusura | **Opus** | CI e smoke test (`tools/smoke/smoke.py --maps`) verdi; ROM del branch provata |

**`.srm` dell'utente**: non serve per le fasi 1-5 (partita nuova più menu
debug); utile nella 6, per provare con una squadra vera.

## 6. Scartato, e perché

- **Statistiche tirate a caso** (prima idea): SV non fa così, e il selvatico
  vero si può già creare senza lotta. A caso, livello e tipo non conterebbero.
- **Formula di danno di Arceus**: pesata per la lotta a turni con mosse vere;
  le fasce di PS di SV sono tarate sulla formula di SV.
- **Esp. a tutta la squadra** (come SV): l'utente la vuole solo a chi combatte.
- **Evoluzione subito**: è una schermata intera, interromperebbe il campo.
- **Attacchi in autonomia** (in SV il Pokémon cerca da sé i selvatici) e
  raccolta di oggetti: fuori misura, e i selvatici ricompaiono di continuo.
- **Faccine di Team Aqua**: quella triste c'è già.
