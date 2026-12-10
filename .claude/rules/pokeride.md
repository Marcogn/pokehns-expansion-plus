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
  Kris in sella diventava Gold a piedi (fase 7, visto). Ogni grafica nuova del
  giocatore femmina va lì.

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
  (`PokeRide_IsRideSwimming`), se no un ponte diventava una riva.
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
  acqua né in volo: lì si riprova ogni frame). Upstream scriveva su
  `gSprites[64]` a ogni frame.
- Riflesso della cavalcatura: il suo sprite non è di un oggetto (`data[0]` non
  è un id), `SetUpReflection` prende l'id del cavaliere; il `subpriority` copiato
  vale solo per cavaliere e cavalcatura.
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

## Decisioni della fase 6 (09/12, utente)

- **Ghiaccio**: in sella, a riposo su una casella `MB_ICE` si scende
  (`PokeRide_ProcessInput`, prima del cambio L/R; non in volo né a nuoto). Poi
  scivola il giocatore a piedi, come prima: l'Ice Path resta com'è. Una Capsule
  usata già sul ghiaccio sale e scende subito.
- **Mosse da campo con la posa del giocatore** (Forza, Taglio sull'erba,
  Dig…): `SetPlayerAvatarFieldMove` chiama `PokeRide_DismountForFieldMove`
  (scende, `UpdateFollowingPokemon`; non in volo/acqua, dove la mossa va avanti
  com'era). Sta lì e non nel menu squadra perché copre anche l'A sul masso.
  **Taglio sull'albero, Spaccaroccia e Headbutt non c'entrano**: gli script
  `_hns` (`field_move_scripts_hns.inc`) non disegnano nessuna posa. Dal menu
  squadra l'albero (`CUTTABLE_TREE_HNS`) dà "nulla da tagliare" anche a piedi
  (`SetUpFieldMove_Cut` conosce solo `CUTTABLE_TREE`): preesistente. Il seguace
  torna al primo passo dopo la mossa.
- **Cavaliere nascosto** davanti a Steelix/Snorlax/Charizard/Pidgeot: voluto.
- **La Capsule la danno SAMSON OAK e una assistente a Smeraldopoli**
  (`ViridianCity_hns`): oggetti `LOCALID_VIRIDIAN_SAMSON/AIDE` (sprite
  `ALOLA_OAK_HNS`, `SCIENTIST_F_HNS`) a (16,29)/(16,30), visibili finché
  `FLAG_POKERIDE_CAPSULE_GIVEN` (0x4CF, nei 0x4CF-0x4FF azzerati dal passo 17: nessun
  passo nuovo) è spento. Sei caselle `trigger` a x=12, y=28-33 (ingresso da
  Percorso 22, **scattano anche andando verso ovest**) con `VAR_TEMP_0`; chi
  arriva dal Percorso 1 o 2 parla con loro. Senza spazio nei Strumenti chiave
  aspettano e il flag resta spento. Se la Capsule è già in borsa (debug) la
  scena salta il regalo. Se ne vanno dal lato opposto al giocatore
  (`getplayerxy`, x ≥ 17 → ovest): camminare contro il giocatore resta bloccato.
