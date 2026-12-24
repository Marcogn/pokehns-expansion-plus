---
paths:
  - "src/overworld_auto_battle.c"
  - "src/overworld_auto_battle_field.c"
  - "include/overworld_auto_battle.h"
  - "src/overworld_catch.c"
  - "src/nuzlocke.c"
  - "test/overworld_auto_battle.c"
---

# Lotta automatica nel campo

Piano, decisioni D/P e verifiche: `docs/plans/overworld-auto-battle.md`.
Tasti, pannello, bersaglio: `overworld_catch.md`.

- **Due file**: `overworld_auto_battle.c` decide l'esito (`Decide`, senza
  toccare i Pokémon) e lo applica (`Apply`); `overworld_auto_battle_field.c`
  muove i due sulla mappa (`sFight`, in EWRAM, non salvato).
- **`Decide` e `Apply` una volta sola per scontro**: il selvatico ha IV e natura
  a caso a ogni `CreateMonFromOWE`. `Decide` all'arrivo, `Apply` alla fine dei
  saltelli (o in `AutoBattle_Finish`).
- **I due stanno fermi perché hanno sempre un held movement, anche finito**: è
  quello, non `frozen`, che spegne il loro comportamento (un `release` di uno
  script scongela tutti). Mai `ObjectEventClearHeldMovement` a scontro in corso
  senza dare subito un'altra azione. Un passo già iniziato si **converte** da
  single a held (`TakeControl`): interrotto, lascia lo sprite fra due caselle.
- **Dopo una sconfitta il selvatico resta tenuto finché il follower non è
  tornato** (`holdsFoe`): lasciato prima lo insegue e parte la lotta.
- **Ritorno lungo una scia** (`trail`, da `trail[0]` = follower al giocatore),
  aggiornata a ogni frame: non si cerca mai una strada. Scia persa (oltre 16
  caselle, cambio mappa, bici) = rientra nella Ball (`FIGHT_RECALL`) e riesce
  al passo dopo.
- **Per camminare le quote si leggono con `IsElevationMismatchAt`, non con
  `OverworldCatch_AreLevelsApart`**: quella vale per la Ball (acqua 1 = terreno
  3) e faceva salire il follower sul bordo della ferrovia della Route 32, che ha
  quota 1 ma non è acqua. Selvatico in acqua accanto alla riva: si combatte;
  acqua in mezzo: rifiuta.
- Sulla casella del giocatore il follower passa **dietro**: `fixedPriority` più
  la `subpriority` del giocatore + 1, da togliere alla fine.
- **`AutoBattle_Finish`** chiude sul posto: lotta che parte
  (`OverworldCatch_OnBattleStart`), warp, campo ricostruito, follower tolto.
  L'esito già deciso vale, quello non deciso non è mai successo. **Eccezione: chi
  lotta è a 0 PS** (veleno, con SURVIVE POISON spento): scontro nullo, o il
  foglietto annuncia un'Esp. mai data e il selvatico sparisce.
- **Controlli bloccati = scontro chiuso** (`OverworldCatch_UpdatePanel`, prima di
  `ScriptContext_RunScript`). In pausa non può restare: `release` toglie l'azione
  al follower, e lo script può curare o riordinare la squadra (`partySlot`).
- **Unica eccezione, la doppia (D12)**: `sFight.join`. `AutoBattle_TryJoin` va
  chiamata **prima** di `ScriptContext_SetupScript` (che blocca i controlli);
  un nuovo modo di toccare un selvatico deve chiamarla, o la lotta è singola.
  Da `JOIN_BATTLE` in poi `Finish` non fa niente: chiude `OnBattleLoaded`.
- **Nella doppia i globali Nuzlocke parlano di un selvatico solo**: prima di
  leggerli per un battler, `NuzlockeSelectDoubleOpponent`. La zona la segna
  `NuzlockeEndDouble` (ognuno la sua: `mapSec` per quello dello scontro), non il ramo delle singole in `battle_main.c`.
- È la sola lotta **selvatica** in doppio del gioco: un `BATTLE_TYPE_DOUBLE`
  che sottintende "allenatore" qui sbaglia (era il caso di MIRROR MODE).
- Chiudere a metà di un salto lascia lo sprite fuori posto: `SnapToTile`. A metà
  dell'uscita dalla Ball il follower va **rifatto** (è una Ball bianca su matrice affine).
- **Sporgenza saltata dal giocatore**: il follower aspetta in cima, e si libera
  solo a salto finito (se no copia il salto e finisce sulla casella del giocatore).
- Contatto col selvatico in lotta: `TryTriggerOverworldWildEncounter`. A su uno
  dei due: `GetInteractedObjectEventScript`.
- **`ApplyOutcome` è l'unico punto che applica**: PS ed Esp., zona Nuzlocke
  (solo vittoria, `NuzlockeUseZone`; quella della **partenza**, `mapSec`: si può
  passare nella mappa accanto a metà) e foglietto. Anche `Finish` passa di lì.
- **Il foglietto sta nella pila delle catture** (`OverworldCatch_AddFightBanner`):
  uno per scontro, si legge solo quello sopra. Il popup del nome mappa butta i
  visti, non quelli mai disegnati (`unseen`: warp a metà scontro).
- Prove: contro un selvatico Lv 2 si vince, Lv 100 si perde (squadra Lv 60). Nei test via GDB
  togliere un OWE dopo che ha toccato il giocatore dà l'assert di
  `StartWildBattleWithOWE`: è del test, non del gioco.
