---
paths:
  - "src/pokeride.c"
  - "include/pokeride.h"
  - "src/data/pokeride_info.h"
  - "src/field_player_avatar.c"
  - "include/field_player_avatar.h"
  - "include/global.fieldmap.h"
  - "src/trainer_see.c"
  - "data/maps/ViridianCity_hns/scripts.inc"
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
- **`KRIS_RIDING_HNS` sta fra i `FEMALE` di `GetPlayerAvatarGenderByGraphicsId`**:
  tornando sul campo (lotta, menu) il giocatore si ricrea dalla grafica; senza,
  Kris in sella diventava Gold a piedi (fase 7). Ogni grafica nuova del
  giocatore femmina va lì.

## Tasti

- In sella **L/R cambiano cavalcatura** e non arrivano alla cattura
  (utente, 09/12): `overworld.c` li toglie da `newKeys`/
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
  cavalcatura successiva partiva già in aria (fase 4). Non spegnerlo
  quando il giocatore è solo invisibile: lì `isActive` è FALSE ma `RIDING` resta.
  **Al caricamento le flag non hanno ancora `RIDING`**: `PokeRide_Init()` salva e
  ripristina il volo attorno a `UpdatePlayerRideState()`, se no un salvataggio in
  volo ricarica a terra, sul posto.
- **Dopo `ResetSpriteData()` chiama `PokeRide_ResetSprites()`** (anche in
  `ResumeMap`, dei warp): se no il vecchio `monSpriteId` è distrutto sulla mappa
  nuova già popolata (un mulinello perdeva lo sprite, fase 7).
- **Un trucco di prova che monta**: `GetOnOffPokeRide()` più
  `StartPokeRideMountFieldEffect()`, se no il seguace resta visibile.
- **Salita (dislivello al contrario)**: solo il giocatore, in
  `ShouldJumpLedgeUphill` (`field_player_avatar.c`), con la casella d'arrivo
  libera (collisione e oggetti). Non rimetterla in `GetLedgeJumpDirection`: la
  usano anche gli NPC, e in discesa l'arrivo libero lo garantisce la mappa, in
  salita no (senza il controllo si atterrava sopra un NPC, fase 7).
- **Entrare/uscire dall'acqua** trasforma un dislivello in un saltello: si entra
  solo da elevazione 3, si esce solo se si sta davvero nuotando
  (`PokeRide_IsRideSwimming`), se no un ponte diventava una riva. Gli oggetti
  sulla prima casella d'acqua stanno all'elevazione dell'acqua:
  `CanStartSwimming` li cerca con `MapGridGetElevationAt` (con 3, come
  `CanStopSurfing`, non li trovava e si saltava sopra un nuotatore; in volo
  passano solo gli OWE).
- **Bici**: rifiutata a nuoto e in volo (`ItemUseOutOfBattle_Bike`): la
  maschera di stato toglie `RIDING` e lasciava la bici sull'acqua. La Capsule
  usata dalla Bici chiama prima `GetOnOffBike` (se no restava la musica della
  bici per tutta la cavalcata).
- **Montare senza seguace**: `Task_PokeRideMountEffect_WaitHideFollower` non
  aspetta (`GetFollowerObject()` NULL leggeva l'indirizzo 0).
- **Cascata in sella**: `IsPlayerSurfingNorth` chiede alla cavalcatura (sa
  nuotare, non in volo, elevazione 1), non alla piastrella: la schiuma sotto
  la cascata è `MB_NORMAL`; a Whirl Islands B1F c'è terra (elevazione 3).
- **R+START del debug non apre il menu in sella** (R cambia cavalcatura).

## Stati raggiungibili, non assert

- Gli `AGB_ASSERT` di upstream sono **vivi** in `make hns` (niente `NDEBUG`) e
  fermano il gioco: tolti tutti, al loro posto `if`.
- Sprite del Pokémon che non si crea (`MAX_SPRITES`): `monSpriteId` resta
  `SPRITE_NONE` e `dismountRequested` fa scendere al prossimo input (non in
  acqua né in volo: lì si riprova ogni frame).
- Riflesso della cavalcatura: il suo sprite non è di un oggetto (`data[0]` non
  è un id), `SetUpReflection(..., REFLECTION_POKERIDE_MON)` prende l'id del
  cavaliere; il `subpriority` copiato vale solo per cavaliere e cavalcatura.
- `IsValidMonToRideNow` scarta uova (`MON_DATA_SPECIES` di un uovo è la specie
  che nascerà) e Pokémon a 0 PS. **Al ritorno sul campo** (`PokeRide_ResetSprites`
  accende `checkMount`) `CheckRideMonStillInParty` rilegge la squadra: stessa
  grafica anche spostata di posto, se no un'altra dallo stesso posto (evoluta),
  se no si scende. A nuoto e in volo aspetta la terra. Prima si restava su un
  Pokémon esausto.

## Salvataggio

- `gSaveBlock3Ptr->pokeRide` (SB3 +104, passo 18, `save.md`) si riscrive a
  ogni frame in sella e si azzera a piedi: un salvataggio in sella ricarica
  in sella. Un warp fa scendere (provato, fase 4).

## Sprite del cavaliere (fase 3)

- `gold/kris/riding_hns.png`: riquadri 0-2 di `walking_hns.png` **su di 1
  riga**, 48×32, stesse entry di palette (non aggiungerne). Il cavaliere
  nascosto davanti a Steelix/Pidgeot è nei dati di `pokeride_info.h`.

## Decisioni della fase 6 (09/12, utente)

- **Ghiaccio**: a riposo su `MB_ICE` si scende (`PokeRide_ProcessInput`, non
  in volo né a nuoto) e scivola il giocatore a piedi: l'Ice Path resta com'è.
- **Mosse con la posa del giocatore** (Taglio sull'erba, Dig…; non Forza né
  gli script `_hns` di albero, roccia, Headbutt, che non disegnano pose):
  `SetPlayerAvatarFieldMove` chiama `PokeRide_DismountForFieldMove` (non in
  volo/acqua). Lì e non nel menu squadra: copre anche l'A sul masso.
- **Cavaliere nascosto** davanti a Steelix/Snorlax/Charizard/Pidgeot: voluto.
- **Capsule: scena a Smeraldopoli** (`ViridianCity_hns`, utente 10/12):
  "ALOLA!", poi SAMSON e l'assistente (nascosti da `FLAG_TEMP_3`) entrano
  verso il giocatore e se ne vanno a nord. Trigger con `VAR_TEMP_0` ai tre
  ingressi (ovest x=12, sud y=46, nord y=3): **scattano anche uscendo**, per
  questo l'ON_TRANSITION mette `VAR_TEMP_0` a 1 se la flag 0x4CF è accesa o se
  `PokeRide_EnteredOnFoot` è falso. **Le porte scrivono anche loro (-1,-1)**:
  il passaggio di connessione si riconosce da `warpId == WARP_ID_NONE` più
  (-1,-1); il Volo ha coordinate vere. Dalle collisioni: x=27 chiusa a
  y=40, Percorso 2 chiuso sopra x=19 e x=30 (lì il giocatore si sposta).
