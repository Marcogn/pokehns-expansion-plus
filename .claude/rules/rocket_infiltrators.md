---
paths:
  - "src/rocket_infiltrators.c"
  - "include/rocket_infiltrators.h"
  - "data/scripts/rocket_infiltrators.inc"
  - "data/maps/LavenderTown_hns/**"
  - "data/maps/CeladonCity_hns/**"
  - "data/maps/CeruleanCity_hns/**"
  - "data/maps/CinnabarIsland_hns/**"
  - "data/maps/FuchsiaCity_hns/**"
  - "data/maps/PalletTown_hns/**"
  - "data/maps/PewterCity_hns/**"
  - "data/maps/Route11_hns/**"
  - "data/maps/Route15_hns/**"
  - "data/maps/Route22_hns/**"
  - "data/maps/Route25_hns/**"
  - "data/maps/Route2_hns/**"
  - "data/maps/Route5_hns/**"
  - "data/maps/SaffronCity_hns/**"
  - "data/maps/VermilionCity_hns/**"
  - "data/maps/ViridianCity_hns/**"
---

# Rocket infiltrati (`rocket-infiltrators`)

Missione di Bellocchio (Looker) a Kanto: 15 reclute Rocket travestite, premi a
5/10/15 battute. Decisioni D1-D14, fatti e verifiche per fase:
`docs/plans/rocket-infiltrators.md`. Qui: dove sta cosa e le trappole. Riferimenti
verificati sul codice il 10/12.

## Dove sta cosa

- **Reclute**: id 661-675, `TRAINER_ROCKET_INFILTRATOR_1..15_HNS`
  (`include/constants/opponents_hns.h:692-706`). Squadre in fondo a
  `src/data/trainers_hns.party` (dalla riga 16344). Conteggio:
  `include/rocket_infiltrators.h:7`.
- **Flag**: accettata e premi 5/10/15 su 0x4D0-0x4D3 (0x4CF è di PokeRide)
  (`include/constants/flags_hns.h:1236-1240`). Temporanei:
  `FLAG_TEMP_ROCKET_HELPERS` (= `FLAG_TEMP_F`, Bellocchio e Abra) e
  `FLAG_TEMP_ROCKET_RECRUIT` (= `FLAG_TEMP_10`, la recluta della mappa), righe
  1245-1246. Nessun byte nuovo nel salvataggio.
- **Script comune**: `data/scripts/rocket_infiltrators.inc` (scena
  `RocketInfiltrator_EventScript_Beaten`, premi `PayPrizes`). Macro in
  `asm/macros/event.inc:3041` (`rocket_infiltrator_transition`) e `:3054`
  (`rocket_infiltrator_npc`).
- **Ogni recluta**: `rocket_infiltrator_transition` nell'`OnTransition`, uno
  script con `rocket_infiltrator_npc`, tre testi (`Claim`: frase sul posto
  "giusta ma sbagliata", ancora travestita, senza "!" e con la musica della
  mappa; `Unmask`: dopo "!" e musica Rocket; `Beaten`) e tre oggetti in fondo a
  `object_events` (recluta, `LOCALID_<MAPPA>_ROCKET_INFILTRATOR`, `_LOOKER`,
  `_ABRA`). Le mappe sono quelle di `paths:` sopra, tranne Lavandonia.
- **Lavandonia** (`data/maps/LavenderTown_hns/scripts.inc`): `CityEnter`
  accende `VAR_TEMP_0` = 1 con `FLAG_IS_CHAMPION` (righe 8-14); `OnFrame`
  (righe 22-23) lancia la missione (`VAR_TEMP_0` = 1) o il premio arretrato
  (= 2).
- **C**: `src/rocket_infiltrators.c`: `FindFreeTiles`, `TurnToward`,
  `CountBeaten`, `IsPrizeOwed` (per Lavandonia), e `IsBeaten/GetBeaten/
  IsAccepted/IsPrizeWaiting` per il libro.
- **Sprite**: Bellocchio `OBJ_EVENT_GFX_LOOKER_HNS` (550,
  `include/constants/event_objects.h:593`, dopo i 548-549 di PokeRide), palette tag `0x119D` (riga 792).
  Abra: `OBJ_EVENT_GFX_SPECIES(ABRA)`. Reclute: sprite HnS esistenti.
- **Quest book**: `src/data/quests.h:1780` (`QUEST_ROCKET_INFILTRATORS`,
  `QUEST_SOURCE_FUNC`, nessuno slot), sottomissioni con `ROCKET_SUB` (riga
  1424), stato in `GetRocketProgress` (1444-1461). Regole del libro:
  `quest_book.md`, sezione O.
- **Cinquanta agenti** (decisione dell'utente, 10/12): `ROCKET_AGENTS_TOTAL` 50
  (`include/rocket_infiltrators.h`), Bellocchio ne prende `sLookerCaught[n]` con
  `n` reclute battute (`src/rocket_infiltrators.c`, 8 alla consegna, 35 già alla
  14ª: la 15ª è la cinquantesima). Il testo della missione cita `sLookerCaught[0]`
  ("eight"): vanno cambiati insieme. Battuta dopo ogni recluta:
  `RocketInfiltrator_EventScript_TellCount` (special `BufferCounts`, tre testi:
  conteggio, "one left", ultimo).
- **Testi**: Bellocchio scritto dall'utente e tradotto; reclute proposte dalla
  sessione e approvate (10/12). Ogni `Claim` si regge su un fatto vero di HnS
  (capopalestra, porto, Torre Radio...): se una mappa o uno script cambia, la
  frase può smettere di essere "sbagliata". Libro: `quests.h:1386-1393`.

## Trappole

- **Coordinate**: `setobjectxyperm` e `getplayerxy` lavorano in coordinate di
  mappa; `ObjectEvent` e `MapGrid*` hanno `MAP_OFFSET` (7,
  `include/fieldmap.h:42`). `FindFreeTiles` converte alla fine. Il primo
  tentativo mise Bellocchio a (17,21) invece che a (11,14).
- **`TryGetObjectEventIdByLocalIdAndMap` ritorna TRUE quando l'oggetto NON c'è**
  (`src/event_object_movement.c:1571-1575`). Si usa
  `GetObjectEventIdByLocalIdAndMap` e si confronta con `OBJECT_EVENTS_COUNT`,
  come `TurnToward` (`src/rocket_infiltrators.c:181-182`).
- **Variabili speciali**: `VAR_0x8004-7` non sopravvivono da uno special
  all'altro. La scena usa `VAR_TEMP_1..6` (intestazione di
  `rocket_infiltrators.inc`).
- **Caselle di Bellocchio e Abra** (richiesta dell'utente, 10/12: sempre, in
  posti congrui): visita in ampiezza dal giocatore sullo schermo (`CanStep`:
  muri, bordi bloccati da un lato come le staccionate, livello). Mai oltre una
  staccionata, su ponti o caselle 0/15; sopra il riquadro del testo se si può,
  ai lati prima che dietro. Lo sprite prende il livello del giocatore
  (`TurnToward`): i template dicono 0.
- **Allenatori che vagano**: né la recluta né le quattro caselle attorno devono
  stare nella vista di un allenatore della mappa. Sul Percorso 15 un'allenatrice
  sfidava il giocatore subito dopo la scena.
- **Oggetti attivi**: durante la scena Bellocchio e l'Abra occupano due dei 16
  slot. Di notte con gli OWE il massimo misurato è 10 più 2 sul Percorso 15
  (fase 5): contare a ogni nuova recluta.
- **`OnTransition`**: la macro va prima di ogni `goto` o `call` che può
  terminare lo script. Su Aranciopoli c'è una scena di Suicune prima e i flag
  temporanei non arrivavano; sul Percorso 25 un `goto_if_eq` segue
  `SetTimeBasedEncounters`.
- **Premi e randomizzatore**: `giveitem` cambia la Pepita con il randomizzatore
  degli oggetti (mappa + `LastTalked`). Lo spazio si controlla sull'oggetto vero
  (`GetPrizeGivenItem`, special `CheckPrizeSpace`, come il censimento) e il flag
  si accende solo se `giveitem` riesce (review della #161: premio perso).
  `IsPrizeOwed` guarda lo spazio, o Bellocchio tornava a ogni ingresso (#147).
- **Soglie in due posti**: `sTiers` (`src/rocket_infiltrators.c:195-199`) e
  `RocketInfiltrator_EventScript_TryPrize5/10/15`
  (`data/scripts/rocket_infiltrators.inc:122-181`) vanno cambiati insieme. Un
  blocco che non entra non ferma gli altri: `VAR_TEMP_6` lo segnala.
- **Completata non vuol dire pagata**: dopo la quindicesima il premio dei 15 può
  essere ancora arretrato. `GetRocketProgress` controlla REWARD prima di
  COMPLETED (`src/data/quests.h:1453-1460`).
- **Assert TcloneR**: `CanCatchTrainerMon` le esclude
  (`src/battle_util.c:11001-11002`). `src/tcloner.c:50-51` vuole che i 661-675
  restino gli **ultimi** allenatori: uno aggiunto dopo sarebbe catturabile e
  mai contato.
- **Banner del libro**: `questadded QUEST_ROCKET_INFILTRATORS` subito dopo il
  `setflag` della missione (Lavandonia), nel ramo che gira una volta sola.
  Mancava fino alla fase 8 (`quest_book.md`).
- **Merge con PokeRide** (10/12): i due piani avevano preso lo **stesso flag
  0x4CF** e gli id grafici 548-550. PokeRide è entrato prima: i flag Rocket sono
  passati a 0x4D0-0x4D3 (nessuna release aveva l'uno o l'altro) e Bellocchio
  resta 550, senza più buchi. Un piano che prende flag o id "liberi" li ricontrolla
  su `master` prima della chiusura. `GetObjectEventGraphicsInfo` ripiega sul
  Ninja Boy anche per una voce NULL (`src/event_object_movement.c:3551`): un
  salvataggio vecchio tiene i template della mappa con gli id dinamici della sua
  versione (`OBJ_EVENT_GFX_VARS` si sposta a ogni sprite aggiunto).
- **Libro: `{STR_VAR_2}` è la mappa** (`PrintFooter` la sovrascrive dopo
  `bufferText`): il testo "in corso" usa solo `STR_VAR_1` (agenti presi in tutto)
  e `STR_VAR_3` (i tuoi). Il primo tentativo mostrava "Looker: Lavender Town".
- **Prove**: "Warp to map warp" non funziona su una mappa senza `warp_events`
  (il Percorso 11 ne ha zero). Un teletrasporto durante uno script fa scattare
  l'assert di `script.c:87`: solo con `!ScriptContext_IsEnabled()`
  (`docs/claude/emulator.md`).
