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

- Nuova = riga in `sDeliveries` o `sShows`, slot proprio (**usati tutti e 16**: la prossima missione propria vuole i bit di `ownSubquests` (usati 0-4) o il salvataggio nuovo), script con
  `deliverygoto`, riga nei punti esclamativi. REWARD = **ultimo** step.
- Più giri = più righe con `doneFlag` (liberi 0x4F3-0x4FF); l'ultima ha 0.
- Oggetti tolti **prima** del premio: a borsa piena si ridà solo il premio.
- Pokémon in premio: `SideQuest_GiveStoryMon`/`GiveStoryEgg` (`givemon` lo randomizza).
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
