---
paths:
  - "src/side_deliveries.c"
  - "include/side_deliveries.h"
  - "src/run_loop.c"
  - "data/scripts/side_deliveries.inc"
  - "data/scripts/side_shows.inc"
  - "data/scripts/side_battles*.inc"
  - "data/scripts/fog_shadow.inc"
  - "src/fog_shadow.c"
---

# Missioni del secondo blocco: consegne, "mostra un Pokémon", lotte

- Nuova = riga in `sDeliveries` o `sShows`, slot proprio (usati 0-23; **liberi 24-25**, bit di `subquests` 8-31), script con
  `deliverygoto`, riga nei punti esclamativi. REWARD = **ultimo** step.
- Più giri = più righe con `doneFlag` (liberi 0x4F9-0x4FE); l'ultima ha 0.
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
  `RunLoop_Update`, non da un trigger. Aspettano il giocatore e chi lo segue, nessun altro.
- **Latte della fattoria**: malata no; guarita sì; con la medaglia di Jasmine no, finché il Tauros c'è (#335).
- **Alfa da script**: `setwildbattle`, `SideBattle_MakeAlpha`, `dowildbattle`; presa a ogni livello
  (`SideBattle_IsQuestAlpha`); sprite grande = riga in `SideBattle_IsAlphaObject`. Si ferma a 2 caselle:
  a una copre il giocatore. Non catturabile = `FLAG_NO_WILD_CATCHING` **dopo** `setwildbattle`
  (prima salta il level scaling); non brucia la zona Nuzlocke.
- Sala Gare: con 16 oggetti vivi su 16 a x 16-18, NPC nuovi solo a x ≤ 6.
- **Capo Celeste (25, `fog_shadow.inc`, `fog_shadow.c`)**: uno script muore col warp e le `VAR_TEMP` si azzerano:
  `FogShadow_Arm` prima del warp, `FogShadow_IsArmed` (che la consuma) in OnTransition. Notte, nebbia e NPC spostati
  valgono **solo per quella visita**. `gDisableMapMusicChangeOnMapLoad` va rimesso a posto **appena caricata** la mappa:
  una sconfitta porterebbe il silenzio al Centro. Dopo un warp il giocatore guarda a sud: `ON_WARP_INTO_MAP`.
- Con la nebbia orizzontale `addobject` carica una palette **non** scurita: `UpdateSpritePaletteWithWeather` (`Task_Emerge`). Uno sprite con
  `.images` e `gDummySpriteAnimTable` **non disegna niente**: serve un'animazione con un fotogramma.
- `dowildbattle` non chiama `SetNuzlockeChecks`: Nuzlocke e ONE TYPE **non** fermano la Ball in una lotta da script.
- `fadeoutbgm` **ferma lo script** finché la musica non è spenta: per sfumare insieme allo schermo `FadeOutMapMusic`.
- `FLAG_TEMP_n` per nascondere un oggetto: prima cerca **nel `map.json`** chi lo usa già. `FLAG_TEMP_1` è
  spesso quello degli alberi da tagliare: messo in OnTransition li fa sparire (Percorso 25, trovato in revisione).
- Infermiera: `call Common_EventScript_PkmnCenterNurse`, mai `goto`: la spiegazione della Pokérus fa `return` col messaggio aperto.
- Una missione che **toglie** un Pokémon va provata con squadra massima di 1 e col Randomizer (scelta sempre al giocatore).
- Livello d'incontro da solo non dice "allevato": scaling (+15), alfa (+10) e DexNav lo alzano. `WasRaisedToAmpharos` guarda anche il luogo.
- **Aperture spostate (29/12)** in `IsOpen`: *Living Fossils* dopo Brock, *Contest Star* dopo
  *A New Contestant* completata (o subito, se One Type esclude lo Snubbull; in Nuzlocke basta averla
  accettata, le zone possono essere finite: se no resterebbe chiusa per sempre); *Ninja School* dopo Janine (`Ninja_GetState`, `NINJA_STATE_LOCKED`). Si legge
  `FLAG_DEFEATED_*_GYM`, **non** `FLAG_BADGE09..16_GET`: lo sbarco dalla M/N Acqua azzera le medaglie.
  L'apertura vale solo per chi non ha ancora accettato.
