# Piano: PokeRide (cavalcare i Pokémon della squadra)

**Stato (09/12): piano scritto, nessuna fase fatta.** Branch: `plan/pokeride`
(lo crea la prima `/next-phase` se manca, CLAUDE.md §10). Una fase per
sessione (§5). I fatti del §3 sono verificati, non vanno rifatti; la
ricerca (sorgente, cherry-pick di prova, specie, fonti degli sprite) sta in
[`docs/analysis/pokeride-research.md`](../analysis/pokeride-research.md).

## 1. Cosa si fa

Port del Ride System di [`silversisama/EE-Ride-System`](https://github.com/silversisama/EE-Ride-System)
(di pokabbie, Emerald Rogue; adattato da Aio Silver e Lucky Capybara).
Con un oggetto chiave, la **Ride Capsule**, il giocatore sale in sella a un
Pokémon della squadra e va più veloce (in base alla Velocità base); L/R
cambiano cavalcatura. Con le medaglie di **Kanto** si sbloccano, per le
specie che le hanno:

- **arrampicata**: salti i dislivelli anche in salita;
- **nuoto**: entri ed esci dall'acqua come con Surf (non le cascate, non Dive);
- **volo**: B per alzarti sulla mappa in cui sei (non è la MN Volo): passi
  sopra dislivelli, acqua e Pokémon selvatici visibili, ma NPC, Snorlax,
  massi e alberi continuano a bloccarti.

## 2. Decisioni prese

Dell'utente, 08-09/12.

- **Progressione a Kanto**, per dare qualcosa da sbloccare anche lì:
  | Capacità | Sblocco |
  | --- | --- |
  | Ride Capsule (solo cavalcare) | all'arrivo a Kanto |
  | Arrampicata | 2 medaglie di Kanto |
  | Nuoto | 4 medaglie di Kanto |
  | Volo | 8 medaglie di Kanto |
  Si contano le medaglie, non palestre precise: a Kanto l'ordine è libero.
- **Chi dà la Ride Capsule e dove: si decide più avanti.** Fino ad allora la
  dà solo il menu debug (fase 6 bloccata su questa decisione).
- **Volo con collisione verso gli oggetti attiva**: niente esenzione per
  NPC, oggetti delle MN e blocchi di trama (Snorlax di Aranciopoli, §3).
- **In volo i Pokémon selvatici visibili (OWE) non bloccano e non
  attaccano**: ci passi sopra. **A terra, in sella, come a piedi**: urtarne
  uno fa partire l'incontro.
- **Sprite di Gold e Kris in sella derivati da HnS**: busti ritagliati da
  `gold/walking_hns.png` e `kris/walking_hns.png`, palette loro. GS
  Chronicles scartata (§6).

## 3. Fatti verificati

**Sorgente** (`/home/user/silversisama/ee-ride-system`, clone di lettura;
una sessione nuova lo riclona con `git clone --depth 300
https://github.com/silversisama/ee-ride-system`): un commit, `dbca61f70`,
sopra expansion 1.15.0. Hasep è su 1.15.2.

**Conflitti** del cherry-pick su `master` `cc83c780`: 8 file, tutti
aggiunte vicine tranne `GetObjectObjectCollidesWith`
(`src/event_object_movement.c:7092`), dove Hasep chiama
`DespawnOWEDueToNPCCollision` e `TryTriggerOverworldWildEncounter`
(`src/wild_encounter_ow.c:1546`) e il Ride mette `PokeRide_IsRideCollisionExempt`.

**Cosa del branch va cambiato** (lettura del codice, non ancora provato):

1. **Dive spenta.** `gPlayerAvatar.flags` è `u8` con 8 bit usati
   (`include/global.fieldmap.h:355-362`); il branch dà il bit 4 a
   `PLAYER_AVATAR_FLAG_RIDING` e definisce `PLAYER_AVATAR_FLAG_UNDERWATER`
   come `(0)`, commentando le voci underwater di
   `sPlayerAvatarGfxToStateFlag`. Hasep ha Dive (`EventScript_UseDive` in
   `data/scripts/field_move_scripts_hns.inc:438`, sprite
   `GOLD_UNDERWATER_HNS`, opzione `autorunDive`). Soluzione: `flags` a
   **`u16`** con `RIDING` al bit 8. Prima di cambiare il tipo, cerca chi
   salva o confronta `flags` come byte (`grep -rn "gPlayerAvatar.flags"`).
   `sPlayerAvatarGfxToStateFlag.playerFlag` (`src/field_player_avatar.c:303`)
   va a `u16`, come nel branch, e l'array a 6 voci.
2. **Flag di sblocco.** Il branch usa `FLAG_SYS_POKERIDE_JUMP/SURF/FLY` in
   `flags.h`, accesi solo dal Cheat Start. In Hasep le medaglie di Kanto
   sono `FLAG_BADGE09_GET`…`FLAG_BADGE16_GET` (`include/constants/flags_hns.h:1286-1293`):
   Plumbeopoli 09, Celestopoli 10, Aranciopoli 11, Azzurropoli 12,
   Zafferanopoli 13, Fucsiapoli 14, Isole Spumarine 15, Smeraldopoli 16.
   `PokeRide_CanRideInvJumpLedge/Swim/Fly` (`pokeride.c:577-598`) leggono un
   contatore di quei flag: **niente flag nuovi, niente salvataggio**.
3. **ID dell'oggetto.** `ITEM_RIDE_CAPSULE = 874` collide con
   `ITEM_GB_PLAYER`. L'enum di Hasep è implicito: si mette **in coda dopo
   `ITEM_TCLONER`** (`include/constants/items.h:1088`, stesso motivo di
   `ITEM_CANDY_JAR`). Descrizione vera (nel branch è `???`).
4. **Uova cavalcabili.** `IsValidMonToRideNow` (`pokeride.c:134`) legge
   `MON_DATA_SPECIES`: va `MON_DATA_SPECIES_OR_EGG` (o `MON_DATA_IS_EGG`).
   Decidere anche se un Pokémon esausto si può cavalcare (proposta: no).
5. **Sprite non creato.** `CreateObjectGraphicsSpriteInObjectEventSpace`
   (`pokeride.c:175`) restituisce `MAX_SPRITES` (64) se fallisce, e
   `UpdateRideMonSprites` (`pokeride.c:505-516`) lo salva in `monSpriteId`,
   che confronta solo con `SPRITE_NONE` (0xFF): scrive su `gSprites[64]`
   ogni frame. Con `OW_GFX_COMPRESS` ogni oggetto tiene in VRAM tutto il
   foglio (Safari: 10 tile libere, CLAUDE.md §6). Va gestito: niente
   sella se lo sprite non si crea. Niente `AGB_ASSERT`/`assertf` su stati
   raggiungibili (`make hns` mostra la schermata blu).
6. **Collisione in volo.** `PokeRide_IsRideCollisionExempt`
   (`pokeride.c:638`) esenta il giocatore da **tutti** gli oggetti. Va
   ristretto agli OWE (§2). Il caso di prova: lo Snorlax di Aranciopoli è un
   oggetto (`LOCALID_VERMILION_SNORLAX`, `data/maps/VermilionCity_hns/map.json:34`).
7. **Sprite del giocatore.** Il branch ha solo Brendan, May, Red e Leaf;
   `PLAYER_AVATAR_GFX_*` di Hasep scelgono `GOLD_*_HNS`/`KRIS_*_HNS` con
   `IS_HNS` (`include/constants/event_objects.h:7-16`). Servono
   `OBJ_EVENT_GFX_GOLD_RIDING_HNS` e `KRIS_RIDING_HNS` (oggi
   `NUM_OBJ_EVENT_GFX` = 548). Dei 9 riquadri il Ride usa solo 0, 1, 2
   (`sPicTable_BrendanRiding`).
8. **Salvataggio.** Il branch mette `struct PokeRide` (`u16 monGfxId`,
   `u16 desiredMonGfxId`, 7 bit di volo: 6 byte) in coda a SaveBlock3 e la
   riscrive a ogni frame (`SavePokeRideData`), così ricaricando sei ancora in
   sella. Va con `STATIC_ASSERT` sull'offset in `src/save.c` e un passo
   `saveVersion < 18` in `LoadGameSave()` (l'ultimo è il 17, `src/save.c:1181`)
   che la azzera: zero = a piedi. Azzerata anche in `NewGameInitData`, che
   in Hasep azzera già SaveBlock3 (`save.md`).
9. **Debug.** Il branch aggiunge al Cheat Start `additem`, i tre flag e tre
   `givemon`: in Hasep basta una voce del menu debug che dia la Capsule.
10. Gli `overworld.png` dei Pokémon sono gli stessi dei due repo: gli
    spostamenti di `pokeride_info.h` si tengono.

## 4. Spazio misurato

Build `make hns` del 09/12 su `master` `cc83c780`, ROM misurata fino al
padding `0xFF` come in `build.yml`; save da `nm -S pokehns.elf`.

| | Usato | Limite | Libero |
| --- | --- | --- | --- |
| ROM | 31 971 668 B (95,28%) | 32 MB (avviso CI dal 98%) | 1 582 764 B |
| SaveBlock1 | 15 760 B | 15 872 | 112 B |
| SaveBlock2 | 3 892 B | 3 968 | 76 B |
| SaveBlock3 | 104 B | 116 (`SaveBlock3FitsFirstChunk`) | 12 B |

SaveBlock3: `gSaveblock3` è 0x68 senza ASLR; l'ultimo campo è
`unownLettersCaught` all'offset 100. `struct PokeRide` (6 byte, allineata a
2) entra all'offset 104 e lascia **6 byte**: dopo questo piano SaveBlock3 è
quasi pieno, va scritto nella regola `save.md` (fase 5).

Costo atteso del Ride: `sPokeRideInfo[NUM_SPECIES]` = 13 byte × 1 693 ≈
22 KB, più il codice e 2 fogli 144×32 (~2,3 KB ciascuno). La fase 1 misura
quello vero.

## 5. Fasi

Ogni fase su un branch staccato da `plan/pokeride`, PR verso
`plan/pokeride`. Nessuna fase richiede il `.srm` dell'utente: il `.sav` "di
prima" si crea in emulatore con la ROM di `master`.

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Fondamenta**: cherry-pick di `dbca61f70` con i conflitti risolti (OWE a terra come oggi), `flags` a `u16` senza spegnere Dive (§3.1), Capsule in coda all'enum (§3.3), salvataggio con assert e passo 18 (§3.8), uova ed esausti (§3.4), sprite che non si crea (§3.5), voce debug (§3.9). Sprite del giocatore provvisori: quelli di Brendan/May con la palette di Gold/Kris | **Opus 5.5** | build verde con la misura della ROM; in emulatore: sali e scendi, L/R, un `.sav` di `master` carica a piedi, salva e ricarica in sella; Dive ancora funzionante (debug warp su una mappa con immersione) |
| 2 | **Regole di gioco**: sblocchi dal conteggio delle medaglie 09-16 (§3.2), volo che si scontra con ogni oggetto tranne gli OWE (§3.6), OWE in volo senza incontro, a terra con incontro | **Opus 5.5** | in emulatore, con medaglie date dal debug: 1 medaglia niente salita, 2 sì; 3 niente acqua, 4 sì; 7 niente volo, 8 sì; in volo lo Snorlax di Aranciopoli blocca; un OWE sorvolato senza lotta, urtato a terra con lotta |
| 3 | **Sprite di Gold e Kris in sella**: busti dai riquadri 0-2 di `walking_hns.png`, stessa palette; `OBJ_EVENT_GFX_*_RIDING_HNS`, `spritesheet_rules.mk`; controllo degli spostamenti su 3-4 cavalcature (piccola, grande, volante) | **Sonnet 5.5** | indici contati sul `.4bpp` (solo entry già usate da Gold/Kris); screenshot ×2 nelle quattro direzioni, maschio e femmina, a terra, in acqua, in volo; i pixel misurati, niente busto che fluttua o si stacca |
| 4 | **Prove di robustezza**: Safari e mappe piene di oggetti (VRAM), warp con porte, frecce e scale mentre cavalchi e voli, pista ciclabile e binari, ghiaccio e riflessi, seguace che sparisce e torna, Pokémon seguace NPC, lotta e ritorno in mappa, cambio squadra dal PC mentre sei in sella | **Sonnet 5.5** | ogni caso provato e scritto nel piano (screenshot); i rotti corretti o registrati come aperti per la fase 7 |
| 5 | **Documentazione**: `CHANGELOG.md`, regola nuova `.claude/rules/pokeride.md` (con `paths:`) e riga nell'indice del CLAUDE.md §7, `docs/INDEX.md`, credits a pokabbie, Aio Silver e Lucky Capybara, FAQ dei giocatori in `docs/plus/` | **Haiku 5.5** | testi riletti contro il codice |
| 6 | **Chi dà la Ride Capsule** (bloccata: decisione dell'utente, §2): script e testi dove l'utente sceglie | **Sonnet 5.5** | la Capsule si ottiene giocando, con un salvataggio all'arrivo a Kanto |
| 7 | **Revisione finale**: `/code-review` medio sull'intero diff, punti aperti delle fasi 1-4 provati in emulatore, poi `/pr-review` della PR `plan/pokeride` → `master` | **Opus 5.5** | build verde, ogni punto aperto provato o corretto (o motivato), ROM consegnata zippata |

## 6. Scartato, e perché

- **Sprite da Pokémon GS Chronicles** (Ruki Studio): ha i PokeRide, ma non
  ho trovato una release pubblica delle risorse; servirebbe il permesso
  degli autori, e gli sprite non si estraggono da una ROM.
- **Disegnare pose nuove da seduto**: migliori, ma è pixel art; i busti
  derivati si possono sostituire in seguito senza toccare il codice.
- **Rubare il bit di `UNDERWATER`** come fa il branch: spegne Dive (§3.1).
- **Tre flag di sistema per gli sblocchi**: le medaglie bastano e non
  costano salvataggio (§3.2).
- **Volo esente da ogni collisione**, come nel branch: scavalca Snorlax,
  massi, alberi e blocchi di trama (§2).
