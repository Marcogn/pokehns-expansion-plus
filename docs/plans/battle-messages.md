# Piano: messaggi di lotta unificati e più rapidi

**Stato (07/12): scritto, nessuna fase fatta. Branch: `plan/battle-messages`
(da creare dalla prima `/next-phase` se manca). Issue #109.**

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
