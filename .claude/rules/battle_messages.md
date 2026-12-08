---
paths:
  - "src/battle_script_commands.c"
  - "data/battle_scripts_1.s"
  - "asm/macros/battle_script.inc"
  - "src/battle_tv.c"
  - "include/battle_scripts.h"
  - "src/battle_message.c"
  - "include/battle_message.h"
  - "src/battle_util.c"
  - "src/battle_main.c"
---

# Messaggi di lotta: batch delle statistiche e FAST WEATHER

Port da Soulgold (`67d1ff1067` più i ritocchi del batch), piano
[`docs/plans/battle-messages.md`](../../docs/plans/battle-messages.md): lì le
decisioni (D1-D4), l'elenco dei punti portati e scartati e le prove. Qui solo
trappole e invarianti.

## Batch: come funziona

- `beginstatbuffbatch` (`BS_BeginStatBuffBatch`, `battle_script_commands.c:12172`)
  accende il batch; ogni `statbuffchange` passa da `RecordStatBuffBatchChange`
  (`:2296`, chiamata da `ChangeStatBuffs` `:8302`) che **non stampa** e
  accumula in un bucket per (su/giù, chooser, modificatore, attaccante,
  bersaglio, Pokémon cambiato); `flushstatbuffbatch` stampa un messaggio per
  bucket (`BattleScript_FlushStatBuffBatch`, testa di `battle_scripts_1.s`).
- Uno script nuovo con più `statbuffchange` di fila: `beginstatbuffbatch`
  prima del primo, `flushstatbuffbatch` **su ogni uscita**. Uno script senza
  batch funziona come prima.
- **"Won't go any higher/lower" dentro un batch**: con `STAT_CHANGE_ALLOW_PTR`
  una statistica al limite torna con `B_MSG_STAT_WONT_CHANGE` e **non** entra
  nel batch; il `printfromtable` che la stampava è stato tolto. Dove lo
  script lo stampava prima del batch, `statbuffbatchwontchange BS_x` subito
  dopo il `statbuffchange` (`BS_RecordStatBuffBatchWontChange`) la mette nel
  batch, stampata in ordine. **Mai** un `printfromtable` dopo un flush: il
  flush lascia chooser, buffer 1 e `statChanger` dell'ultimo bucket (Close
  Combat ristampava "DEFENSE fell!"). Il testo del calo nomina il
  **bersaglio**: niente "won't go lower" sui cali di chi usa la mossa
  (Close Combat), come prima del batch.
- Testo: `B_BUFF_STAT_LIST` = 12 (`battle_message.h:104`), maschera delle
  statistiche; `AppendBattleStatList` (`battle_message.c:3891`), ordine Atk,
  Def, SpAtk, SpDef, Speed, precisione, elusione; "all stats" solo con le
  cinque principali. Senza colori (D2).

## Trappole

- **Reset a inizio lotta** (`ResetStatBuffBatch` in `BattleStartClearSetData`,
  `battle_main.c`): in SG il batch si azzera solo in `BeginStatBuffBatch`,
  quindi uno script che finisce senza flush (un `end2` in uno script
  chiamato, la lotta che si chiude a metà) lasciava `active` e la lotta dopo
  perdeva tutti i messaggi delle statistiche.
- **Totem e alfa**: con il bit 0x80 `BS_GetTotemBoost` salta a
  `BattleScript_TotemFlaredToLife` (`battle_scripts_1.s:7364`), che finisce con `end2`: il
  batch va anche lì, il flush di `BattleScript_TotemVar` non si raggiunge.
- **Spazi della lista**: copiando un segnaposto
  `BattleStringExpandPlaceholders` trasforma gli spazi in `CHAR_NBSP`, e la
  lista diventava una parola sola che usciva dal riquadro. `keepSpaces`
  (`battle_message.c:3810`): i separatori restano spazi veri, i nomi hanno
  NBSP dentro ("SP. ATK" non si spezza). Un nuovo segnaposto-lista ha lo
  stesso problema.
- **Flush forzato prima di un calo bloccato** (Mist, Clear Amulet, abilità
  no-loss, Flower Veil, abilità per una statistica, Mirror Armor:
  `SetBattlescriptCurrInstrWithStatBuffBatchFlush`, `:2371`, sei chiamate in
  `ChangeStatBuffs`). Il flush riscrive `gBattleTextBuff1`, `statChanger`,
  attaccante, bersaglio e chooser: `BattleScript_FlushStatBuffBatchRestore`
  li rimette (`BS_RestoreStatBuffBatchContext`, `:12249`). **Differenza da
  SG**, che non li salva: lì Tickle contro Big Pecks dice "prevents ATTACK
  loss" invece di DEFENSE.
- **Defiant e Competitive**: i cali del loro portatore vanno stampati uno
  per volta (split del bucket e flush forzato dopo ogni calo), se no
  l'abilità scatta una volta sola. `ShouldDefiantCompetitiveActivate` qui
  vuole anche l'abilità (firma diversa da SG).
- **16 bucket, niente `assertf`** (SG asserisce): esauriti, il cambio
  avviene ma non viene stampato. `make hns` non è RELEASE (CLAUDE.md §6).
- Stato in **EWRAM** (`sStatBuffTextBatch`), non IWRAM come in SG.
- Niente stampa durante l'animazione (SG ha
  `GetBattlerForConcurrentStatAnimMessage`, Hasep no): il flush aspetta
  `gBattleControllerExecFlags == 0`.
- Il totem gioca ancora un'animazione per statistica, poi il messaggio unico
  (come SG).
- **Esclusi di proposito**: Weakness Policy (stringa sua che il flush
  perderebbe; anche SG la lascia fuori), Intimidate (già un messaggio per
  bersaglio), Mirror Herb, mosse e oggetti a una statistica.
- `battle_tv.c` legge la maschera del buffer nuovo (`GetStatBuffTextMask`):
  un buffer di statistica in un formato nuovo va insegnato anche lì.

## FAST WEATHER

- Bit `ExtraOptions.fastWeather` (SB3 +0x60 bit 1, 0 = OFF = messaggi come
  prima), `IsFastWeatherEnabled()` in `option_menu.c`.
- Unico punto: `EndOrContinueWeather` (`battle_util.c:272`) sceglie
  `BattleScript_FastWeatherContinues` (solo abilità del meteo). Inizio e fine
  del meteo, danni di sabbia/grandine sono altri script: non toccarli.

## Upstream

expansion 1.16 riscrive i cambi di statistica (PR #9730, `statStageQueue`):
all'`/upstream-sync` che ci arriva, questo port va rifatto sopra il nuovo
motore, non unito a mano. Le aggiunte sono in funzioni nuove e in poche
righe commentate dentro `ChangeStatBuffs` e `Cmd_statbuffchange`.
