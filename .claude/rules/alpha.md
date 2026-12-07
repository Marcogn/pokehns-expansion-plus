---
paths:
  - "src/wild_encounter_ow.c"
  - "src/field_effect_helpers.c"
  - "tools/alpha_roster.py"
  - "src/data/pokemon/owe_alpha_roster.h"
  - "docs/plans/alpha-roster/**"
---

# Pokémon alfa sulla mappa (piano `overworld-catch`, fasi 12-14)

Piano e decisioni (D23, P9-P12, P22-P24): [`docs/plans/overworld-catch.md`](../../docs/plans/overworld-catch.md).
OWE in generale: `overworld_encounters.md`; lancio: `overworld_catch.md`.

## Dati

- **Roster**: `docs/plans/alpha-roster/roster.json` → `tools/alpha_roster.py`
  → `src/data/pokemon/owe_alpha_roster.h` (nel git, **si rilancia a mano**):
  `sOWEAlphaRoster` (terra, chiave `maps`) e `sOWEAlphaRosterWater` (acqua,
  chiave `water`, P25).
  Lo script fallisce su mappa (`MAP_<id>_HNS` in un `map.json`) o specie
  (`SPECIES_<id>`) sconosciuta. Lista vuota o mappa assente = niente alfa.
- Chiave della tabella = `MAP_*` (`num | group << 8`), confrontata con
  `gSaveBlock1Ptr->location` (`GetOWEAlphaMapKey`).

## Nell'oggetto

- **Bit `alpha`** in `struct ObjectEvent` (era `padding`, byte 3 bit 6):
  `ClearObjectEvent` lo azzera (salvataggi vecchi: 0), lo tolgono
  `OnOverworldWildEncounterDespawn` e `DespawnOWEOnBattleStart`. `IsOWEAlpha()`.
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
  Safari (shiny sì: lo shiny sta nella grafica dell'oggetto e resta col
  cambio di specie, `CreateMonFromOWE` lo legge da lì), OVERWORLD CATCH accesa, mappa con roster del tipo.
  Tipo = Surf del giocatore (`ShouldSpawnWaterOWE`) **più** il tile.
  **`ShouldSpawnWaterOWE()` è una maschera (Surf = 8)**: come indice o in un
  confronto con un `bool32` va normalizzata (`? TRUE : FALSE`); dimenticarlo
  ha fatto nascere due alfa d'acqua insieme.
- **Uno per volta e uno per visita** (P24), **per tipo** (P25):
  `IsAnyOWEAlpha(water)` (tipo dal tile dell'alfa: gli OWE non passano fra
  terra e acqua, `WE_OWE_RESTRICT_METATILE`) e `sOWEAlphaVisitMap[2]` (mappa
  + 1, alzato allo spawn riuscito, azzerati da
  `UpdateOverworldWildEncounter` quando la mappa del giocatore cambia).
  EWRAM: dopo un riavvio la visita ricomincia (l'alfa salvato sulla mappa
  conta comunque per "uno per volta").
- Orario (P22): una specie della tabella esce solo se è nella tabella
  **dell'ora corrente** (`GetTimeOfDayForEncounters`); in acqua contano surf
  **e pesca** (`WILD_AREA_FISHING`); una che non è in nessuna tabella della
  mappa esce sempre. Nessuna disponibile = niente alfa.
- La specie cambia **prima** di `CheckCanLoadOWE`: un foglio che non entra
  in VRAM fa saltare lo spawn come per gli altri (niente assert).
- Debug: `Toggle Force Alpha` = `gOWEDebugForceAlpha` (EWRAM) salta solo il
  1 su 20. La ricerca DexNav lascia l'alfa (`WILD_KEEP_ALPHA`, utente 07/12).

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
- **In acqua** l'oggetto è in ERASE sotto lo sprite da nuoto (32x32): cresce
  quello (`GetOWESwimSprite`, `ScaleAlphaSprite`). `DestroyOWESwimSprite`
  ne libera la matrice; `SpriteCB_OWESwim` libera quella dell'oggetto prima
  dell'ERASE (scriverci sopra la perderebbe). Senza sprite da nuoto
  (Magikarp, Grimer, Muk, Golbat) cresce lo sprite normale.
- **Chi rimette `affineMode` a OFF fa perdere una matrice per frame**
  (`UpdateOWESwimSprites` lo faceva: le 32 finite in pochi secondi). Ora
  annulla solo l'ERASE. Matrici 0-1 = riflessi.

## In lotta e catturato (fase 13)

- **Bit nel Pokémon**: `BoxPokemon.isAlpha` (era `unused_13`, byte 0x13 bit 7
  dell'intestazione, **fuori dalle sottostrutture cifrate**: il checksum non
  cambia). `MON_DATA_IS_ALPHA` sta **prima** di `MON_DATA_ENCRYPT_SEPARATOR`
  (i campi dopo passano dal ramo cifrato e un `case` nel ramo in chiaro non
  verrebbe mai letto). A 0 nei 128 Pokémon del `.sav` dell'utente (07/12).
  Shedinja lo azzera (`CreateShedinja`).
- **Un solo punto**: `CreateMonFromOWE` chiama `MakeMonAlpha` se
  `IsOWEAlpha(owe)`: vale per lotta (`gEnemyParty[0]`) e lancio. Bit, abilità
  nascosta solo se lo slot 2 della specie non è vuoto, mossa P14 da
  `GetBoxMonEggMoves`, altrimenti `GetBoxMonTutorMoves` (`move_relearner.c`,
  le stesse liste del ricorda mosse **senza** i flag pagati), in uno slot
  libero o al posto della quarta. Usa `Random()`.
- **P13**: `StartWildBattleWithOWE` riempie `gQueuedStatBoosts[1]` (5
  statistiche +1, bit `0x80`) come `settotemboost`, letta da
  `FIRST_TURN_EVENTS_TOTEM_BOOST`. Un messaggio per statistica (batch di SG:
  issue #109).
- **P11**: `IsAlphaCatchable(level)` = `level <= GetLevelScalingCap() +
  {0, 8, 12}` per 0-3 / 4-6 / 7+ medaglie (le 16, `CountAlphaBadges`), sempre
  con `FLAG_IS_CHAMPION`. **In lotta** `BALL_THROW_UNABLE_ALPHA` in
  `GetBallThrowableState` (`item_use.c`): la Ball non esce dalla borsa e
  l'indicatore R della Ball rapida sparisce (`CanThrowBall`). **Nel lancio**
  il controllo è in `ResolveImpact` **dopo** `CreateMonFromOWE`, non alla
  pressione di R (la Ball vola, P15): rimbalzo, `ForceOWEToNoticePlayer`,
  foglietto `alphaRefused` (`AddBanner`), `StartBallFall` (torna in borsa).
- ARCEUS FORMULAS: `CaptureParams.isAlpha` = rango +4.

## Visibile (fase 14)

- **Riassunto**: `alpha_icon.png` 8x8 nella struct della stella shiny
  (`ShinyStarObjData.alphaSprite`), stessa palette `heart.gbapal` (rosso 4,
  ombra 5: indici contati sul `.4bpp`), in (12,37). Tag tile 30008: **30007 è
  già `TAG_FRIENDSHIP_ICON`** (col 30007 compariva il cuore). Distrutto prima
  della stella: `DestroySpriteAndFreeResources` libera la palette comune.
- **Follower** (`UpdateAlphaFollowerSprite`): grande se il primo vivo è alfa
  della stessa specie, visibile e **non** in `ENTER/EXIT_POKEBALL` (single
  da `SendFollowerIntoPokeball` e dall'uscita, held da porte e Surf): quelle
  allocano la loro matrice in NORMAL. DOUBLE sul follower è solo nostro: se
  non deve essere grande, matrice liberata e vettori rimessi.
- **Ombra**: `UpdateShadowFieldEffect` usa `centerToCornerVecY`; per uno
  sprite DOUBLE prende quello non scalato (era 24 px sotto un 32x32).
  Così anche il **riflesso** (`UpdateObjectReflectionSprite`, resta NORMAL a
  misura normale): coi vettori DOUBLE finiva 16 px in alto a sinistra.
- Prova delle matrici: `gOamMatrixAllocBitmap` 0b111 col follower alfa,
  0b011 dentro la Ball, stabile dopo lanci e porte.

## Prove

Ricette: `docs/claude/overworld-catch-history.md`, fasi 12-14. Un alfa
aggressivo in un corridoio tocca il giocatore in pochi secondi: congelarlo.
