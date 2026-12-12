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

- `beginstatbuffbatch` (`BS_BeginStatBuffBatch`, `battle_script_commands.c:12222`)
  accende il batch; ogni `statbuffchange` passa da `RecordStatBuffBatchChange`
  (`:2360`, chiamata da `ChangeStatBuffs` `:8342`) che **non stampa** e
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
  batch, stampata in ordine.
- **Ogni flush salva e rimette il contesto** (#123): `BattleScript_FlushStatBuffBatch`
  e `...KeepActive` aprono con `BS_SaveStatBuffBatchContext` (`:12353`) e
  chiudono in `BattleScript_FlushStatBuffBatchDone` con
  `BS_RestoreStatBuffBatchContext`: attaccante, bersaglio, `statChanger`,
  chooser, buffer 1 e 2. Prima il flush lasciava quelli dell'ultimo bucket
  (Close Combat ristampava "DEFENSE fell!"). Uno script può leggerli dopo un
  flush, ma un `printfromtable` lì ristampa l'ultimo `statbuffchange`.
  Salva anche `sStatWontChangeBattler`; con `flushDepth` solo il flush più
  esterno salva e rimette (uno annidato non sovrascrive il salvato).
- **`forceFlush` vale per un solo `statbuffchange`**: `Cmd_statbuffchange`
  lo azzera prima di `ChangeStatBuffs`, perché un calo da `SetMoveEffect`
  (fuori da `statbuffchange`) lo lasciava acceso per il cambio dopo.
- **Il ciclo del flush finisce sul batch vuoto, non su `MSG_DISPLAY`**:
  `PrintStatBuffBatch` (`:12236`) salta a `...Done` quando non resta niente.
  Lo script di Defiant/Competitive è chiamato *dentro* la stampa del calo
  (`PrepareStringBattle`, `battle_util.c`) e finisce con un `waitmessage`
  che azzera `MSG_DISPLAY`: il vecchio ciclo si fermava lì con bucket ancora
  in coda.
- **"Won't go any higher/lower" nomina chi è al limite** (#123). Le stringhe
  della tabella nominano l'attaccante (su) e il bersaglio (giù). Nel batch
  `PrintStatBuffBatch` mette il Pokémon del bucket in attaccante o bersaglio
  (il flush poi li rimette); fuori dal batch `Cmd_printfromtable` (`:2429`)
  sceglie `STRINGID_DEFENDERSSTATWONTINCREASE` / `ATTACKERSSTATWONTDECREASE`
  col Pokémon salvato da `ChangeStatBuffs` (`sStatWontChangeBattler`,
  `:8242`, `:8279`). Un `printstring STRINGID_STATSWONT*` diretto non passa
  di lì: va preparato il battler a mano (`BattleScript_AbilityCantRaiseDefenderStat`).
- **Close Combat e Superpower (primo calo) non dicono "won't go lower"** sui
  propri cali, di proposito: così `master` prima del batch, expansion e
  Showdown (`sim/battle.ts`, `boost()`: un cambio di sé stessi che non
  cambia nulla non stampa). Superpower dice la riga sulla Difesa, com'era.
- Testo: `B_BUFF_STAT_LIST` = 12 (`battle_message.h:104`), maschera delle
  statistiche; `AppendBattleStatList` (`battle_message.c:3896`), ordine Atk,
  Def, SpAtk, SpDef, Speed, precisione, elusione; "all stats" solo con le
  cinque principali. Senza colori (D2).

## Trappole

- **Reset a inizio lotta** (`ResetStatBuffBatch` in `BattleStartClearSetData`,
  `battle_main.c`): in SG il batch si azzera solo in `BeginStatBuffBatch`,
  quindi uno script che finisce senza flush (un `end2` in uno script
  chiamato, la lotta che si chiude a metà) lasciava `active` e la lotta dopo
  perdeva tutti i messaggi delle statistiche.
- **Totem e alfa**: con il bit 0x80 `BS_GetTotemBoost` salta a
  `BattleScript_TotemFlaredToLife` (`battle_scripts_1.s:7359`), che finisce con `end2`: il
  batch va anche lì, il flush di `BattleScript_TotemVar` non si raggiunge.
  Il boost gira con `gBattlerAttacker` = il totem/alfa (`battle_main.c`,
  `FIRST_TURN_EVENTS_TOTEM_BOOST`): il suo "won't go any higher" nominava
  già il Pokémon giusto anche prima di #123.
- **Spazi della lista**: copiando un segnaposto
  `BattleStringExpandPlaceholders` trasforma gli spazi in `CHAR_NBSP`, e la
  lista diventava una parola sola che usciva dal riquadro. `keepSpaces`
  (`battle_message.c:3815`): i separatori restano spazi veri, i nomi hanno
  NBSP dentro ("SP. ATK" non si spezza). Un nuovo segnaposto-lista ha lo
  stesso problema.
- **Flush forzato prima di un calo bloccato** (Mist, Clear Amulet, abilità
  no-loss, Flower Veil, abilità per una statistica, Mirror Armor:
  `SetBattlescriptCurrInstrWithStatBuffBatchFlush`, `:2390`, sei chiamate in
  `ChangeStatBuffs`): spinge lo script del blocco e salta al flush normale,
  che rimette il contesto. **Differenza da SG**, che non lo salva: lì
  Tickle contro Big Pecks dice "prevents ATTACK loss" invece di DEFENSE.
- **Defiant e Competitive**: i cali del loro portatore vanno stampati uno
  per volta (split del bucket e flush forzato dopo ogni calo), se no
  l'abilità scatta una volta sola. L'abilità scatta quando il calo viene
  **stampato** (`PrepareStringBattle`), non quando avviene. Il flush forzato
  (`BattleScript_FlushStatBuffBatchKeepActive`) stampa **tutto** quello che è
  in coda, il calo per ultimo (è il più recente), e tiene il batch acceso. `ShouldDefiantCompetitiveActivate` qui
  vuole anche l'abilità (firma diversa da SG).
- **16 bucket, niente `assertf`** (SG asserisce): esauriti, il cambio
  avviene ma non viene stampato. `make hns` non è RELEASE (CLAUDE.md §6).
- Stato in **EWRAM** (`sStatBuffTextBatch`; SG in IWRAM).
- Niente stampa durante l'animazione (SG ha
  `GetBattlerForConcurrentStatAnimMessage`, Hasep no): il flush aspetta
  `gBattleControllerExecFlags == 0`.
- **Totem e alfa: un'animazione sola** (#169; SG ne fa una per statistica):
  `BS_GetTotemBoost` mette in `sTotemBoostSameChangeStats` le statistiche in
  coda **subito dopo** con lo stesso valore (bit `1 << statId`; stop al primo
  diverso: con +1, +2, +1 il +2 restava senza animazione); il `statbuffchange`
  dopo le usa se non ha il suo `stats`, poi le azzera.
- **Esclusi di proposito**: Weakness Policy (stringa sua che il flush
  perderebbe; anche SG la lascia fuori), Intimidate (già un messaggio per
  bersaglio), Mirror Herb, mosse e oggetti a una statistica.
- `battle_tv.c` legge la maschera del buffer nuovo (`GetStatBuffTextMask`):
  un buffer di statistica in un formato nuovo va insegnato anche lì.

## FAST WEATHER

- Bit `ExtraOptions.fastWeather` (SB3 +0x60 bit 1, 0 = OFF = messaggi come
  prima), `IsFastWeatherEnabled()` in `option_menu.c`.
- Unico punto: `EndOrContinueWeather` (`battle_util.c:247`) sceglie
  `BattleScript_FastWeatherContinues` (solo abilità del meteo). Inizio e fine
  del meteo, danni di sabbia/grandine sono altri script: non toccarli.

## Upstream

expansion 1.16 riscrive i cambi di statistica (PR #9730, `statStageQueue`):
all'`/upstream-sync` che ci arriva, questo port va rifatto sopra il nuovo
motore, non unito a mano. Le aggiunte sono in funzioni nuove e in poche
righe commentate dentro `ChangeStatBuffs` e `Cmd_statbuffchange`.
In expansion 1.18 (`master`, letto l'08/12) le due stringhe "won't go"
nominano `B_SCR_NAME_WITH_PREFIX` dentro il motore nuovo (`trystatchanges`):
il fix di #123 qui non va portato là, sparisce con quel sync.
