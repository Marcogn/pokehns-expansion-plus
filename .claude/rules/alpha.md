---
paths:
  - "src/wild_encounter_ow.c"
  - "tools/alpha_roster.py"
  - "src/data/pokemon/owe_alpha_roster.h"
  - "docs/plans/alpha-roster/**"
---

# Pokémon alfa sulla mappa (piano `overworld-catch`, fasi 12-14)

Piano e decisioni (D23, P9-P12, P22-P24): [`docs/plans/overworld-catch.md`](../../docs/plans/overworld-catch.md).
OWE in generale: `overworld_encounters.md`; lancio: `overworld_catch.md`.

## Dati

- **Roster**: `docs/plans/alpha-roster/roster.json` → `tools/alpha_roster.py`
  → `src/data/pokemon/owe_alpha_roster.h` (nel git, **si rilancia a mano**).
  Lo script fallisce su mappa (`MAP_<id>_HNS` in un `map.json`) o specie
  (`SPECIES_<id>`) sconosciuta. Lista vuota o mappa assente = niente alfa.
- Chiave della tabella = `MAP_*` (`num | group << 8`), confrontata con
  `gSaveBlock1Ptr->location` (`GetOWEAlphaMapKey`).

## Nell'oggetto

- **Bit `alpha`** in `struct ObjectEvent` (era `padding`, byte 3 bit 6,
  `include/global.fieldmap.h`). `ClearObjectEvent` lo azzera: gli oggetti dei
  salvataggi vecchi leggono 0. Lo tolgono `OnOverworldWildEncounterDespawn`
  e `DespawnOWEOnBattleStart` (che fa `ClearObjectEvent`). `IsOWEAlpha()`.
- Comportamento: `MOVEMENT_TYPE_CHASE_PLAYER_OWE` e uno dei tre
  `sOWEAlphaBehaviors` scelto da `GetOWEAlphaBehavior()` per medaglie (16
  flag contati: 0-3 → 2, 4-6 → 4, 7+ → 7). **Vista e raggio uguali**
  (`viewDistance <= activeDistance` resta vero) e il raggio è anche l'udito
  della corsa: limitare solo la vista non servirebbe con AUTORUN. Con 2 la
  caccia finisce a 3 caselle. `OWE_GetBehaviorInfo` lo sceglie solo se il
  bit c'è **e** il movimento è quello della caccia; conta i flag a ogni
  chiamata (solo per l'alfa).
- **Non sparisce**: `noDespawn` (bit 7 del livello, come gli shiny). Il
  livello sta nei 7 bit bassi: con +10 (P10) resta ≤ 100.

## Tiro (`TryMakeOWEAlpha`, dopo `SetSpeciesInfoForOWE` nello spawn)

- Solo spawn generati, categoria `WILD` (niente roamer/Feebas/sciami), non
  shiny, a terra (`MetatileBehavior_IsLandWildEncounter`, mai in Surf), non
  Safari, OVERWORLD CATCH accesa, mappa con roster.
- **Uno per volta e uno per visita** (P24): `IsAnyOWEAlpha()` e
  `sOWEAlphaVisitMap` (mappa + 1, alzato allo spawn riuscito, azzerato da
  `UpdateOverworldWildEncounter` quando la mappa del giocatore cambia).
  EWRAM: dopo un riavvio la visita ricomincia (l'alfa salvato sulla mappa
  conta comunque per "uno per volta").
- Orario (P22): una specie della tabella esce solo se è nella tabella
  **dell'ora corrente** (`GetTimeOfDayForEncounters`); una che non è in
  nessuna tabella della mappa esce sempre. Nessuna disponibile = niente alfa.
- La specie cambia **prima** di `CheckCanLoadOWE`: un foglio che non entra
  in VRAM fa saltare lo spawn come per gli altri (niente assert).
- Debug: `Flags & Vars → Toggle Force Alpha` = `gOWEDebugForceAlpha`
  (EWRAM, non salvato) salta solo il 1 su 20, non le altre regole.

## Sprite più grande (`UpdateAlphaOWESprites`)

- Chiamata in `OverworldBasic` **subito prima di `BuildOamBuffer`**: lo
  sprite si ricrea a ogni rientro a schermo e il codice degli oggetti rimette
  i sottosprite; così è sempre l'ultima parola.
- Matrice OAM propria (`AllocOamMatrix`), modo `ST_OAM_AFFINE_DOUBLE`, scala
  1,5 (`0xAB`), `affineAnims` = tabella vuota con `affineAnimBeginning` a
  TRUE (il motore non tocca la matrice). **Sottosprite spenti**: le due metà
  32x16 scalate separatamente si staccherebbero. `centerToCornerVecY` alzato
  di un quarto dell'altezza: piedi sulla casella.
- **In modo affine non ci sono bit di flip**: est = matrice con `a` negativo,
  se `anims[ANIM_STD_FACE_EAST][0].frame.hFlip`.
- **`RemoveObjectEventInternal` libera la matrice** (`FreeSpriteOamMatrix`):
  `DestroySprite` non lo fa e sono 32. Senza matrice libera l'alfa resta
  della misura normale. Non toccare uno sprite in `ST_OAM_AFFINE_ERASE`
  (nuoto) o già affine (Poké Ball del follower).
- **Chi rimette `affineMode` a OFF fa perdere una matrice per frame**:
  `UpdateOWESwimSprites` lo faceva per ogni OWE fuori dall'acqua e in pochi
  secondi le 32 erano finite (alfa di misura normale). Ora annulla solo
  l'ERASE. Prova: `gOamMatrixAllocBitmap` resta `0b111` (0-1 riflessi,
  2 l'alfa) per tutta la sessione.

## Prove

Ricette (ROM di prova con teletrasporto e congelamento via RAM, notte con
`faketime`): `docs/claude/overworld-catch-history.md`, fase 12. Un alfa
aggressivo in un corridoio (Monte Argento 3F) tocca il giocatore in un paio
di secondi: per guardarlo congelare gli oggetti appena compare.
