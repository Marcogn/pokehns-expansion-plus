---
paths:
  - "src/wild_encounter_ow.c"
  - "src/field_effect_helpers.c"
  - "src/surfable.c"
  - "tools/alpha_roster.py"
  - "src/data/pokemon/owe_alpha_roster.h"
  - "docs/plans/alpha-roster/**"
---

# Pokémon alfa sulla mappa (piano `overworld-catch`, fasi 12-14)

Piano e decisioni (D23, P9-P12, P22-P24): `docs/plans/overworld-catch.md`.
OWE in generale: `overworld_encounters.md`; lancio: `overworld_catch.md`.

## Dati

- **Roster**: `docs/plans/alpha-roster/roster.json` → `tools/alpha_roster.py`
  → `src/data/pokemon/owe_alpha_roster.h` (nel git, **si rilancia a mano**):
  `sOWEAlphaRoster` (terra, `maps`) e `sOWEAlphaRosterWater` (acqua,
  `water`, P25). Fallisce su mappa o specie sconosciuta. Lista vuota o
  mappa assente = niente alfa. Dopo un cambio rilanciare anche
  `tools/faq_alphas.py` (tabelle della FAQ, da `data.json`).
- Chiave della tabella = `MAP_*` (`num | group << 8`), confrontata con
  `gSaveBlock1Ptr->location` (`GetOWEAlphaMapKey`).

## Nell'oggetto

- **Bit `alpha`** in `struct ObjectEvent` (era `padding`, byte 3 bit 6):
  `ClearObjectEvent` lo azzera (salvataggi vecchi: 0), lo tolgono
  `OnOverworldWildEncounterDespawn` e `DespawnOWEOnBattleStart`. `IsOWEAlpha()`.
- Comportamento: `MOVEMENT_TYPE_CHASE_PLAYER_OWE` e uno dei tre
  `sOWEAlphaBehaviors` scelto da `GetOWEAlphaBehavior()` per medaglie (16
  flag contati: 0-3 → 2, 4-6 → 4, 7+ → 7). **Vista e raggio uguali**
  (`viewDistance <= activeDistance`); il raggio è anche l'udito della corsa.
  `OWE_GetBehaviorInfo` lo sceglie solo con il bit **e** il movimento di caccia.
- **Non sparisce**: `noDespawn` (bit 7 del livello, come gli shiny). Il
  livello sta nei 7 bit bassi: con +10 (P10) resta ≤ 100.

## Tiro (`TryMakeOWEAlpha`, dopo `SetSpeciesInfoForOWE` nello spawn)

- Solo spawn generati, categoria `WILD` (niente roamer/Feebas/sciami), non
  Safari, OVERWORLD CATCH accesa, mappa con roster del tipo; shiny sì (sta
  nella grafica dell'oggetto, `CreateMonFromOWE` lo legge da lì).
  Tipo = Surf del giocatore (`ShouldSpawnWaterOWE`) **più** il tile.
  **`ShouldSpawnWaterOWE()` è una maschera (Surf = 8)**: va normalizzata
  (`? TRUE : FALSE`), se no nascevano due alfa d'acqua insieme.
- **Uno per volta e uno per visita** (P24), **per tipo** (P25):
  `IsAnyOWEAlpha(water)` (tipo dal tile dell'alfa: gli OWE non passano fra
  terra e acqua, `WE_OWE_RESTRICT_METATILE`) e `sOWEAlphaVisitMap[2]` (mappa
  + 1, alzato allo spawn riuscito, azzerati da
  `UpdateOverworldWildEncounter` al cambio di mappa). EWRAM: dopo un
  riavvio la visita ricomincia (l'alfa salvato conta per "uno per volta").
- Orario (P22): solo specie della tabella **dell'ora corrente** (in acqua
  surf **e pesca**, ognuna con la sua ora); fuori da ogni tabella: sempre.
- La specie cambia **prima** di `CheckCanLoadOWE` (foglio fuori VRAM: lo
  spawn salta, niente assert).
- Debug: `Toggle Force Alpha` = `gOWEDebugForceAlpha` (EWRAM) salta solo il
  1 su 20. La ricerca DexNav lascia l'alfa (`WILD_KEEP_ALPHA`, utente 07/12).

## Sprite più grande (`UpdateAlphaOWESprites`)

- Chiamata in `OverworldBasic` **subito prima di `BuildOamBuffer`**: lo
  sprite si ricrea e i sottosprite tornano; così ha l'ultima parola.
- Matrice OAM propria (`AllocOamMatrix`), modo `ST_OAM_AFFINE_DOUBLE`, scala
  1,5 (`0xAB`), `affineAnims` = tabella vuota con `affineAnimBeginning` a
  TRUE (il motore non tocca la matrice). **Sottosprite spenti**: le due metà
  32x16 scalate separatamente si staccherebbero. `centerToCornerVecY` alzato
  di un quarto dell'altezza: piedi sulla casella.
- **Tagliato dalle caselle vicine** (#175, si lascia, utente 11/12): BG1
  copre gli oggetti; priorità 1 lo metterebbe sopra tetti e chiome.
- **In modo affine non ci sono bit di flip**: est = matrice con `a` negativo,
  se `anims[ANIM_STD_FACE_EAST][0].frame.hFlip`.
- **`RemoveObjectEventInternal` libera la matrice** (`FreeSpriteOamMatrix`,
  `DestroySprite` no; sono 32). Senza matrice libera: misura normale. Non toccare uno sprite in `ST_OAM_AFFINE_ERASE`
  (nuoto) o già affine (Poké Ball del follower).
- **In acqua** l'oggetto è in ERASE sotto lo sprite da nuoto (32x32): cresce
  quello (`GetOWESwimSprite`, `ScaleAlphaSprite`). `DestroyOWESwimSprite`
  ne libera la matrice; `SpriteCB_OWESwim` libera quella dell'oggetto prima
  dell'ERASE. Senza sprite da nuoto (Magikarp, Golbat…) cresce il normale.
- **Chi rimette `affineMode` a OFF perde una matrice per frame** (le 32
  finite in pochi secondi): si annulla solo l'ERASE. Matrici 0-1 = riflessi.

## In lotta e catturato (fase 13)

- **Bit nel Pokémon**: `BoxPokemon.isAlpha` (ex `unused_13`, byte 0x13 bit 7,
  **in chiaro**: checksum invariato). `MON_DATA_IS_ALPHA` sta **prima** di `MON_DATA_ENCRYPT_SEPARATOR`
  (dopo, un `case` del ramo in chiaro non verrebbe mai letto). Shedinja lo
  azzera (`CreateShedinja`).
- **Un solo punto**: `CreateMonFromOWE` chiama `MakeMonAlpha` se
  `IsOWEAlpha(owe)`: vale per lotta (`gEnemyParty[0]`) e lancio. Bit, abilità
  nascosta solo se lo slot 2 della specie non è vuoto, mossa P14 da
  `GetBoxMonEggMoves`, se no `GetBoxMonTutorMoves` (liste del ricorda mosse
  senza i flag pagati), in uno slot libero o al posto della quarta.
- **P13**: `StartWildBattleWithOWE` riempie `gQueuedStatBoosts[1]` (5 stat
  +1) come `settotemboost`: un messaggio e un'animazione (#109, #169,
  `battle_messages.md`).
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
  ombra 5: indici contati sul `.4bpp`), in (172,49), lungo la diagonale; la stella è in (158,38). Tag tile 30008: **30007 è
  già `TAG_FRIENDSHIP_ICON`** (col 30007 compariva il cuore). Distrutto prima
  della stella: `DestroySpriteAndFreeResources` libera la palette comune.
- **Follower** (`UpdateAlphaFollowerSprite`): grande se il primo vivo è alfa
  della stessa specie, visibile e **non** in `ENTER/EXIT_POKEBALL` (single
  da `SendFollowerIntoPokeball` e dall'uscita, held da porte e Surf): quelle
  allocano la loro matrice in NORMAL. DOUBLE sul follower è solo nostro: se
  non deve essere grande, `UnscaleAlphaSprite` (anche per la cavalcatura):
  fuori dal modo affine i bit 3-4 di `matrixNum` sono i flip, quindi va
  azzerato e rimesso il flip del frame (con la 9 un frame specchiato a ogni
  rientro nella Ball).
- **ALPHA SIZE** (`ArePartyAlphasBig`, `ExtraOptions` bit 2, 0 = BIG):
  NORMAL rimette a misura follower, Surf e PokeRide; gli alfa selvatici
  restano 1,5x.
- **PokeRide** (`UpdateAlphaRideMonSprite`, `pokeride.c`): alzato di un
  quarto come i selvatici; il cavaliere si sposta di metà della sua
  distanza dalla cavalcatura più il quarto (se no era coperto).
- **Ombra** (`UpdateShadowFieldEffect`) e **riflesso** (NORMAL) prendono il
  `centerToCornerVecY` non scalato (se no 24 e 16 px fuori posto).
- **Surf** (`UpdateAlphaSurfMonSprites`, `surfable.c`): alfa nello slot di
  `VAR_SURF_MON_SLOT` = cavalcatura e overlay a 1,5x, una matrice ciascuno,
  **senza alzare** (la schiena coprirebbe il giocatore). Chi distrugge la
  cavalcatura libera la matrice. Il blob senza sprite resta com'è.
- **PC** (#165, `CreateAlphaMarkSprite`): lo stesso 8x8 in alto a sinistra
  del riquadro dell'immagine, (14,22). Niente palette propria (il box ne
  carica fino a 15): palette 1 delle icone, nibble 4→13 e 5→15.

## Prove

Matrici (`gOamMatrixAllocBitmap`): `overworld-catch-history.md`, fasi 12-15. Un alfa aggressivo in
un corridoio tocca il giocatore in pochi secondi: congelarlo.
