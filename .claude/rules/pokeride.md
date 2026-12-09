---
paths:
  - "src/pokeride.c"
  - "include/pokeride.h"
  - "src/data/pokeride_info.h"
  - "src/field_player_avatar.c"
  - "include/field_player_avatar.h"
  - "include/global.fieldmap.h"
  - "src/trainer_see.c"
---

# PokeRide (cavalcare la squadra)

Port di `silversisama/EE-Ride-System` (`dbca61f70`, di pokabbie; Aio Silver,
Lucky Capybara). Piano, decisioni e diario delle prove:
[`docs/plans/pokeride.md`](../../docs/plans/pokeride.md). Qui solo trappole.

## Flag del giocatore

- **`gPlayerAvatar.flags` e `transitionFlags` sono `u16`**: `RIDING` è il bit
  8 (i bit 0-7 erano pieni; upstream rubava `UNDERWATER` e spegneva Dive).
  `transitionFlags` sta **in coda** a `struct PlayerAvatar`: `objectEventId`
  a +5 e `gender` a +7 li legge il fork di PokeDaisy (`hasep_symbols.md`).
- **`TestPlayerAvatarFlags` restituisce un `bool8` vero** (`!= 0`): la
  maschera 0x100 letta in un `bool8`/`u8` è 0. Successo: `PokeRide_IsRideActive`
  diceva "a piedi" con `flags` 0x120 e il Pokémon non compariva mai. Una
  variabile locale che tiene `flags` va `u16`.
- **`sPlayerAvatarTransitionFuncs` è indicizzata per bit, non per stato**:
  `RIDING` è lo stato 9 (dopo `VSSEEKER`) ma la funzione sta in `[8]`
  (`STATIC_ASSERT` accanto). Con `[PLAYER_AVATAR_STATE_RIDING]` la voce 8
  resterebbe NULL.
- Grafica del cavaliere: `OBJ_EVENT_GFX_GOLD/KRIS_RIDING_HNS` (548-549),
  anche per le varianti non HnS (Brendan/May/Red/Leaf non sono portati).
  `sPlayerAvatarGfxToStateFlag` ha 6 voci: UNDERWATER e RIDING.

## Tasti

- In sella **L/R cambiano cavalcatura** e non arrivano alla cattura
  (decisione dell'utente, 09/12): `overworld.c` li toglie da `newKeys`/
  `heldKeys` prima di `OverworldCatch_HandleLButton` e del buffer di R.
  `PokeRide_ProcessInput` li legge da `gMain` (`JOY_NEW`).

## Sblocchi e volo (fase 2)

- `PokeRide_CanRideInvJumpLedge/Swim/Fly` contano le medaglie di Kanto
  (`CountPokeRideBadges`, flag 09-16): 2 salita, 4 nuoto, 8 volo. Nessun flag
  o campo di salvataggio dedicato.
- **In volo è esente solo la coppia giocatore-OWE**
  (`PokeRide_IsRideCollisionExempt`): NPC, Snorlax, massi e oggetti
  invisibili bloccano. Il gancio in `GetObjectObjectCollidesWith` sta **prima**
  di `TryTriggerOverworldWildEncounter`: spostarlo dopo farebbe partire la
  lotta anche in volo.
- **In volo gli allenatori non vedono** (`CheckTrainer`, solo il ramo con
  `trainerbattle`): gli script di vista senza lotta e quelli di coordinate
  partono anche in volo, di proposito (blocchi di trama).
- **Ogni warp fa scendere** (`GetAdjustedInitialTransitionFlags` conosce solo
  bici e Surf; i warp di casella, gli script, il Volo, la sconfitta: tutti a
  piedi, il seguace torna). **Ma solo `PokeRide_OnWarp()` (warp di casella) azzera
  il volo**: per i warp senza casella `UpdatePlayerRideState` azzera
  `flyingState`/`flyingHeight` appena `RIDING` non è più acceso, se no la
  cavalcatura successiva partiva già in aria (visto, fase 4). Non spegnerlo
  quando il giocatore è solo invisibile: lì `isActive` è FALSE ma `RIDING` resta.
  **Al caricamento le flag non hanno ancora `RIDING`**: `PokeRide_Init()` salva e
  ripristina il volo attorno a `UpdatePlayerRideState()`, se no un salvataggio in
  volo ricarica a terra, sul posto.
- **Il drift della telecamera dopo un `DoWarp()` in sella visto in fase 2 non si
  è più riprodotto** (4 prove in fase 4, anche in volo): se ricompare, è lì.
- **Un trucco di prova che monta deve fare come `ItemUseOnFieldCB_RideCapsule`**:
  `GetOnOffPokeRide()` da solo lascia visibile il seguace (due Pokémon a schermo),
  serve anche `StartPokeRideMountFieldEffect()`.
- **R+START del debug non apre il menu in sella**: R cambia cavalcatura
  (L/R). Solo debug: scendere prima.

## Stati raggiungibili, non assert

- Gli `AGB_ASSERT` di upstream sono **vivi** in `make hns` (niente `NDEBUG`) e
  fermano il gioco: tolti tutti, al loro posto `if`.
- Sprite del Pokémon che non si crea (`MAX_SPRITES`): `monSpriteId` resta
  `SPRITE_NONE` e `dismountRequested` fa scendere al prossimo input (non in
  acqua né in volo: lì si riprova ogni frame). Upstream scriveva su
  `gSprites[64]` a ogni frame.
- `IsValidMonToRideNow` scarta uova (`MON_DATA_SPECIES` di un uovo è la specie
  che nascerà) e Pokémon a 0 PS.

## Salvataggio

- `gSaveBlock3Ptr->pokeRide` (SB3 +104, passo 18, `save.md`) si riscrive a
  ogni frame in sella e si azzera a piedi: un salvataggio in sella ricarica
  in sella. Un warp fa scendere (provato, fase 4).

## Sprite del cavaliere (fase 3)

- `gold/riding_hns.png` e `kris/riding_hns.png` sono i riquadri 0-2 di
  `walking_hns.png` spostati **su di 1 riga**, fogli da 48×32 (la tabella usa
  solo i riquadri 0-2). Stesse entry di palette del foglio di partenza: non
  aggiungerne. Il busto di fronte si ferma alla riga 25 (cintura): sotto sta la
  cavalcatura. Che il cavaliere sparisca di fronte a Steelix/Pidgeot è nei dati
  di `pokeride_info.h`, non nello sprite.
