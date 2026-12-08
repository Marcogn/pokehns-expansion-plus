# Piano: messaggi di lotta unificati e più rapidi

**Stato (08/12): chiuso e unito in `master` (#119). Fasi 1-4 più le
correzioni della review di chiusura (#121, §5.4); dopo, issue #123 e #124
(§5.5). Issue #109.**

## 1. Cosa si fa

- **Un solo messaggio per tutte le statistiche cambiate insieme** sullo stesso
  Pokémon: "Wobbuffet's Attack and Speed rose!" invece di due righe; con le
  cinque statistiche principali "…'s all stats rose!". Vale per mosse
  (Dragon Dance, Shell Smash, Coil, Tickle…), abilità (Intimidate in doppia:
  un messaggio per bersaglio), oggetti e il boost dei totem, quindi anche
  per gli **alfa** (oggi cinque righe a inizio lotta). Le mosse a una sola
  statistica non cambiano.
- **FAST WEATHER**: opzione che toglie il messaggio e l'animazione del meteo
  che continua a ogni turno ("The sunlight is strong."). Restano inizio e fine
  del meteo, i danni di tempesta/grandine e le abilità legate al meteo.

Sorgente: Soulgold (`Eemeliri/soulgold`, specchio `Marcogn/soulgold`).

## 2. Decisioni prese (utente, 07/12)

| # | Decisione |
| --- | --- |
| D1 | Messaggio unico **sempre attivo**, come SG: nessuna opzione, nessun bit di salvataggio. |
| D2 | **Nessun colore** sui nomi delle statistiche (SG `90c7146e9` li colora con 10+ entry della palette del testo: non si porta). Testo normale. |
| D3 | Si porta anche **FAST WEATHER** da SG, come opzione. Polarità di CLAUDE.md §4: 0 = OFF = messaggi come oggi, OFF prima di ON nella lista. |
| D4 | **Fast megas** di SG non si porta (l'utente non l'ha scelto). |

## 3. Fatti verificati

### 3.1 Cosa ha già Hasep (non rifarlo)

- **FAST BATTLES** (`challengeSettings.fastBattle`, `include/global.h:266`):
  salta le pause di `waitmessage` e `pause`
  (`src/battle_script_commands.c:2181`, `:4959`). Polarità: **0 = "ON" = pause
  saltate** (`sChoices_OnOff` ha "ON" per primo, `src/option_menu.c:233`):
  sembra invertito leggendo solo `Cmd_waitmessage`, non lo è.
- **FAST INTRO** (`challengeSettings.fastIntro`), **BATTLE SPEED** 1×–3×
  (port SG, report §1), messaggio unico dell'Exp. Share
  (`STRINGID_TEAMGAINEDEXP`, `src/battle_message.c:807`).
- Animazione unica per più statistiche (`STAT_ANIM_MULTIPLE_*`): c'è già, il
  port tocca solo i messaggi.
- `grep beginstatbuffbatch` in Hasep: vuoto. `B_BUFF_*`: ultimo è
  `B_BUFF_MON_NICK_WITH_PREFIX_LOWER` = 11 (`include/battle_message.h:103`),
  il 12 è libero.
- `ChangeStatBuffs` ha **la stessa firma** nei due repo
  (`src/battle_script_commands.c:345` in Hasep, `:371` in SG).
- Script: Hasep ha 167 `statbuffchange` in `data/battle_scripts_1.s`, SG 236
  (SG ha abilità sue). `BattleScript_TotemVar` a `data/battle_scripts_1.s:7442`.
- Meteo che continua: `BattleScriptExecute(BattleScript_WeatherContinues)` a
  `src/battle_util.c:270`; lo script è a `data/battle_scripts_1.s:4447`.
- Opzioni: `ExtraOptions` (`include/global.h:368`) ha `arceusFormulas` e **7
  bit liberi già azzerati dal passo 15**: FAST WEATHER va lì, niente passo
  nuovo. Modello da copiare: ARCEUS FORMULAS in `src/option_menu.c`
  (`:823`, `:1431`, `:1554`), scheda BATTLE.

### 3.2 Il batch di Soulgold (letto su `Marcogn/soulgold` @ `310bf6a96`)

Introdotto da `67d1ff1067` (24/05/2026, 26 file, +710/−344, test inclusi);
ritoccato da `c51942e23`, `a2adca71b`, `5684182f9`, `0198f6149` (questi ultimi
legati anche ad abilità di SG: leggerli e prendere solo ciò che tocca il batch).

- **Macro** (`asm/macros/battle_script.inc:1224`): `beginstatbuffbatch` =
  `callnative BS_BeginStatBuffBatch`; `flushstatbuffbatch` =
  `call BattleScript_FlushStatBuffBatch`. 53 `beginstatbuffbatch` e 54 flush
  in `data/battle_scripts_1.s`.
- **Stato** (`src/battle_script_commands.c:2377-2401`): `sStatBuffTextBatch`,
  16 "bucket" (`struct StatBuffTextBucket`: battler, maschera delle
  statistiche, su/giù, stringa del modificatore). In SG è `static` **senza
  `EWRAM_DATA`**, quindi in IWRAM: in Hasep va in EWRAM.
- **Si azzera solo in `BeginStatBuffBatch`** (`:2489`). Uno script che salta il
  flush lascia `active` a TRUE per la lotta dopo: va azzerato anche
  all'inizio della lotta.
- Registrazione: `RecordStatBuffBatchChange` (`:2493`) chiamata dal comando di
  cambio statistica; `suppressReactiveStatRaises` (`:2500`).
- Flush forzati: `SetBattlescriptCurrInstrWithStatBuffBatchFlush` (`:2550`,
  prima di Mist, Clear Amulet, Flower Veil, Mirror Armor, abilità che impediscono
  il calo), `ShouldForceStatBuffBatchFlushAfterChange` (`:2451`),
  `ShouldSplitStatBuffBatchForDefiantCompetitive` (`:2444`: Defiant e
  Competitive devono ancora scattare dopo un calo).
- Stampa: `BS_BeginStatBuffBatch` (`:12598`), `PrintStatBuffBatch`,
  `BS_PrintStatBuffBatch`, `BS_PrintStatBuffBatchKeepActive` (`:12606-12670`).
- Testo (`src/battle_message.c`): `B_BUFF_STAT_LIST`,
  `PREPARE_STAT_LIST_BUFFER`, `AppendBattleStatList` (`:3655`); ordine
  Atk, Def, SpAtk, SpDef, Speed, accuracy, evasiveness; caso "all stats" solo
  per le cinque principali. **Prendere la versione di `67d1ff1067`, senza i
  colori** (D2: SG ha aggiunto `AppendBattleStatName` e i colori con
  `90c7146e9`).
- `src/battle_tv.c`: `GetStatBuffTextMask` / `AddMovePointsForStatMask`, senza
  i quali la TV legge male il buffer nuovo.
- Fast weather in SG: `BattleScript_FastWeatherContinues` (solo
  `setbyte gBattleCommunication, 0` + `call BattleScript_ActivateWeatherAbilities`)
  scelto in `src/battle_util.c:439` con `gSaveBlock2Ptr->optionsFastWeather`.
  In Hasep il campo è un altro (D3, `ExtraOptions`).

### 3.3 Upstream

- pokeemerald-expansion **non** ha un messaggio unico: la PR #9730 "Stat
  Change Refactor" (merge 05/05/2026 su `upcoming`, changelog 1.16.0) riscrive
  la logica dei cambi di statistica (code `statStageQueue`, file
  `battle_stat_change.c`, 99% degli script sostituiti da pochi generali) ma la
  descrizione non parla di messaggi.
  [PR #9730](https://github.com/rh-hideout/pokeemerald-expansion/pull/9730),
  [changelog 1.16.0](https://rh-hideout.github.io/pokeemerald-expansion/changelogs/1.16.x/1.16.0.html).
- **Rischio**: quando HnS passerà a expansion 1.16+, `/upstream-sync` troverà
  conflitti grossi proprio su questo port. Hasep (e HnS) oggi sono su 1.15.2.
  Il port va tenuto il più possibile in funzioni nuove e in poche righe
  dentro le funzioni esistenti, con commenti che dicono da dove viene.

### 3.4 Test

SG ha aggiornato i suoi test (`test/battle/battle_message.c`, `shell_smash.c`,
`dragon_dance.c`, `keen_eye.c`…), ma in Hasep `make check` è rotto
(CLAUDE.md §8, `test-suite.md`): la verifica è in emulatore. I test di SG
restano utili come **elenco dei casi** da provare.

## 4. Spazio misurato (07/12, `master` @ `1f40fa2e`)

- ROM: **31.968.116 di 33.554.432 byte (95,27%)**, 1.586.316 liberi (metodo di
  `build.yml`). Il port aggiunge qualche KB di codice e script: nessun rischio.
- Salvataggio: D1 non tocca il save; FAST WEATHER usa 1 dei 7 bit liberi di
  `ExtraOptions` (nessuna migrazione).
- RAM: il batch è ~16 × 12-24 byte, in EWRAM.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Motore e testo del batch**: stato in EWRAM (azzerato anche a inizio lotta), registrazione e flush, i due `BS_*`, `B_BUFF_STAT_LIST` = 12, `AppendBattleStatList` senza colori, `battle_tv.c`, macro e `BattleScript_FlushStatBuffBatch(KeepActive)`. Batch applicato **solo** a `BattleScript_TotemVar` (alfa) e agli script generici delle mosse a più statistiche (Dragon Dance, Shell Smash, Coil, Quiver Dance) | **Opus 5.5** | `make hns` verde; in mGBA: un alfa a inizio lotta mostra **un** messaggio ("all stats"), Dragon Dance uno, Swords Dance invariato; screenshot del messaggio più lungo (4 statistiche, soprannome di 10 caratteri, "The opposing") che sta nel riquadro. Batch non attivo all'inizio della lotta dopo (watch in GDB). Non serve il `.srm` (Pokémon da debug) |
| 2 | **Gli altri punti di SG**: diff script per script dei 53 punti di SG contro Hasep (solo quelli di motore comune, non le abilità di SG), flush forzati (Mist, Clear Amulet, Flower Veil, Mirror Armor, abilità no-loss), split per Defiant/Competitive, Intimidate, oggetti (Weakness Policy, Room Service, seed di terreno…) | **Opus 5.5** | `make hns` verde; in mGBA, in doppia: Intimidate un messaggio per bersaglio; Defiant e Competitive scattano dopo Intimidate; Mist e Clear Amulet bloccano col loro messaggio; Tickle/Memento (cali) un messaggio. Elenco dei punti portati e scartati scritto nella sezione della fase. Non serve il `.srm` |
| 3 | **FAST WEATHER**: bit in `ExtraOptions`, voce nella scheda BATTLE sul modello di ARCEUS FORMULAS (OFF prima), script e scelta in `battle_util.c:270`; titolo/`oak_speech_hns.c` e `NewGameInitData` se le altre voci di quella scheda ci passano | **Sonnet 5.5** | `make hns` verde; `.srm` dell'utente: il bit legge 0 e il meteo si comporta come oggi; con ON, sole per 5 turni senza il messaggio di ogni turno ma con quello di fine; tempesta di sabbia che fa ancora danni. Screenshot della voce in tema chiaro e scuro. **Serve il `.srm`** |
| 4 | **Documenti e chiusura** (CLAUDE.md §10): regola nuova `.claude/rules/battle_messages.md` (trappole del batch), CHANGELOG, report SG (da §5 "valutati" a portato; `90c7146e9` e Fast megas fra i non portati con motivo), `PORTED` di `upstream_status.py`, issue #109; `/pr-review` sull'intero diff di `plan/battle-messages` → `master`, ROM del branch provata e consegnata, merge con merge commit | **Opus 5.5** | CI verde, punti aperti chiusi o motivati, un `.sav` dell'utente carica e una lotta con alfa + Intimidate + meteo gira da capo a fine. **Serve il `.srm`** |

### 5.1 Fase 1, com'è stata fatta (07/12)

- **Motore** in `src/battle_script_commands.c`, copiato da SG `67d1ff1067`
  in funzioni nuove sopra `Cmd_waitmessage` (bucket, `RecordStatBuffBatchChange`,
  split e flush forzato per Defiant/Competitive) e in fondo ai callnative
  (`BS_BeginStatBuffBatch`, `PrintStatBuffBatch`, `BS_PrintStatBuffBatch(KeepActive)`).
  Nelle funzioni esistenti solo tre righe in `ChangeStatBuffs` e il ramo
  `forceFlush` in `Cmd_statbuffchange`. Differenze da SG:
  - stato in **EWRAM** (`sStatBuffTextBatch` a `0x0200084c`, `b`);
  - **`ResetStatBuffBatch()`** in `BattleStartClearSetData` (`battle_main.c`);
  - `ShouldDefiantCompetitiveActivate` qui vuole anche l'abilità (firma
    diversa, CLAUDE.md §6);
  - niente `GetBattlerForConcurrentStatAnimMessage` (in SG stampa mentre
    l'animazione gira, feature che Hasep non ha): il flush aspetta
    `gBattleControllerExecFlags == 0` come `printfromtable`;
  - bucket esauriti (16): niente `assertf`, il cambio non viene stampato
    (schermata blu in `make hns`, CLAUDE.md §6).
- **Testo** (`battle_message.c`): `B_BUFF_STAT_LIST` = 12,
  `PREPARE_STAT_LIST_BUFFER`, `AppendBattleStatList` senza colori (D2).
  **Trappola trovata in emulatore** (il codice di SG ha la stessa conversione, non provato lì): la copia di un
  segnaposto in `BattleStringExpandPlaceholders` trasforma ogni spazio in
  `CHAR_NBSP` (0x39, `'~'` nel charmap), quindi la lista era **una parola
  sola** e `BreakStringAutomatic` non poteva spezzarla: con 4 statistiche la
  seconda riga usciva dal riquadro (tagliata a "evasiven"). Ora i nomi hanno
  NBSP al loro interno ("SP. ATK" resta unito) e i separatori ", " / " and "
  restano spazi veri: la copia non converte se `B_TXT_BUFF1` è una stat list.
- `battle_tv.c`: hunk di SG applicato così com'era (`GetStatBuffTextMask`,
  `AddMovePointsForStatMask`); il codice di partenza era identico.
- Macro `beginstatbuffbatch` / `flushstatbuffbatch`, `cMSG_DISPLAY`,
  script `BattleScript_FlushStatBuffBatch(KeepActive)` in testa a
  `data/battle_scripts_1.s`.
- **Script col batch**: Dragon Dance, Shell Smash (due batch: cali, poi
  aumenti, come SG), Coil, Quiver Dance, `BattleScript_TotemVar` **e**
  `BattleScript_TotemFlaredToLife` (SG `a2adca71b`). Il secondo serve agli
  alfa: con il bit 0x80 `BS_GetTotemBoost` salta lì e quello finisce con
  `end2`, quindi il flush di `TotemVar` non verrebbe mai raggiunto.
- ROM: 31.970.228 byte (95,28%), +2.112 rispetto al §4.

**Verifica** (mGBA + GDB, nuova partita, niente `.srm`). ROM strumentata
usa e getta: squadra di debug con Dragon Dance / Swords Dance / Shell Smash
/ Quiver Dance a Lv 5 (a Lv 100 il Pokémon disobbedisce e dorme) e
avversario con soprannome "MMMMMMMMMM" e coda totem +2 a DEF, SP. DEF,
precisione, elusione. Stringhe lette con un breakpoint su
`BattlePutTextOnWindow` che scarica `gDisplayedStringBattle`:

- totem (4 statistiche, "The opposing", 10 caratteri larghi): **un**
  messaggio, `The opposing MMMMMMMMMM's DEFENSE,\nSP. DEF, accuracy and
  evasiveness\lsharply rose!`; testo in x 16-202 su riquadro interno 8-231
  (bordo 232). Senza la correzione degli spazi: riga tagliata al bordo;
- Dragon Dance `Buffie's ATTACK and SPEED rose!`; Swords Dance invariato
  `Buffie's ATTACK sharply rose!`; Shell Smash `DEFENSE and SP. DEF fell!` +
  `ATTACK, SP. ATK and\nSPEED sharply rose!`; Quiver Dance
  `SP. ATK, SP. DEF\nand SPEED rose!`. Coil non provata (stesso schema);
- **alfa vero** (stessa ROM: la strumentazione tocca solo la lotta di
  debug; Force Alpha del debug, Route 29): `The wild PIDGEY's aura flared to life!` e poi **un**
  messaggio `The wild PIDGEY's all stats rose!` (prima cinque);
- **reset**: `active` scritto a 1 via GDB durante una lotta, resta 1 dopo la
  fine e sul campo; alla lotta dopo il breakpoint su `ResetStatBuffBatch`
  lo legge 1 e lo azzera, e il messaggio del totem esce regolare.

Con FAST BATTLES di default (0 = pause saltate) i messaggi passano veloci:
gli screenshot li perdono, il log di GDB no.

**Handoff per la fase 2 (Opus 5.5)**

- Il motore c'è tutto, **tranne** `SetBattlescriptCurrInstrWithStatBuffBatchFlush`
  (SG `:2550`) e i sei punti di `ChangeStatBuffs` che la usano (Mist, Clear
  Amulet, abilità no-loss, Flower Veil, `AbilityNoSpecificStatLoss`, Mirror
  Armor): sono della fase 2. `HasPendingStatBuffBatch` va aggiunta con lei.
- Split e flush forzato per Defiant/Competitive sono già nel codice ma non
  ancora provati: nessuno script della fase 1 abbassa le statistiche di un
  avversario.
- Ricetta di prova pronta: `src/data/debug_trainers.party` (mosse e livello
  del giocatore, soprannome dell'avversario) + in `DebugAction_Party_BattleSingle`
  una coda `gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT]` prima di
  `BattleSetup_StartTrainerBattle_Debug` (attenzione: lo stesso blocco di
  tre righe c'è anche in `DebugAction_Trainers_TryBattle`). Per la doppia
  serve `Battle Type: Doubles` sul trainer AI. Breakpoint di log: sopra.
  Per chiudere una lotta da GDB: `gBattleOutcome` = 1.
- Un altro segnaposto con una lista (se la fase 2 ne aggiunge) ha lo stesso
  problema degli NBSP: guarda `keepSpaces` in `BattleStringExpandPlaceholders`.
- Il totem gioca ancora un'animazione per statistica (lo script chiama
  `statbuffchange` senza la maschera `stats`), poi il messaggio unico: come
  SG. Si può unificare passando la maschera, se l'utente lo vuole.
- "all stats" dà "The wild PIDGEY's all stats rose!", formula di SG e del §1.

### 5.2 Fase 2, com'è stata fatta (07/12)

- **Script**: il diff di `data/battle_scripts_1.s` di SG `67d1ff1067` applicato
  con `patch` hunk per hunk: 36 hunk su 43 entrano con **fuzz 0** (contesto
  identico in Hasep). Esclusi: la testa e Shell Smash, Coil, Quiver Dance,
  Dragon Dance (già nella fase 1), Unleashed Shell Smash e Fill Void
  (abilità di SG). Tolto a mano l'hunk di **Spicy Extract**: due `jumpifbyte`
  che non c'entrano col batch (correzione di SG, fuori perimetro).
- Punti portati (oltre alla fase 1): Tera Blast Stellar (`LowerAtkSpAtk`),
  Fillet Away, Octolock (fine turno, con i suoi rami "won't go lower"),
  Decorate, Coaching, V-create, Parting Shot, Magnetic Flux, Gear Up,
  Rototiller, Venom Drench, Noble Roar, Growth, Shift Gear, Victory Dance,
  Hone Claws / Work Up (`AttackAccUp`, `AttackSpAttackUp`), Geomancy, Curse
  (calo e aumenti separati, come SG), Stockpile e la sua fine, Memento,
  Tickle, Cosmic Power, Bulk Up, Calm Mind, `AllStatsUp` (Ancient Power…),
  `AtkDefDown` (Superpower), `DefSpDefDown` (Close Combat, con i rami "won't
  go lower"), Commander, Battle Bond, Extreme Evoboost, **Opportunist** (da
  SG `0198f6149`, solo il batch: il salvataggio di attaccante/bersaglio serve
  alla sua Tether, qui `copyfoesstatincrease` non li tocca).
- **Scartati**: le abilità di SG (`c51942e23` Infernal, `5684182f9` Titan
  Grip, Glass Cannon, Rally, Twin Stars, Desperado, Bloodlust, Backdraft),
  Unleashed Shell Smash, Fill Void; Mirror Herb (SG non lo mette nel batch);
  **Weakness Policy**: stringa sua ("Using X, the Attack of Y rose"), che il
  flush perderebbe, e SG la lascia fuori; Room Service e i semi di terreno
  cambiano una sola statistica. **Intimidate** non entra nel batch neanche in
  SG: è già un messaggio per bersaglio. I `printfromtable` rimasti sono gli
  stessi 38 nei due repo (tolte le abilità di SG).
- **Flush forzato** (`SetBattlescriptCurrInstrWithStatBuffBatchFlush`,
  `HasPendingStatBuffBatch`) nei sei punti di `ChangeStatBuffs`: Mist, Clear
  Amulet, abilità no-loss, Flower Veil, abilità che proteggono una statistica
  (Big Pecks, Hyper Cutter, Keen Eye…), Mirror Armor. **Differenza da SG,
  trovata in emulatore**: il flush riscriveva `gBattleTextBuff1`, quindi
  Tickle contro Big Pecks dava "BIG PECKS prevents ATTACK loss!" (la stat
  protetta è DEFENSE); e Mirror Armor avrebbe riflesso lo `statChanger` del
  flush. Ora il flush passa da `BattleScript_FlushStatBuffBatchRestore`, che
  rimette buffer 1, `statChanger`, attaccante, bersaglio e chooser salvati
  (`BS_RestoreStatBuffBatchContext`).
- ROM 31.970.244 byte (95,28%), +16 sulla fase 1.

**Verifica** (mGBA + GDB, salvataggio dell'utente solo per arrivare in
overworld, lotte di debug in doppia a Lv 5). Log: breakpoint su
`BattlePutTextOnWindow` che scrive `gDisplayedStringBattle` e gli stadi dei
quattro combattenti (`gBattleMons` + 0x18). L'ultimo messaggio prima del menu
compare due o tre volte nel log: è la finestra ridisegnata, gli stadi lo
confermano (Competitive +2 una volta sola).

- Intimidate in doppia: un messaggio per bersaglio; Defiant (+2 ATK) e
  Competitive (+2 SP. ATK) scattano subito dopo;
- Tickle e Noble Roar contro Defiant, Tickle contro Competitive, Memento
  contro Defiant: split, "ATTACK fell!" → abilità → "DEFENSE fell!" →
  abilità, stadi coerenti a ogni riga (Defiant fino a +6, poi "won't go any
  higher");
- Tickle senza abilità reattive: **un** messaggio ("SMEARGLE's ATTACK and
  DEFENSE fell!", "The opposing CLEFAIRY's ATTACK\nand DEFENSE fell!");
- Mist: "GYARADOS is protected by the mist!", nessun calo; Clear Amulet: il
  suo messaggio, nessun calo;
- **caso che fallisce senza la correzione**: ROM uguale col ripristino
  svuotato → "PIDOVE's BIG PECKS prevents ATTACK loss!"; con la correzione
  "…prevents DEFENSE loss!", dopo "PIDOVE's ATTACK fell!".

Non provati in emulatore: Mirror Armor con un batch già pieno (serve un calo
su due bersagli diversi nello stesso batch), Flower Veil, Octolock a fine
turno; tutti passano dallo stesso codice di Big Pecks o sono hunk di SG a
fuzz 0.

Il bersaglio della mossa in doppia, nella lotta di debug, è scelto dal gioco
(Gyarados colpisce l'avversario a sinistra): per cambiare bersaglio si
cambia l'ordine della squadra avversaria in `debug_trainers.party`.

**Handoff per la fase 3 (Sonnet 5.5)**

- FAST WEATHER non tocca il batch: `BattleScript_WeatherContinues` stampa con
  `printfromtable`/`printstring`, nessuna statistica.
- Il cancello della fase 3 vuole il `.srm`: quello di PLUS.11 dell'utente
  (`Pok_mon_Heart_and_Soul_v2.0.6.plus.11.sav`) carica con Continue su
  questa ROM (Percorso con erba, 6 medaglie). Ricetta del log e dei tasti
  sopra; lo stub GDB di mGBA **non accetta una seconda connessione** dopo
  aver interrotto la prima: un solo `gdb -batch` con `continue` per tutta
  la prova, e ciò che serve leggere lo scrive il breakpoint.
- Per la fase 4 (regola nuova): le trappole del batch sono il flush che
  riscrive buffer e `statChanger` (sopra), i bucket a 16 senza `assertf`, il
  reset a inizio lotta, gli NBSP della lista.

### 5.3 Fase 3, com'è stata fatta (07/12)

Fatta su Opus 5.5 (assegnata a Sonnet 5.5; l'utente ha approvato il cambio).

- **Bit**: `ExtraOptions.fastWeather` (bit 1, SB3 +96), `unused` da 7 a 6.
  Nessun passo di migrazione: il passo 15 aveva già azzerato il byte.
  `save.md` e CLAUDE.md §4 dicono ora "6 bit liberi".
- **Script** `BattleScript_FastWeatherContinues` (copia di SG: solo
  `setbyte gBattleCommunication, 0` + `call BattleScript_ActivateWeatherAbilities`),
  subito dopo `BattleScript_WeatherContinues`; scelto in `EndOrContinueWeather`
  (`src/battle_util.c`) con `IsFastWeatherEnabled()` (`option_menu.c`, accanto a
  `AreArceusFormulasEnabled`). Inizio e fine del meteo, danni di sabbia/grandine
  e abilità del meteo passano da altri script: non toccati.
- **Menu**: voce `FAST WEATHER` in fondo alla scheda BATTLE, `sChoices_OffOn`
  (OFF prima, D3); letta e scritta in `Task_Save` / init come ARCEUS FORMULAS.
- **Titolo e nuova partita**: niente da fare. `NewGameInitData` salva e
  ripristina tutta la struct `ExtraOptions` (`new_game.c:243`), e
  `oak_speech_hns.c` non tocca `extraOptions`: la scelta fatta dal titolo
  sopravvive come quella di ARCEUS FORMULAS.
- ROM 31.970.484 byte (95,28%), +240 sulla fase 2.

**Verifica** (mGBA + GDB, `.sav` dell'utente di PLUS.11, **`saveVersion` 17**,
Continue sul percorso con erba, 6 medaglie). Log: breakpoint su
`EndOrContinueWeather` (stampa `gBattleWeather`) e su `BattlePutTextOnWindow`
(scarica `gDisplayedStringBattle`, decodificato col `charmap.txt`). Meteo
scritto da GDB al menu della lotta: `gBattleWeather` = 0x08 (sole) o 0x20
(sabbia), `gBattleStruct + 0xD0` (`weatherDuration`, u8) = 5 o 3; PS del
selvatico a 999 per non chiudere la lotta.

- **Polarità**: `ExtraOptions` letto in RAM dopo il caricamento =
  `0x00000000`; la voce mostra OFF;
- **OFF**, sole 5 turni (selvatico): 4 × "The sunlight is strong.", poi
  "The sunlight faded.": come prima;
- **ON** dal menu (parola in RAM `0x00000002`), sole 5 turni: nessun messaggio
  per 4 turni, "The sunlight faded." al quinto;
- **ON**, sabbia 3 turni: niente "The sandstorm rages.", ma ogni turno
  "VILEPLUME is buffeted by the sandstorm!" e lo stesso per il selvatico (PS
  di Vileplume da 116 a 22 sullo screenshot), poi "The sandstorm subsided.";
- **menu**: descrizione di ON su due righe, ultimo pixel del testo a x 212,
  bianco del riquadro fino a 225. Il salvataggio dell'utente ha già DARK UI
  su DARK e il menu Opzioni **resta chiaro in tutti e due i temi**
  (`dark_ui.md`, "Restano chiari"): uno screenshot vale per entrambi; la
  lotta (scura) non ha testo nuovo.

Seconda prova (richiesta dell'utente, stessa ROM e stesso `.sav`), con un
terzo breakpoint su `BtlController_EmitBattleAnimation` che registra l'id
dell'animazione (`r2`: sole 10, grandine 12, neve 36, nebbia 49; le mosse
passano da un'altra funzione e non compaiono). Grandine 0x40, neve 0x80,
nebbia 0x100:

- **OFF**, grandine 3 turni: a ogni turno "The hail is crashing down." +
  animazione 12, i due "buffeted by the hail", poi "The hail stopped.";
  nebbia: "The fog is deep…" + animazione 49;
- **ON**, grandine 3 turni: **nessuna animazione** e nessun messaggio del
  meteo, i due "buffeted by the hail" a ogni turno, "The hail stopped.";
  neve 3 turni: niente, poi "The snow stopped."; nebbia 2 turni: niente, poi
  "The fog lifted.".

Trappola della prova: i PS del selvatico scritti a 999 tornano al massimo
vero quando lui si cura (Leech Life), e il colpo dopo lo manda KO; per la
nebbia si è rifatta una lotta con una mossa senza danno.

**Handoff per la fase 4 (Opus 5.5)**

- CHANGELOG: la voce FAST WEATHER c'è già (PLUS.14, "Added"), accanto a
  quella del messaggio unico ("Changed"); la fase 4 la rilegge, non la riscrive.
- `make hns` vuole `UNUSED_ERROR=0` anche in locale in un container nuovo
  (come la CI, CLAUDE.md §8); toolchain e mGBA da installare con la riga di
  `emulator.md`.
- Il `.sav` di PLUS.11 dell'utente è a `saveVersion` 17 (la nota di
  `save.md` sul "`.sav` a versione 8" riguarda un file vecchio).
- Un salvataggio con ON per la prova finale: nel menu Opzioni, BATTLE,
  ultima voce (Su dalla prima).

### 5.4 Fase 4, com'è stata fatta (07/12)

- **Regola nuova** `.claude/rules/battle_messages.md` (4,7 KB): come si usa
  il batch in uno script nuovo, le trappole (reset a inizio lotta, totem che
  finisce con `end2`, NBSP della lista, flush forzato che ripristina,
  Defiant/Competitive, 16 bucket senza `assertf`, EWRAM), gli esclusi e
  FAST WEATHER. Indice in CLAUDE.md §7.
- **Report SG**: due righe nuove al §1 (batch, FAST WEATHER); dai "valutati"
  tolto il batch, aggiunti fra i non portati i nomi colorati (`90c7146e9`)
  e Fast megas, col motivo. `PORTED` di `upstream_status.py`: i file del
  batch e di FAST WEATHER, così il prossimo `/upstream-sync` li legge interi.
- CHANGELOG riletto: le due voci di PLUS.14 coprono quello che il giocatore
  vede; nessuna modifica.
- **Review dell'intero diff** `master..plan/battle-messages`: niente di
  bloccante. Controllo in più: analisi del flusso di `battle_scripts_1.s`
  (script usa e getta) da ogni `beginstatbuffbatch` (41) a ogni uscita
  (`end`, `end2`, `return` a vuoto, `moveend*`): **nessun ramo esce senza
  `flushstatbuffbatch`**; l'unico segnalato, `MoveEffectStockpileWoreOff`,
  è un falso positivo (`dostockpilestatchangeswearoff` chiama la label
  come sottoprogramma). In link il meteo segue l'opzione del GBA che
  esegue gli script; non provato.

**Verifica** (ROM del branch pulita, `make hns` con `UNUSED_ERROR=0`, `.sav`
di PLUS.11 dell'utente, Continue). Force Alpha dal debug, Percorso con erba:
alfa Flaaffy Lv 32 inseguito e toccato. GDB solo per i dati della prova: al
primo passaggio da `TryDoEventsBeforeFirstTurn` Intimidate (22) al
Vileplume del giocatore e Drizzle (2) all'alfa (`gBattleMons` + 32,
struct da 136 byte); log su `BattlePutTextOnWindow` (testo, stadi dei due,
`gBattleWeather`). Sequenza letta:

- "The wild FLAAFFY's aura flared to life!", poi **un** messaggio "The wild
  FLAAFFY's all stats rose!" (stadi 7,7,7,7,7);
- "DRIZZLE made it rain!", "VILEPLUME's INTIMIDATE cuts the wild FLAAFFY's
  ATTACK!" (Attacco da 7 a 6);
- "Rain continues to fall." a fine turno (FAST WEATHER OFF nel salvataggio),
  tre turni, KO dell'alfa, punti esperienza, ritorno al campo senza blocchi.

**Review di chiusura (#119, 07/12)**, sull'intero diff `master..plan/battle-messages`
(review generica a sforzo medio più le verifiche del repo). Due problemi veri, corretti:

- **"Won't go any higher/lower" perso**: con `STAT_CHANGE_ALLOW_PTR` una
  statistica al limite non entra nel batch, e il port aveva tolto il
  `printfromtable` che la stampava. Confronto automatico con `master` di ogni
  `statbuffchange` seguito da `printfromtable`: 21 punti in 9 script (Curse,
  Fillet Away, `AllStatsUp`, il secondo passo di `AtkDefDown`, Extreme Evoboost,
  `LowerAtkSpAtk`, Opportunist, totem/alfa) più i due di Octolock. Ora
  `statbuffbatchwontchange` li mette nel batch.
- **Stampa dopo un flush** (Octolock, Close Combat, aggiunta di SG): il
  `printfromtable` leggeva chooser e buffer lasciati dal flush e ristampava
  "DEFENSE fell!". Octolock ora usa il comando nuovo. Close Combat torna come
  `master`, senza "won't go lower": la stringa nomina il bersaglio, e la
  prova ha dato "The opposing GEODUDE's SP. DEF won't go any lower!" per un
  calo di Vileplume.

Verifica in mGBA (`.sav` dell'utente, lotta di debug con Hiker Sawyer, mosse e
stadi scritti da GDB a inizio lotta, PS del Geodude a 999): ROM vecchia, Curse
a Velocità −6 → solo "ATTACK and DEFENSE rose!"; ROM nuova → "VILEPLUME's SPEED
won't go any lower!" e poi "…ATTACK and DEFENSE rose!". Close Combat a SP. DEF
−6 → solo "VILEPLUME's DEFENSE fell!". Octolock con SP. DEF del Geodude a −6 →
"…DEFENSE fell!" e "…SP. DEF won't go any lower!" a ogni turno. Non rifatta la
lotta con l'alfa (il totem riceve solo la riga nuova, che non fa nulla se la
statistica cambia).

Review di #121 (08/12): il comando nuovo leggeva chooser e `statChanger`
dopo un eventuale flush forzato (Defiant/Competitive), che li riscrive; e il
flush forzato stampa un solo bucket, che poteva essere un "won't change" più
vecchio del calo. Ora `Cmd_statbuffchange` salva il proprio esito
(`lastChangeWontChange`, `lastStatChanger`, attaccante e bersaglio) e il flush
forzato continua finché il bucket stampato è un "won't change", poi stampa il
calo. Prova: Octolock su Geodude con Defiant e Difesa −6 →
"DEFENSE won't go any lower!", "SP. DEF fell!", "ATTACK sharply rose!" a ogni
turno, uguale sulla ROM prima e dopo (il caso della review non si è
presentato in emulatore: la correzione è difensiva). Testi con il nome
sbagliato già su `master`, lasciati così: "won't go any higher" del totem e di
Opportunist nomina `gBattlerAttacker`, non il Pokémon al limite.

Rilievi della review di #122 **già presenti dalla fase 2** (port di SG), non
corretti: il flush forzato si ferma al primo bucket che non è un "won't
change", quindi un bucket più vecchio di un altro tipo (un aumento, un calo di
un altro Pokémon) passerebbe prima del calo di Defiant; e dopo il flush forzato
chooser, buffer e battler restano quelli dell'ultimo bucket stampato (il ramo
bloccante li ripristina, questo no). Nessuno script del batch mette oggi un
bucket di altro tipo prima di un calo su Defiant.

Rilievi minori **non** corretti (nessuno script li raggiunge oggi):
`suppressReactiveStatRaises` resta acceso dopo uno split fino alla fine del
batch (un aumento successivo nello stesso batch non verrebbe stampato);
`forceFlush` impostato da un calo che non passa da `Cmd_statbuffchange`
(effetti secondari) resterebbe acceso fino al `statbuffchange` dopo. Testi
già sbagliati su `master` e riprodotti tali e quali: "won't go any lower" sui
cali di chi usa la mossa (Superpower, Tera Blast Stellar) nomina il bersaglio
(letto nella stringa e nello script, non provato in emulatore).

### 5.5 Dopo la chiusura: issue #123 e #124 (08/12)

Branch staccato da `master` (`efe68abc`), una PR sola per le due issue.

**#123, punti 1-2 (flush forzato).** Ogni flush ora salva il contesto
all'inizio e lo rimette alla fine (`BS_SaveStatBuffBatchContext`), il ciclo
finisce quando il batch è vuoto e il flush forzato di Defiant/Competitive
stampa tutto ciò che è in coda. Prova con una ROM usa e getta (`master` e
fix con la stessa patch di prova: log dei testi in EWRAM, Tickle che prima
alza la Velocità di chi la usa, poi i cali sul Koffing con Defiant, contesto
scritto nel log dopo il primo calo). `master`: dopo il flush `chooser=0`,
`statChanger=0x0b` (il bucket dell'aumento di Velocità). Fix: `chooser=1`,
`statChanger=0x89` (Attacco −1, il calo stesso). **L'ordine dei messaggi è
uguale nelle due ROM**: Defiant scatta quando il calo viene *stampato*
(`PrepareStringBattle`), quindi il punto 1 dell'issue non dava un ordine
sbagliato visibile; il calo restava solo in coda fino al flush dopo.

**#123, punto 3 (nomi).** Nel batch il bucket "won't change" mette il
Pokémon al limite in attaccante/bersaglio; fuori dal batch
`Cmd_printfromtable` sceglie due stringhe nuove. Close Combat resta senza
riga, contro il piano dell'issue: `master` prima del batch, expansion e
Showdown (`sim/battle.ts`, `boost()`, `isSelf`) non la stampano. Prove in
mGBA (`.sav` di PLUS.11, lotta di debug con Collector Ross, stadi e mosse
scritti in `gBattleMons`):

| Caso | `master` | fix |
| --- | --- | --- |
| Superpower, Atk e Def −6 | "The opposing KOFFING's DEFENSE won't go any lower!" | "VILEPLUME's DEFENSE won't go any lower!" |
| Close Combat, Def e SpDef −6 | nessuna riga | nessuna riga |
| Spicy Extract, Atk del Koffing +6 | "VILEPLUME's ATTACK won't go any higher!" | "The opposing KOFFING's ATTACK won't go any higher!" |
| Boost alfa (coda del totem), Atk +6 | "The opposing KOFFING's ATTACK won't go any higher!" | uguale |
| Octolock, Koffing con Defiant e Def −6 | — | "DEFENSE won't go any lower!", "SP. DEF fell!", "ATTACK sharply rose!" |

Il totem/alfa era già giusto: il boost gira con `gBattlerAttacker` = il
totem (`FIRST_TURN_EVENTS_TOTEM_BOOST`); la nota del §5.4 lo dava sbagliato
senza prova. Tera Blast Stellar, Aromatic Mist, Syrup Bomb e Opportunist
sono corretti dallo stesso codice ma letti, non provati.

**#124 (lotta con l'alfa dopo #121/#122).** ROM pulita del branch, Force
Alpha, GDB a `TryDoEventsBeforeFirstTurn` per Intimidate (Vileplume) e
Drizzle (alfa), testi letti da un breakpoint su `BattlePutTextOnWindow`:

- tema scuro, alfa Skarmory Lv 32: "aura flared to life!", **un** "The wild
  SKARMORY's all stats rose!", Drizzle, Intimidate; stadi 6/7/7/7/7 dopo
  Intimidate. FAST WEATHER ON: nessun "Rain continues to fall." nei turni;
  KO, esperienza, ritorno al campo.
- tema chiaro, alfa Flaaffy Lv 34 con Attacco +6 scritto prima del boost:
  stadi Atk 11 (12 −1 Intimidate), gli altri 7; KO e ritorno al campo.
  FAST WEATHER OFF (Girafarig con Drizzle): "Rain continues to fall." c'è.
- tema scuro, alfa Skarmory Lv 32 con Attacco +6: "The wild SKARMORY's
  ATTACK won't go any higher!", poi "…DEFENSE, SP. ATK, SP. DEF and SPEED
  rose!" (una riga), Drizzle, Intimidate; KO e ritorno al campo.

**Dopo la review della PR #125.** Due punti opzionali e uno preesistente:
il salvataggio del contesto ha un contatore (`flushDepth`, solo il flush più
esterno salva e rimette) e porta anche `sStatWontChangeBattler`, azzerato a
inizio lotta; `Cmd_statbuffchange` azzera `forceFlush` prima di
`ChangeStatBuffs`, perché un calo da `SetMoveEffect` (Defiant o Competitive
con batch acceso) lasciava il flag per il `statbuffchange` dopo. Oggi nessuna
finestra di batch contiene un `seteffect` né un flush annidato: sono difese,
non bug visibili. Ripetute in mGBA Octolock contro Defiant e Tickle con lo
stesso esito della tabella sopra.

Trappole di sessione: il soft reset **non** azzera `sOWEAlphaVisitMap`
(EWRAM): dopo un alfa, sulla stessa mappa non ne nasce un altro finché non
lo si azzera o si cambia mappa. Il tema scuro è già acceso nel `.sav`
dell'utente. Lo stub GDB di mGBA risponde a `c` con un `+` da solo: un
client con `select` non deve aspettare un pacchetto intero.

## 6. Scartato, e perché

- **Nomi delle statistiche colorati** (SG `90c7146e9`): servono 10+ entry
  riservate nella palette del testo di lotta, che in Hasep cambia col tema
  scuro; costo e rischio (CLAUDE.md §2) alti per un abbellimento (D2).
- **Fast megas** (SG `optionsFastMegas`): non scelto (D4). È un'animazione,
  non un messaggio; si può riprendere da solo, è piccolo.
- **Opzione per il messaggio unico**: raddoppia i casi da provare senza
  vantaggio (D1).
- **Aspettare il refactor di upstream (#9730)**: non unisce i messaggi, quindi
  non sostituisce il port.
