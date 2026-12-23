---
paths:
  - "src/side_deliveries.c"
  - "include/side_deliveries.h"
  - "src/run_loop.c"
  - "data/scripts/side_deliveries.inc"
  - "data/scripts/side_shows.inc"
  - "data/scripts/side_battles*.inc"
---

# Missioni del secondo blocco: consegne, "mostra un Pokémon", lotte

- Nuova = riga in `sDeliveries` o `sShows`, slot proprio (usati 0-19; **liberi 20-21**, bit di `subquests` 5-31), script con
  `deliverygoto`, riga nei punti esclamativi. REWARD = **ultimo** step.
- Più giri = più righe con `doneFlag` (liberi 0x4F7-0x4FE); l'ultima ha 0.
- Oggetti tolti **prima** del premio: a borsa piena si ridà solo il premio.
- Pokémon in premio: `SideQuest_GiveStoryMon`/`GiveStoryEgg` (`givemon` lo randomizza).
- **Mostra con una condizione** (`side_shows_2.inc`): caso in `CheckShownMon`, che serve sia al dialogo sia al `!` blu.
  Shiny "catturato" (19): mai incontro a Lv 0, OT altrui, scambio, né `sShinyGiftPlaces` (Lv 5, e tre a 50):
  **un regalo shiny nuovo va aggiunto lì**. Ampharos: sotto Lv 30 (lo scaling porta i Mareep a 22 al massimo).
  La 22 non usa REWARD: la sciarpa dipende dal Pokémon, a borsa piena si rimostra.
- `giveitem` a borsa piena **non scrive niente**: `goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull`.
- Mostra: WILD random = basta il tipo primario. `applymovement` rimette il follower
  nella Ball: nelle scene `applymovement2`.
- **Lotte e Centro** (`side_battles.inc`): `VAR_TEMP_1` messa in OnTransition arma la
  scena. Totem = `settotemboost` + `setstartingstatus` prima di `dowildbattle`; specie
  vera dopo `setwildbattle` (`SideBattle_GetEnemy`). Fumetti: `SideQuest_Emote`, prima
  `SideQuestMarks_Hide` (anche nella danza). **Centro di Fucsiapoli chiuso** finché `HelpWanted_IsCenterClosed`:
  niente `setrespawn`, ritorno vecchio spostato in Continua; ONE TYPE lo lascia aperto.
- **Corridore e Tauros** (`src/run_loop.c`, `MOVEMENT_TYPE_RUN_LOOP`): percorsi in una tabella, chiusi e solo
  su caselle libere. Fuori schermo avanza il **template** (l'oggetto non esiste). La carica parte da
  `RunLoop_Update`, non da un trigger.
- **Alfa da script**: `setwildbattle`, `SideBattle_MakeAlpha`, `dowildbattle`; presa a ogni livello
  (`SideBattle_IsQuestAlpha`); sprite grande = riga in `SideBattle_IsAlphaObject`. Si ferma a 2 caselle:
  a una copre il giocatore. Non catturabile = `FLAG_NO_WILD_CATCHING` **dopo** `setwildbattle`
  (prima salta il level scaling); non brucia la zona Nuzlocke.
- Sala Gare: con 16 oggetti vivi su 16 a x 16-18, NPC nuovi solo a x ≤ 6.
