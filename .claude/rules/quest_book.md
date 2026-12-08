---
paths:
  - "src/quest_book.c"
  - "include/quest_book.h"
  - "src/quest_log.c"
  - "include/quest_log.h"
  - "src/data/quests.h"
  - "include/constants/quests.h"
  - "graphics/quest_book/**"
  - "src/side_quests.c"
  - "src/side_quest_marks.c"
  - "include/side_quests.h"
---

# Quest book (piano in `docs/plans/quest-log.md`)

Missioni secondarie: `docs/plans/side-quests.md`. Per i giocatori: `docs/plus/FAQ.md`
(chi, dove, premi a mano: allinearla a ogni cambio di premi).

## Missioni secondarie: fondamenta (`src/side_quests.c`)

- **Ogni cattura passa da `SideQuests_OnCatch`** (lotta: `Cmd_givecaughtmon`
  se non `MON_CANT_GIVE`; lancio: `GiveCaughtMon`), mai a vuoto.
- **Unown: la specie vince sulla personality** (da un OWE la forma è la
  specie): leggere sempre con `SideQuests_GetUnownLetter`.
- `firstTurn` = `battleTurnCounter == 0`; `unnoticed` = `!IsOWEAwareOfPlayer`
  all'impatto; `distance` in caselle.
- Var `VAR_SQ_<MISSIONE>`; flag 0x498-0x4CE (liberi 0x4CF-0x4FF, `save.md`).
  Sette var sono `VAR_GIFT_UNUSED_1..7`: Mystery Gift le azzera (`#error`).

### A, Maestro del lancio (fase 2)

- Layout di ogni var in `constants/side_quests.h`. Conta da accettata.
  "Non notato" (D2): `unnoticed`;
  a OVERWORLD CATCH **spenta** lotta al primo turno con Poké/Great/Ultra, mai il
  TcloneR. "Da 5 caselle": `distance` del Pokémon **colpito**.
- `sThrowMasterTasks` e `quests.h` **allineate a mano**; `giveitem` passa dal
  randomizer (l'amuleto no).
- **Critica** (D3): `CriticalCapture` pubblica (la chiama `RollShakes`), tira
  solo con `ITEM_CATCHING_CHARM`; Master/**EASY CATCH** escono prima.

### B, C, J (fase 3)

- **B**: `SideQuests_OnWildBattleStart` in `StartWildBattleWithOWE`. **"Non
  notato" si legge a inizio contatto** (`SideQuests_NoteWildContact`). Non
  contano l'OWE che urta il giocatore né il Pokémon mandato.
- **C**: amicizia 200: **un livello non basta per Espeon** (220).
- **J**: **PLAYER IVs ≠ 0 riletto a ogni dialogo** (rifiuta; libro `??????`).
  `MULTI_STATS_HNS` è nell'ordine di `STAT_*`; `hypertrain` vuole un letterale.

### D, Starter di Oak (fase 4)

- `call` in testa a `PalletTown_Lab_EventScript_Oak`; la prima storia
  raccontata mostra il libro. Soglie 3/5/7 = `Oak_GetChallengesWon`.
- **`special Oak_GiveStarter` DOPO i `msgbox`** (riscrivono `VAR_RESULT`).
  OT "OAK", ID 15196; squadra piena = PC; PC pieno = `OakStarterNoRoom`.

### F, G e il venditore di Tappi (fase 5)

- **F**: `call` in testa a `NewBarkTown_Lab_EventScript_Elm`, **prima** dei rami
  di storia; aperta da `FLAG_SYS_POKEDEX_GET` e `VAR_NEWBARKTOWN_LABSTATE` ≥ 6.
  `sJohtoDexSteps` e `sJohtoDexBookSteps` **allineate a mano**.
- **G**: `sTypeCollectorTypes` (ordine = `quests.h`); conteggi in cache per frame.
- **Tappi**: montanaro a Via Vittoria 1F; quelli di `giveitem` passano dal
  randomizer, quelli comprati no.

### E, Ball di Kurt e H, Rapporto Unown (fase 6)

- **E**: `call` in testa a `AzaleaTown_KurtsHouse_EventScript_Kurt`; aperta da
  `VAR_AZALEA_TOWN_STATE` ≥ 3. Ball contate **dall'accettazione**
  (`KurtBalls_OnCatch`), premio N a N Ball; `sKurtBallPrizes`, `sKurtBalls` e
  `quests.h` allineate a mano. La Poké Ball non conta.
- **H**: conto = `SideQuests_CountUnownLetters` (retroattivo). Passo finale:
  il Tappo si segna appena dato; **niente `checkitemspace`** (non vede il
  randomizzato né due oggetti per tasca).
- `giveitem` sovrascrive `gStringVar1` e 0x8006/0x8007: richiamare lo special.

### I, Egg Survey e M, Safari Challenge (fase 7)

- **I**: uova contate da noi (`SideQuests_OnEggHatched`); `sEggSurveyPrizes` = `quests.h`.
- **M**: l'area è la **mappa** del giocatore (`sSafariTargets`; Absol della
  boscaglia non conta).

### L, Censimento DexNav (fase 8)

- **Al** (`NewBarkTown_hns`, vaga, `FLAG_TEMP_2`).
- **Specie da `gWildMonHeaders`** (`sCensusMaps`, erba+acqua, tutte le fasce),
  mai a mano; randomizer: MAP BASED = per slot, senza `CENSUS_STATE_RANDOM`.
- Ritiro tutto o niente: `DoesBagTakeAll` sugli id **già randomizzati**.
- **Chiamata solo da cattura nuova** (`newDexEntry`, una specie in var: due
  catture senza passi perdono la prima chiamata, non il premio); `*dest = EOS`
  prima di comporre. Evoluzioni e scambi non chiamano.
- Visibilità di Al: flag e stato del lab letti nello script, **non** lo
  special (18 percorsi a ogni ingresso, sporca le var).
- Le chiamate di L e K **aspettano la fine di Safari e Gara**: il `return`
  salterebbe il contatore dei passi o il timer.

### K, The strongest of all (fase 9)

- Cody (Cherrygrove, `FLAG_TEMP_1` senza Pokégear) e Cara (Vermilion):
  **stesso script**. Premio ritirato = `FLAG_SQ_ACE_PRIZE_START` + indice.
- **Tabella generata** (`tools/gen_ace_trainer_routes.py`, `--check` in CI);
  ordine 26, 27, 30-47, poi Kanto (**Percorso 30 = indice 2**) =
  `sAcePrizes` = `sAceSubquests`, **a mano**. Battuto =
  `HasTrainerBeenFought` (retroattivo).
- Aggancio in `SetBattledTrainersFlags` **dopo** i `FlagSet`; `VAR_SQ_ACE_CALL`
  = 2 slot da 6 bit (indice + 1) **accodati**: un allenatore può attaccare
  prima del passo della chiamata. Caps in `VAR_0x8008`, premio segnato prima.
- Vermilion nei testi solo con `FLAG_VISITED_VERMILION_CITY` (chiamata,
  Pokégear via `STR_VAR_3`, passo `REWARD_KANTO`).

### N, Alpha Hunter (piano `overworld-catch`, fase 14)

- Campeggiatore a Violapoli (13,48). `VAR_SQ_ALPHA_HUNT` (0x40B4, ex SS
  Tidal): conta **ogni** alfa catturato (`SideQuestCatch.alpha`, lotta e
  lancio), anche prima di incontrarlo; `sAlphaHuntPrizes` = `quests.h` a mano.

### Punti esclamativi (fase 11, `src/side_quest_marks.c`)

- Rosso = da accettare, blu = premio (piano §5.7). Tabella NPC (mappa,
  `localId`) → `GetMark_*` sullo **stesso `*_GetState` dello script**: una
  missione nuova con un NPC è una riga lì.
- Stato riletto **solo** da `ResumeMap` (mappa nuova, ritorno da lotta o
  menu), fine di uno script (`ScriptContext_RunScript`: uno script di un
  frame `ScriptContext_IsEnabled` non lo vede), cattura, schiusa. Mai a ogni
  frame né su un frame lento: G e L costano. Niente creazione in dissolvenza.
- `CreateSpriteAtEnd` (dopo l'NPC, se no un frame indietro). Oltre un
  confine di mappa il fumetto sparisce.
- Fumetto dei trainer, rosso/blu (utente). Palette `0x5E51` come quelle
  degli NPC (tinta di notte); senza sprite o palette niente segno, no assert.

`quest_book.c` (port di PSF) legge da `quest_log.c`. Ricetta: `add-quest`.

## Comandi e stato

- **"NEW"** rosso finché il cursore non è passato sulla missione **al suo
  livello attuale** (2 bit: `seen` + `seenHigh`, `SAVE_VERSION 13`);
  `QuestLog_SyncSeen` all'apertura abbassa il salvato quando il livello scende.
- **Stato in cache** (`RebuildListOn`): va riletto se il libro lo cambia.
- Entrate: icona Missioni della striscia (`strip_menu.md`); `questlog
  QUEST_LOG_OPEN` da script, seguito da `waitstate` (chiede `SCREFF_HARDWARE`).
- `QUEST_BOOK_TEST_QUESTS`: a 0 prima del commit.

## Testi

- `done` = testo della missione completata (lo step lì è spesso lo 0);
  sottomissione non fatta = `??????`. `{STR_VAR_2}` = mappa dello step,
  `{STR_VAR_1}`/`{STR_VAR_3}` da `bufferText`. `map` NULL: niente "Location".
- **Nomi di missione: non oltre ~20 caratteri** (a fianco il glifo A e
  "NEW"; l'etichetta di stato parte a x=200). **Footer: massimo due righe**
  (~38 caratteri; la terza esce dal riquadro).
- `REWARD` con `desc` NULL: "Your reward is waiting. Return to {mappa}!".
- **Kanto** si sblocca con `FLAG_IS_CHAMPION`. TcloneR: 12 sottomissioni = `sRewards`.

## Immagini e grafica

- Immagini in due slot; **la stessa non si ricrea** (`DestroySpriteAndFreeResources`
  libera foglio e palette condivisi); `ShowPicture` distrugge prima il vecchio.
- Palette (indici contati sul `.png`): 1 e 6 = riquadro dell'immagine (**solo
  lì**), 2 carta, 3 righe, 4/5 cornice, 7/8 margine, 9-12 pannello blu;
  `menu_dark.pal` ridefinisce 1-12. Senza immagine 1 e 6 vanno al colore 10.
- **Testo scuro**: pal 15 è `sDarkTextPalette`; il testo chiaro sta sulla entry
  10, **non** sulla 2 (glifi A e R). Intestazione e lista: `GetHeaderColors()`.
- Righe: buffer da 48 byte, `StringAppendN`.

## mGBA

SB1: `flags` +6540, `vars` +6844. Il libro legge lo stato all'apertura.
