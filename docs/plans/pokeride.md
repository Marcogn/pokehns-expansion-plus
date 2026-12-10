# Piano: PokeRide (cavalcare i Pokémon della squadra)

**Stato (10/12): fasi 1-4 e 6-8 fatte (§5.1-5.4, 5.6-5.8); review della PR di chiusura #154 fatta, 5 correzioni e ROM provata in emulatore (§5.9). Resta: merge della PR delle correzioni in `plan/pokeride`, CI verde su #154, merge di #154 in `master` con merge commit. Non esiste la 5: la documentazione è passata in fondo come 8 (decisione dell'utente, 09/12).** Branch:
`plan/pokeride` (CLAUDE.md §10). Una fase per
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
- **nuoto**: entri ed esci dall'acqua come con Surf (non Dive); le cascate sì,
  con Cascata in squadra (decisione dell'utente del 09/12, §5.7);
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
  dà solo il menu debug. **Proposta dell'utente (09/12), da chiudere nella fase 6**: un
  assistente del Professor Oak, che poi si rivede ad Alola e fa da anticipazione
  ("sneak peek"). Da decidere lì: chi è, dove e quando lo si incontra a Kanto, se
  dà la Capsule con una scena breve o con una missione, i testi, e se ad Alola
  compare davvero (verificare nel codice: `MelemeleIsle_hns` cita già Oak).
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
quasi pieno, va scritto nella regola `save.md` (fase 8).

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
| 6 | **Decisioni e Ride Capsule** (con l'utente, decide tutto): chi dà la Capsule e dove (proposta: assistente di Oak, §2), come si presenta, testi; poi ciò che è rimasto aperto dalla fase 4: cavaliere nascosto davanti a Steelix/Snorlax/Charizard/Pidgeot, sella sul ghiaccio, cosa fare di Taglio/Forza in sella. Poi script, testi e codice delle scelte | **Sonnet 5.5** | decisioni scritte nel piano; la Capsule si ottiene giocando, con un salvataggio all'arrivo a Kanto; il resto fatto o rimandato per iscritto |
| 7 | **Chiusura di tutto**: `/code-review` medio sull'intero diff, punti aperti delle fasi 1-6 provati in emulatore (Taglio, Forza e le altre mosse da campo in sella, con un salvataggio vero), poi `/pr-review` della PR `plan/pokeride` → `master` | **Opus 5.5** | build verde, ogni punto aperto provato o corretto (o motivato), ROM consegnata zippata |
| 8 | **Documentazione finale**, con tutte le decisioni: `CHANGELOG.md`, regola `.claude/rules/pokeride.md` riletta, riga nell'indice del CLAUDE.md §7, `docs/INDEX.md`, credits a pokabbie, Aio Silver e Lucky Capybara, FAQ dei giocatori in `docs/plus/` (anche chi dà la Capsule e come si sbloccano le capacità), `docs/plus/SOULGOLD_PORT_REPORT.md` se serve | **Haiku 5.5** | testi riletti contro il codice; ogni decisione della fase 6 compare |

### 5.1 Fase 1, com'è stata fatta (09/12)

Trappole e invarianti in `.claude/rules/pokeride.md` (nuova); salvataggio in
`save.md` e `docs/claude/save-history.md`.

- **Cherry-pick** di `dbca61f70` con i conflitti risolti. Tenuti di Hasep:
  README, `debug.inc` (niente Cheat Start), `flags.h` (niente flag nuovi),
  `main.c`. In `GetObjectObjectCollidesWith` l'esenzione del Ride sta **dopo**
  `DespawnOWEDueToNPCCollision` e **prima** di `TryTriggerOverworldWildEncounter`
  (oggi vale solo in volo, che non si sblocca ancora: a terra gli OWE come prima).
- **`flags` a `u16`, `RIDING` al bit 8**, Dive intatta (§3.1). Tre cose non
  previste dal piano: (1) `TestPlayerAvatarFlags` restituiva la maschera e
  0x100 in un `bool8` è 0: il Pokémon non compariva mai (trovato in emulatore,
  `flags` 0x120 con `isActive` 0); ora restituisce `!= 0`. (2) La tabella delle
  transizioni è per bit: la voce del Ride sta in `[8]`. (3) `struct
  PlayerAvatar`: `transitionFlags` spostato in coda perché il fork di
  PokeDaisy legge +5 e +7 (`STATIC_ASSERT` in `hasep_symbols.c`).
- **Sprite del giocatore provvisori**: `gold/riding_hns.png` e
  `kris/riding_hns.png` sono i `riding.png` di Brendan e May, con la palette di
  Gold/Kris (colori sbagliati, magenta: atteso). ID 548-549. Brendan, May, Red e
  Leaf in sella non portati.
- **Ride Capsule** in coda dopo `ITEM_TCLONER`, nome `RIDE CAPSULE`, descrizione
  vera, icona dell'Ability Capsule come upstream. Voce debug `Give X… → Ride
  Capsule`.
- **Salvataggio**: `pokeRide` a SB3 +104, `STATIC_ASSERT`, passo `< 18`. La
  struct è 8 byte con l'arrotondamento: SB3 112/116, **restano 4 byte** (il piano
  ne stimava 6).
- **Uova ed esausti** non si cavalcano. **Sprite che non si crea**: si scende al
  prossimo input. **Tutti gli `AGB_ASSERT` tolti** (in `make hns` sono vivi).
- **L/R in sella cambiano cavalcatura e non lanciano**: in Hasep R lancia la
  Ball e L apre il pannello; scelta dell'utente (09/12).
- Sblocchi (`PokeRide_CanRide*`) a `FALSE` con un `TODO` per la fase 2.

**Spazio**: ROM 32 007 892 B (95,39%, +36 224 B sulla misura del §4),
SaveBlock3 0x70.

**Verifiche** (mGBA headless, RAM letta dallo stub GDB):

- `.sav` di `master` `a463cdc1` (nuova partita, Percorso 29, versione 17) con
  i byte di SB3 104-111 sporcati a `A5`: carica a piedi; risalvato è versione
  18 con quei byte a zero.
- Capsule dalla borsa e da Select: sale su Arcanine, si muove nelle quattro
  direzioni (veloce), R → Rapidash (0x504E), L → Arcanine, niente pannello né
  Ball. Salvato in sella su Rapidash, ricaricato: in sella. Sceso con la Capsule.
- Squadra a 0 PS: non sale. Solo Rapidash con PS: sale su Rapidash saltando
  Arcanine. Uovo di Arcanine (12 PS) con il resto esausto: non sale. **Senza il
  controllo** (ROM usa-e-getta): sale su Arcanine esausto e con R sull'uovo
  (indice 3, grafica 0x403B).
- Dive: nessuna mappa di HnS ha connessioni `dive`, e il warp di debug sulle
  mappe sottomarine di Hoenn manda in crash anche `master` (`01D001D0`,
  `emulator.md`). ROM usa-e-getta che chiama
  `SetPlayerAvatarTransitionFlags(UNDERWATER)`: `flags` 0x30, grafica 531
  (`GOLD_UNDERWATER_HNS`), sprite del sub a schermo. Con il bit di upstream
  (`UNDERWATER` = 0) la transizione sarebbe vuota.
- Sprite forzato a fallire (ROM usa-e-getta): niente blocco, si scende subito
  (`flags` 0x21), si cammina, il seguace torna.

**Handoff per la fase 2 (Opus 5.5)**

- Gli sblocchi sono in `PokeRide_CanRideInvJumpLedge/Swim/Fly` (`TODO(pokeride
  phase 2)`): contare `FLAG_BADGE09_GET`…`16`.
- `PokeRide_IsRideCollisionExempt` esenta ancora **tutti** gli oggetti in volo:
  restringerlo agli OWE. Il gancio è già nel posto giusto (dopo il despawn,
  prima del tiro dell'incontro).
- Per la prova: `.sav` di partenza = nuova partita sul Percorso 29 (`ride.sav`
  della sessione non c'è più); Pokémon con `Give X → Pokémon (Basic)`,
  medaglie con `Flags & Vars`. Volanti: Pidgeot (18) ha `CAN_FLY`.
- In sella il busto è a volte coperto dal Pokémon di lato (ordine degli
  sprite): roba della fase 3. Il seguace sparisce montando e torna scendendo.
- Da provare nella fase 4: warp in sella (probabilmente fa scendere), cambio
  squadra dal PC mentre la cavalcatura non è più in squadra.

### 5.2 Fase 2, com'è stata fatta (09/12)

Trappole in `.claude/rules/pokeride.md`.

- **Sblocchi**: `CountPokeRideBadges()` (`src/pokeride.c`) conta
  `FLAG_BADGE09_GET`…`16`; salita da 2, nuoto da 4, volo da 8
  (`POKERIDE_BADGES_*`). Prima si guarda la specie, poi le medaglie. Fuori da
  HnS (build che oggi non compilano) conta le 8 medaglie della regione.
  Niente flag nuovi, niente salvataggio.
- **Volo**: `PokeRide_IsRideCollisionExempt` esenta solo la coppia
  giocatore-OWE (`IsOverworldWildEncounter(…, OWE_ANY)`), nei due sensi (il
  giocatore che si muove sull'OWE e l'OWE che si muove sul giocatore). Il
  gancio sta già prima di `TryTriggerOverworldWildEncounter`: esente vuol dire
  niente lotta. Il resto (NPC, Snorlax, oggetti invisibili) blocca come a
  terra. Atterrare sopra un OWE era già rifiutato (`CheckForPlayerLandingCollision`).

**Spazio**: ROM 32 008 276 B (95,39%, +384 B sulla fase 1).

**Verifiche** (mGBA headless; ROM usa-e-getta con un byte di trucchi letto
da `PokeRide_ProcessInput`: squadra di una specie, medaglie 09-16, warp,
sali/scendi come la Capsule, OWE congelato davanti al giocatore; partita
nuova salvata sul Percorso 29):

- **Salita** (Venusaur, Percorso 29, dislivello a (15,14)): 1 medaglia, da
  (15,15) verso nord resta fermo; 2 medaglie, salta a (15,13).
- **Nuoto** (Blastoise, Aranciopoli, riva a (32,24)): 3 medaglie resta a
  riva; 4 medaglie entra in acqua (elevazione 1) e nuota fino a (28,24).
- **Volo** (Pidgeot, Aranciopoli, (61,12) sopra lo Snorlax a (61,13)): 7
  medaglie, B non decolla (`flyingState` 0); 8 medaglie decolla (altezza 12).
  In volo verso sud lo Snorlax blocca, a est e ovest bloccano i quattro
  oggetti invisibili che lo circondano. **Controprova** con la regola di
  upstream (interruttore nella ROM di prova): in volo si passa sopra lo
  Snorlax, fino a (61,13).
- **OWE**: in volo, un Hoppip congelato a (20,20) sorvolato da (20,19) a
  (20,21), niente lotta. Atterrato, verso l'Hoppip: lotta. Nell'altro senso,
  il controllo di collisione dell'OWE (`GetCollisionAtCoords`, quello dei
  suoi passi) verso il giocatore: in volo `COLLISION_NONE` e niente lotta, a
  terra `COLLISION_OBJECT_EVENT` e lotta col Pidgey. Dopo la fuga si resta in
  sella.
- Il warp vero del cancello del Percorso 29 in sella fa scendere, la
  telecamera resta centrata e il seguace torna.

**Trovato, non corretto (fase 4)**: un `DoWarp()` chiamato **mentre si è in
sella** e non da una casella di warp (il trucco della ROM di prova, anche con
`PokeRide_OnWarp()` prima) lascia la telecamera su uno sprite sbagliato: dopo
aver rimontato la vista scorre da sola verso sud fino all'`assertf` di
`src/fieldmap.c:816` (schermata blu "CONNECTION"). Dai warp delle caselle non
succede (provato). Gli script con `warp` chiamano anch'essi `DoWarp()` senza passare
dalla casella, quindi probabilmente succede anche lì (NPC che
ti portano altrove, traghetti, Fossa/Fune di fuga) se li avvii in sella:
**da provare per primo nella fase 4**.

**Dopo la revisione (09/12, PR #138)**: in volo gli allenatori non ti
vedono (decisione dell'utente). `CheckTrainer` (`src/trainer_see.c`) esce nel
ramo degli script con `trainerbattle`, rivincite comprese; gli NPC che ti
notano con uno script senza lotta (spesso trama) e gli script di coordinate
restano attivi anche in volo, perché saltarli aggirerebbe blocchi di storia.
Verificato con Bug Catcher Don (Percorso 30, (20,8), portata 2): in volo a
(22,8) per 20 s, Don si gira nelle quattro direzioni e non parte niente;
atterrato nello stesso punto, Don si avvicina a (21,8) e lancia la sfida.
Controprova con il controllo spento (interruttore nella ROM di prova): in volo
Don ti vede e si avvicina. ROM 32 008 260 B.

**Handoff per la fase 3 (Sonnet 5.5)**

- La fase 3 è grafica: gli sblocchi e le collisioni non vanno toccati.
- Per gli screenshot in acqua e in volo servono 4 e 8 medaglie di Kanto
  (`Flags & Vars` del debug, `FLAG_BADGE09_GET`… = `SYS_FLAGS + 0x28`…) e
  una specie con la capacità: Venusaur (3) salita, Blastoise (9) nuoto,
  Pidgeot (18) volo. Posti comodi: Percorso 29 (15,16) sotto un dislivello,
  Aranciopoli (33,24) sulla riva, (61,12) sopra lo Snorlax.
- **Per teletrasportarti scendi prima di sella** (il punto sopra), o la
  telecamera si stacca.
- Visto di sfuggita nelle prove, da misurare con la grafica nuova: su
  Venusaur visto di fronte il busto del cavaliere non si vede, e in volo su
  Pidgeot non ho visto l'ombra.

### 5.3 Fase 3, com'è stata fatta (09/12)

- **Fogli derivati da `walking_hns.png`**: `gold/riding_hns.png` e
  `kris/riding_hns.png` (non più i `riding.png` di Brendan/May) sono ora 48×32
  (3 riquadri: giù, su, lato; la tabella `sPicTable_*Riding_hns` usa solo 0-2,
  quindi il resto del foglio era ROM sprecata: **-3 072 B**, 768 B ciascuno).
  Ogni riquadro è il riquadro 0/1/2 di `walking_hns.png` **spostato su di 1
  riga** (la testa parte alla riga 11 come nel template di Brendan: giù righe
  11-25, tagliato alla cintura; su e lato righe 11-29, gambe comprese perché
  lì il cavaliere è davanti alla cavalcatura). Nessun pixel ridisegnato, nessuna
  entry nuova: stessa palette del foglio di partenza.
- **Misure** (script nello scratchpad, non nel repo): per ogni foglio gli
  indici usati sono un sottoinsieme di quelli di `walking_hns.png` (Gold: 0-7 e
  9-15, mai l'8 magenta inutilizzato; Kris: 0-15), palette PNG identica, e
  **0 pixel diversi** dal riquadro di partenza spostato di una riga.
- **Spazio**: ROM 32 005 188 B (95,38%, -3 072 B sulla fase 2).

**Verifiche** (mGBA, ROM usa-e-getta con Start = "scenario → sali → scendi",
partita di `master` sul Percorso 29, orario finto notte quindi colori scuri;
crop dello sprite centrato ×6):

- Quattro direzioni, ferme e in cammino, con **Gold** su Arcanine, Steelix
  (grande), Snorlax (grande) e Pidgeot (volante, a terra e in volo) e
  **Kris** su Arcanine, Furret, Snorlax, Charizard (in volo sull'acqua) e
  Gyarados (nuoto); Gold su Blastoise (nuoto). Lato: il busto guarda nella
  direzione giusta e a destra è lo specchio esatto di sinistra (Furret ♀,
  confronto dei crop). Su: schiena. Nessun busto staccato o sospeso: il
  cavaliere resta sul dorso a terra, in acqua e in volo.
- **Trappole del trucco, non del gioco**: `CreateMon` non calcola gli HP
  (0/0) e il Ride rifiuta il Pokémon esausto (giusto); un `ProcessPlayerFieldInput`
  che ritorna TRUE senza avviare uno script lascia i controlli bloccati.

**Handoff per la fase 4 (Sonnet 5.5)**

- **Visto, non corretto: il cavaliere sparisce di fronte a certe cavalcature**
  (dati di `pokeride_info.h`, `playerRendersInFront=FALSE` e `playerY` del
  porting upstream; non è lo sprite): giù su Steelix il busto è del tutto
  coperto, su Snorlax e Charizard resta visibile solo la punta del cappello;
  su Pidgeot giù e di lato il cavaliere non si vede. Da decidere se ritoccare
  gli spostamenti per le specie più comuni (non c'è un modo "giusto": è
  l'aspetto del port originale, con una grafica che qui ha la stessa testa).
- **Il seguace resta visibile con il Pokémon in sella** dopo un warp fatto dal
  trucco (due Charizard a schermo, uno è il seguace): da verificare nel gioco
  vero con un warp di casella, in programma qui (seguace che sparisce e torna).
- Cambiare squadra o specie **mentre si vola** non scende; `Start` del trucco
  in volo non fa nulla, serve atterrare con B su una casella libera (in acqua
  non si può).
- Per fotografare: salvataggio di `master` sul Percorso 29 (nuova partita +
  `Cheat start` e `Warp to map warp` 0/11/0 dal debug, poi Salva), `mgba`
  senza `-g` (con lo stub il gioco è più lento e i tasti si perdono).

### 5.4 Fase 4, com'è stata fatta (09/12)

Trappola nuova in `.claude/rules/pokeride.md` (warp e volo).

- **Corretto**: un warp **senza casella** (Volo, Teletrasporto, Corda Fuga,
  script, `DoWarp()`) fa scendere ma non passava da `PokeRide_OnWarp()`, quindi
  `flyingState`/`flyingHeight` restavano nel salvataggio: la cavalcatura
  successiva partiva **già in aria**. Ora `UpdatePlayerRideState` azzera il volo
  appena `RIDING` non è acceso (non quando il giocatore è solo invisibile).
  Prima: dopo il warp `flyingHeight` 12 e `flyingState` 1, rimontando Pidgeot
  in aria; dopo: 0/0 e a terra. Warp di casella in volo (porta del Percorso 29):
  scende e il volo è azzerato.
- **Non riprodotto**: il drift della telecamera dopo `DoWarp()` in sella
  (fase 2). 4 tentativi (a terra, in volo, rimonta, mappe diverse): telecamera
  centrata dopo 8 s, nessuna schermata blu. Resta nella regola come "se ricompare".
- **Corretto, secondo giro** (seconda tornata di prove, stesso giorno): la
  prima versione della correzione azzerava il volo **anche al caricamento di un
  salvataggio**, perché `PokeRide_Init()` chiama `UpdatePlayerRideState()` quando
  le flag dell'avatar non hanno ancora `RIDING`. Un salvataggio fatto in volo
  ricaricava a terra, sul posto (su acqua, su un ostacolo, o con una specie che
  non nuota, sarebbe stato uno stato invalido). Ora `PokeRide_Init()` salva e
  ripristina il volo attorno a quella chiamata. Provato: salvato in volo
  (`flyingHeight` 12, `flyingState` 1), ricaricato: 12/1 e Pidgeot in volo;
  warp e rimonta: ancora 0/0 a terra.
- **Seguace "visibile con la cavalcatura"** (handoff della fase 3: due
  Charizard a schermo): **era il trucco**, non il gioco. Il trucco chiamava
  `GetOnOffPokeRide()` da solo; la Capsule dalla borsa aggiunge
  `StartPokeRideMountFieldEffect()` che nasconde il seguace. Con il trucco
  allineato alla Capsule il seguace sparisce montando. Le prove della prima
  tornata che montavano col trucco vecchio (Safari, lotte, ghiaccio) valgono per
  gli sprite e lo stato, **non** per il seguace.
- **ROM**: 32 005 140 B (95,38%), nessun cambio di spazio rilevante.

**Verifiche** (mGBA, ROM usa-e-getta con una casella di posta in EWRAM scritta
da GDB: squadra, medaglie, sella, warp, lotta forzata; partita nuova sul
Percorso 29; screenshot guardati, stato letto dalla RAM):

- **Porta** (Centro Pokémon di Fiordoropoli, in sella): si entra a piedi, il
  seguace compare. **Warp di casella in volo**: scende, volo azzerato.
- **Lotta selvatica in sella** (Percorso 29, Pidgey): vittoria, si resta in
  sella e si cammina. **Fuga** (Ice Path 1F, Jynx): in sella la seconda volta;
  la prima lettura dava a piedi, ma la sella era stata data dal trucco *durante*
  l'incontro, quindi non conta. **Sconfitta** (tutta la squadra a 0 PS): si
  ricompare a piedi davanti alla casa di partenza, stato azzerato
  (`monSpriteId` 0xFF). Un caso in cui ricompariva in sella era un comando del
  trucco rimasto in coda (vedi handoff), non il gioco.
- **Safari Low Mid** (10 tile libere): sella su Arcanine, Steelix e Pidgeot; i
  tre sprite si creano (con OWE a schermo), in volo su Pidgeot si sorvola; L/R
  cambiano. Lo sprite che non si crea è stato forzato in fase 1.
- **Cambio squadra in sella** (squadra sostituita da una sola specie mentre si
  è in sella): la cavalcatura resta fino a L/R, poi passa alla specie rimasta;
  niente crash. **Riflessi**: la sella si riflette sul ghiaccio (Ice Path B3F).
- **Capsule fuori posto**: la Corda Fuga all'aperto è rifiutata ("c'è un tempo e
  un luogo"), non un caso del Ride.
- **Frecce** (seconda tornata): Percorso 35, freccia sud verso il cancello, in
  sella: si entra a piedi, il seguace torna, nessun avanzo di sella.
- **Surf in sella** (Aranciopoli, Surf dal menu della squadra con Arcanine
  in sella, 8 medaglie): si parte in Surf (`flags` 0x08), la sella sparisce
  (`monSpriteId` 0xFF), nessuno sprite orfano.
- **Salvataggio in volo e ricarica**: vedi "secondo giro" sopra.

**Non provato, e perché**

- **Pokémon seguace NPC**: nessuno script di `data/` usa `setfollowernpc`, non è
  raggiungibile nel gioco.
- **Pista ciclabile e binari**: la Capsule è rifiutata con `FLAG_SYS_CYCLING_ROAD`
  e sui binari (`item_use.c:324`); un warp fa scendere; nessuna mappa di HnS ha
  binari. Non provato a mano.
- **Ghiaccio che scivola**: nell'Ice Path due incontri hanno interrotto
  la camminata prima di arrivare alle 4 caselle `MB_ICE` dell'1F. Dal codice,
  `PlayerOnRideMonMoving` non gestisce il ghiaccio: la sella camminerebbe
  senza scivolare (non provato). Da decidere nella fase 7 se vale la pena.
- **Cambio squadra dal PC con la UI**: usato un cambio di squadra da codice;
  il PC è dentro un edificio, dove si è già scesi.
- **Scale**: nessun warp a scala è raggiungibile in sella: i 92 warp con
  comportamento di freccia o scala nelle mappe `_hns` sono tutti in interni (dove
  si è già scesi), salvo 11 frecce di Percorso 15, 18, 34, 35 e dell'isola Sud,
  che sono quelle di cui sopra. Non provato altro.
- **Taglio, Forza e le altre mosse da campo in sella**: **non provate**. Il
  menu della squadra le mostra, ma il Taglio rispondeva "non c'è nulla da
  tagliare" anche **a piedi** davanti all'albero (stessa posizione, `A` diretto:
  "questo albero sembra tagliabile", senza il "vuoi tagliarlo?"), quindi il
  banco di prova non le raggiunge e non so dire se il cavaliere (sprite del
  giocatore sostituito dalla posa) resti coerente. **Da provare con un salvataggio
  vero** (fase 7). Surf è provato (sopra), Volo scende come ogni warp.

**Handoff per la fase 6 (Sonnet 5.5, con l'utente)**

- Riordino del 09/12: la documentazione (ex fase 5) è la **8**; la 6 è la
  sessione delle decisioni, la 7 la chiusura. Nessun cambio di codice nella 4
  oltre alle due correzioni del volo.
- **Da decidere nella 6** (l'utente decide, il modello propone e implementa):
  1. chi dà la Ride Capsule: proposta dell'utente, assistente del Professor Oak
     (§2); servono scena, luogo e testi, e un modo di rivederlo ad Alola;
  2. cavaliere nascosto davanti a Steelix, Snorlax, Charizard e Pidgeot (dati di
     `pokeride_info.h`, fase 3): ritoccare gli spostamenti, o lasciare;
  3. sella sul ghiaccio: scivolare o no (`PlayerOnRideMonMoving`, non provato);
  4. Taglio e Forza in sella: consentire, vietare o far scendere (prima vanno
     provati con un salvataggio vero, o nella 7).
- Per le prove: la casella di posta si ricrea in 20 righe in
  `PokeRide_ProcessInput` (comando in `gPRCheat[0]`, argomenti dopo; un comando
  alla volta, **attendi che il byte torni 0**: durante lotta e menu non gira e
  un comando in coda parte a sorpresa dopo). Il trucco che monta deve chiamare
  anche `StartPokeRideMountFieldEffect()` (regola). Lotta forzata:
  `CreateScriptedWildMon` + `BattleSetup_StartScriptedWildBattle`. **Le mosse
  vanno date a mano**: un `CreateMon` da codice non ha mosse.
- La Capsule oggi si ottiene solo dal menu debug (`Give X`).

### 5.6 Fase 6, com'è stata fatta (09/12)

Decisioni dell'utente (09/12), trappole in `.claude/rules/pokeride.md`.

- **Chi dà la Capsule**: SAMSON OAK e una assistente, in una breve scena a
  **Smeraldopoli** appena si arriva da Kanto ovest (Percorso 22): sono in viaggio
  da Biancavilla (dove hanno salutato OAK) verso Aranciopoli per il traghetto
  per Alola, riconoscono il Campione di Johto e gli regalano la Ride Capsule,
  con una spiegazione (L/R, velocità; 2/4/8 medaglie di Kanto per salita,
  nuoto, volo). Implementata in `data/maps/ViridianCity_hns` (due oggetti,
  sei caselle `trigger` a x=12, `FLAG_POKERIDE_CAPSULE_GIVEN` = 0x4CF, nei
  flag azzerati dal passo 17: **nessun passo di salvataggio nuovo**). Chi arriva da
  Percorso 1 o 2 li trova nella piazza e ci parla. Borsa piena: aspettano.
  **Ad Alola** SAMSON c'è già (`MelemeleIsle_hns`, intro: "cugino di OAK"); **non ho
  aggiunto l'assistente ad Alola** (non deciso dall'utente, vedi handoff).
- **Cavaliere nascosto davanti a Steelix/Snorlax/Charizard/Pidgeot**: lasciato
  così, nessun codice.
- **Ghiaccio**: si scende (a riposo su `MB_ICE`, `PokeRide_ProcessInput`).
- **Mosse da campo in sella**: si scende e la mossa parte
  (`SetPlayerAvatarFieldMove`). **Scoperto leggendo gli script**: gli script
  `_hns` di Taglio (albero), Spaccaroccia e Headbutt **non disegnano la posa**
  (`@dofieldeffect` commentato): in sella non cambia nulla. Le mosse con posa
  (Forza, Taglio sull'erba, Dig, Cascata, Defog, Rock Climb) ora fanno scendere.
  Quindi **il dubbio della fase 4 ("il Taglio rispondeva nulla da tagliare") era
  un limite preesistente del menu squadra, non del Ride**: `SetUpFieldMove_Cut`
  riconosce solo `OBJ_EVENT_GFX_CUTTABLE_TREE`, e HnS usa `CUTTABLE_TREE_HNS`.

**Spazio**: ROM 32 006 724 B (95,39%), +32 B sulla fase 4.

**Verifiche** (mGBA headless; ROM usa-e-getta con salto dell'intro e una
squadra Arcanine+Pidgeot a PS pieni data dal codice, partita nuova salvata
a Smeraldopoli dopo la scena):

- **Scena**: camminando da (33,31) verso ovest la scena parte alla x=12 (punto
  esclamativo, il giocatore si avvicina), i testi sono letti uno per uno su
  schermate ×3 (meet, regalo, "Obtained the RIDE CAPSULE!", spiegazione,
  medaglie, saluto), la Capsule finisce in Strumenti chiave, i due se ne vanno e
  spariscono. Prima versione: camminavano **contro il giocatore** (restava a
  est di loro, bloccati) e sparivano sul posto: corretto con
  `getplayerxy` (x ≥ 17 → vanno a ovest).
- **Non rifà la scena**: salvataggio ricaricato, da Smeraldopoli a piedi e poi in
  sella verso ovest attraverso x=12 fino al Percorso 22: nessuna scena.
- **Ghiaccio** (Ice Path B3F, ROM usa-e-getta che teletrasporta su una casella di
  ghiaccio e monta con la Capsule): con la correzione il giocatore è **a piedi**
  sul ghiaccio; **controprova** con il controllo spento: resta **in sella**
  sul ghiaccio (Arcanine sotto il cavaliere, stessi frame).
- **Mosse da campo**: Taglio **sull'erba** dal menu squadra con Arcanine in
  sella (Percorso 1, 8 medaglie): parte l'effetto, l'erba si taglia, il
  cavaliere **è sceso** (a piedi), il seguace Arcanine torna al primo passo.
  **Controprova** senza `PokeRide_DismountForFieldMove`: il Taglio parte lo
  stesso e il giocatore **resta in sella** (non ho visto un fotogramma
  rotto con la posa, ma la scelta dell'utente è scendere).

**Non provato**: Forza sul masso, Dig, Rock Climb e Cascata in sella (stessa
funzione, `SetPlayerAvatarFieldMove`), né l'A su un masso; né il follower con
quelle mosse. La scena con la Capsule già in borsa e con la borsa piena (dal
codice, `checkitem` come il TcloneR). Entrata dal Percorso 1/2 e A sugli oggetti:
guardato solo il dialogo parlando da ovest/est.

**Handoff per la fase 7 (Opus 5.5)**

- Da provare con un **salvataggio vero** (`.srm` utente?): Forza sul masso e
  Rock Climb/Cascata in sella (il codice è `SetPlayerAvatarFieldMove`; in volo/
  acqua non scende e la mossa va avanti come prima: da vedere se esce uno
  stato incoerente), la scena della Capsule dal Percorso 1 e 2 (dialogo con
  A), la borsa piena.
- **Sprite dell'assistente ad Alola**: non deciso. Se l'utente la vuole,
  un NPC accanto alla villa di SAMSON (`MelemeleIsle_hns`).
- La documentazione e il `CHANGELOG.md` restano per la fase 8 (decisioni
  incluse: ghiaccio, mosse da campo, scena a Smeraldopoli, flag 0x4CF).
- Per ricreare i test: `ROM usa-e-getta` = salto dell'intro in
  `CB2_InitCopyrightScreenAfterBootup` (`CB2_NewGame` se il salvataggio non è OK)
  più una squadra creata da `PokeRide_ProcessInput`; **la barra Start ricorda
  l'ultima icona**: guarda la schermata prima di premere (ho aperto Quest Book e
  Pokédex per sbaglio). Il primo R+START dopo "Continue" a volte non apre il menu.

### 5.7 Fase 7, com'è stata fatta (09/12)

Trappole nuove in `.claude/rules/pokeride.md`.

- **`/code-review` medio** sull'intero diff `master...plan/pokeride` (senza la
  tabella `pokeride_info.h` e la grafica): 10 reperti, ognuno verificato nel
  codice prima di toccarlo.
- **Corretti, con controprova** (ROM di controllo senza le correzioni, stesso
  copione):
  1. **Kris in sella diventava Gold a piedi** dopo una lotta (o un menu): mancava
     `KRIS_RIDING_HNS` fra i `FEMALE` di `GetPlayerAvatarGenderByGraphicsId`.
     Corretta: dopo la fuga, genere 1, grafica 549, in sella. Controllo: genere
     0, grafica 527 (Gold a piedi).
  2. **Salita su una casella occupata**: il salto al contrario non guardava
     l'arrivo. Ora `ShouldJumpLedgeUphill` (solo giocatore) vuole la casella
     libera. Corretta, Venusaur e 2 medaglie al Percorso 29 (15,15), NPC
     spostato in RAM su (15,13): resta fermo; NPC tolto, salta. Controllo: atterra
     sulle coordinate dell'NPC (22,20 = 22,20). Tolto anche dal percorso degli NPC
     (`GetLedgeJumpDirection`).
  3. **Scena di Smeraldopoli**: SAMSON e l'assistente si giravano a **est**, di
     spalle al giocatore che arriva da ovest. Ora il trigger li gira a ovest e
     parlando basta `faceplayer`. Ingrandimento ×3: con la correzione SAMSON ha
     il viso a sinistra, nel controllo a destra.
- **Corretti dal codice, provati solo con la correzione**:
  4. **Montare senza seguace**: `GetFollowerObject()` NULL letto senza controllo
     (indirizzo 0, esito casuale). Con nessun seguace in campo (lista oggetti senza
     `0xFE`) si monta e si cammina. Controprova non sensata: l'esito dipende da
     cosa c'è all'indirizzo 0.
  5. **Acqua**: si entra solo da elevazione 3 e si esce solo nuotando davvero
     (prima un ponte o un camminamento alto poteva diventare una riva). Nessuna
     mappa trovata con il caso; provato che entrare e uscire ad Aranciopoli
     funziona ancora (in acqua a (31,24), di nuovo a terra a (33,24), si cammina).
  6. **Riflesso**: id del cavaliere invece di `data[0]` dello sprite (che vale 0,
     quindi funzionava solo col giocatore nell'oggetto 0), e `subpriority` copiato
     solo per cavaliere e cavalcatura (prima per ogni riflesso del gioco).
  Più: tolto `src/pokeride.c.orig` (avanzo del cherry-pick finito nel branch in
  fase 4), commento del debug aggiornato.
- **Non fatto**: il `CHANGELOG.md` (segnalato dalla review) è della fase 8.
- **Provato e tolto**: un azzeramento di `monSpriteId` in `ResumeMap` contro uno
  sprite "vecchio" dopo un warp in sella. Misurato sulla ROM senza: a terra e a
  nuoto `monSpriteId` è già `0xFF` dopo la dissolvenza. Non dimostrato, quindi
  non messo (**poi dimostrato e messo**, vedi "Mulinello in sella" sotto: lo
  `0xFF` era la distruzione stessa). Il "giocatore fuori centro" che mi aveva fatto sospettare era una
  lettura sbagliata della schermata (misurato: centrato).

**Punti aperti delle fasi 4 e 6** (salvataggio nuovo + casella di posta in GDB,
stessa ricetta del §5.4; nessun `.srm` dell'utente servito):

- **Forza in sella** (Percorso 10, masso a (16,77), Machamp + MN04 in borsa):
  lo script `_hns` di Forza non disegna la posa, quindi in sella si resta in
  sella; il masso si spinge due volte (y 84 → 83 → 82), il cavaliere segue,
  nessuno stato strano.
- **Cascata in sella** (Percorso 47, vasca a (52,34), Blastoise rivolto a
  nord): non sale. `IsPlayerSurfingNorth` vuole il flag SURFING, che il nuoto in
  sella non accende: A dà solo "A wall of water is crashing down…". Controllo
  sullo stesso punto, sceso e con Surf vero: "BLASTOISE used WATERFALL." e sale
  (y 41 → 37). **Decisione dell'utente (09/12): in sella si sale.**
  `IsPlayerSurfingNorth` accetta ora anche una cavalcatura che sa nuotare (specie
  + 4 medaglie, non in volo). Chiede alla cavalcatura e non alla piastrella: la
  schiuma ai piedi della cascata (riga 34) è `MB_NORMAL`, lì
  `PokeRide_IsRideSwimming` è FALSE e la prima versione (che usava quella)
  rispondeva ancora "non si può" (misurato in GDB: comportamento 0 in (59,41)).
  Provato: con A sale in sella (y 41 → 37, flags 0x100, cavaliere visibile), si
  muove in cima, giù la cascata lo riporta a y 41 sempre in sella; dal menu
  squadra stesso risultato; Arcanine (non nuota) e Blastoise con 2 medaglie
  ricevono "A wall of water…". **A verso l'acqua nuotando in sella** non propone
  Surf (tre A).
- **Rock Climb**: non raggiungibile. La piastrella (`MB_ROCK_CLIMB`, metatile
  357 di `indigo_plateau_hns`) non compare in nessuna mappa.
- **Scena della Capsule**: dal trigger (punto esclamativo, volti verso ovest,
  Capsule in Strumenti chiave, se ne vanno); **tasca piena** (60 slot riempiti in
  RAM): "KEY ITEMS pocket is full", restano, flag spento, parlando la scena
  riparte; **da sud parlando con l'assistente** (che si gira verso il
  giocatore) dopo aver liberato uno slot: Capsule nell'ultimo slot (0x388), se ne
  vanno a est.
- **Blastoise visto di fronte copre il cavaliere** (a nuoto): è il caso
  "cavaliere nascosto" deciso nella fase 6, non un difetto nuovo.
- **Mulinello in sella** (domanda dell'utente, Percorso 41, mulinello a
  (17,42), Blastoise da ovest): è un oggetto con `EventScript_Whirlpool`, che
  vuole solo la 7ª medaglia di Johto e non Surf; in sella scivola di 3 caselle
  e Blastoise resta sotto. **Bug trovato lì**: dopo la Cascata dal menu squadra
  e un warp in sella, il mulinello appena creato aveva lo sprite 4 libero
  (inUse 0) e la cavalcatura, rimontata, prendeva lo stesso 4; quando il
  mulinello usciva dallo schermo `RemoveObjectEvent` si portava via la
  cavalcatura (in sella, ma senza Blastoise). Causa: `ResumeMap` (anche dei
  warp) chiama `ResetSpriteData()` ma non `PokeRide_ResetSprites()`, e
  `UpdatePlayerRideState` distruggeva il vecchio id sulla mappa nuova già
  popolata. Con la A il vecchio id era 5, libero sul 41: per questo il primo
  tentativo della fase 7 (stessa correzione, ritirata) "non provava niente".
  Ora `ResumeMap` lo chiama; stessa sequenza: sprite del mulinello in uso dopo
  il warp, cavalcatura sullo sprite 15, dopo la scivolata ancora sotto.
- **Fune di fuga in sella** (Grotta di Mezzo 1F, entrata a piedi dal Percorso
  32, Arcanine montato, Borsa → USE): esce all'ingresso sul Percorso 32 a piedi
  (flags 0x21, gfx 527), il seguace torna al primo passo.
- **Fossa in sella** (stesso punto, Dugtrio con Dig dal menu squadra): "Want to
  escape…? YES", stesso risultato: a piedi, un solo sprite, seguace di nuovo
  dietro dopo un passo.

**Review della PR #148 (10/12, `/pr-review`, sul commit 61b0bca)**

- **Bloccante, corretto**: la Cascata in sella partiva anche **da terra**.
  Sotto due cascate di Whirl Islands B1F ((20-22,3), (63-66,3)) c'è terra
  percorribile a elevazione 3; con un Pokémon che nuota si saliva dalla terra
  all'acqua di sopra (controprova: y 10 → 8). Ora serve anche l'elevazione 1
  (`ELEVATION_SURF`, dove sta chi fa Surf; la schiuma raggiungibile lo è, 89
  caselle): lì "A wall of water…"; sul Percorso 47 dalla schiuma sale ancora.
- **Corretti, minori**: il contatore "dislivelli saltati in discesa" non
  conta più le salite; il riflesso del giocatore torna alla subpriority di
  creazione (152) quando scende; commento della scena di Smeraldopoli (fianco
  a fianco solo dalle righe 29-30); una riga vuota doppia.
- **Scartati, con la prova**: salita che atterra su acqua o su un'altra
  elevazione (scansione di tutte le mappe HnS: 1591 salite possibili,
  nessuna); cavalcatura che parte con il seguace a metà animazione
  (`MovementAction_EnterPokeball_Step2` mette `invisible` e chiude il
  movimento nella stessa chiamata).
- **Rimandato alla fase 8**: `CHANGELOG.md` (già nel suo handoff).

**Spazio**: ROM 32 006 964 B (95,39%, +240 B sulla fase 6), SaveBlock3 0x70.

**Come scegliere la cavalcatura** (domanda dell'utente, 09/12, ora nella FAQ
dei giocatori, sezione "Riding Pokémon"): niente menu. La Capsule monta il
primo Pokémon cavalcabile della squadra in ordine (nella stessa sessione riparte
dall'ultimo usato, `recentRideIndex`; dopo un caricamento dall'inizio); L/R
cambiano.

**Handoff per la fase 8 (Haiku 5.5)**

- La FAQ dei giocatori ha già la sezione **Riding Pokémon** (scelta della
  cavalcatura, Capsule, medaglie, quando si scende): rileggerla, non riscriverla.
- Mancano: `CHANGELOG.md` (anche le correzioni della fase 7 non servono lì: la
  feature è nuova per i giocatori), indice del CLAUDE.md §7 (`pokeride`),
  `docs/INDEX.md`, credits (pokabbie, Aio Silver, Lucky Capybara), port report se
  serve.
- Poi la PR di chiusura `plan/pokeride` → `master` con `/pr-review` sull'intero
  diff e la ROM del branch provata (§10). Il `/code-review` del codice è questo
  (§5.7); la revisione della PR guarda anche i documenti.

### 5.8 Fase 8, com'è stata fatta (10/12)

Documentazione finale; nessun codice, la ROM è quella della fase 7.

- **`CHANGELOG.md`** sotto `2.0.6.PLUS.15` (l'ultimo tag è `v2.0.6.PLUS.14`,
  quindi la sezione è la prossima, `release.md`), voce `### Added` senza
  spoiler: la Capsule si dà in Kanto, il dettaglio è nella FAQ.
- **Crediti** nel `README.md`, nel paragrafo "Other projects": EE-Ride-System,
  Pokabbie (da *Emerald Rogue*), Aio Silver, Lucky Capybara.
- **`docs/INDEX.md`** e l'indice del CLAUDE.md §7 (riga `pokeride`, già
  aggiunta nella fase 1): nessun cambio sostanziale.
- **FAQ "Riding Pokémon" riletta contro il codice**, con tre correzioni:
  1. "cross whirlpools" tolto: in sella il mulinello non funziona (§5.7).
  2. Cascata: non basta "un Pokémon in squadra". La condizione è
     `CheckFollowerNPCFlag(FOLLOWER_NPC_FLAG_CAN_WATERFALL)` (il Pokémon che
     cammina dietro sa Cascata; senza seguace basta) più
     `FLAG_BADGE08_GET` (`src/field_move.c:76`), come a piedi
     (`src/field_control_avatar.c:748-752`).
  3. "not indoors" tolto: il controllo d'uso della Capsule è
     `Overworld_IsBikingAllowed()` (flag `allowCycling` della mappa,
     `src/item_use.c`, `src/overworld.c:1144`), più Cycling Road e binari
     (`ItemUseOutOfBattle_RideCapsule`).
- **Decisioni della fase 6 nella FAQ**: la Capsule (Oak e l'assistente a
  Smeraldopoli, dalla Via 22 o dalla 1-2, borsa piena), il ghiaccio (si scende),
  le mosse con la posa, e il **cavaliere nascosto** (paragrafo nuovo: il busto
  passa dietro quando la cavalcatura ti guarda, `playerRendersInFront=FALSE`
  in `pokeride_info.h`, es. Charizard).
- **Regola `pokeride.md` riletta**: Forza tolta dalle mosse con posa. Il suo
  script non passa da `SetPlayerAvatarFieldMove`, e in fase 7 misurato: in sella
  resta in sella.
- **Non verificato**: "register it to SELECT" nella FAQ. La Capsule è una
  Key Item di tipo `ITEM_USE_FIELD` come le altre, ma la registrazione non è
  stata provata in emulatore.
- **Port report**: non cambiato. Il Ride non viene da Soulgold (viene da
  EE-Ride-System), quindi non rientra in `SOULGOLD_PORT_REPORT.md`.
- **Archivio**: riga in "Chiusi" di `docs/plans/README.md` (la PR di chiusura
  non è ancora in `master`).

**Handoff per la PR di chiusura** (chi la apre): `/pr-review` sull'intero diff
`master...plan/pokeride` (anche i documenti); ROM del branch provata sui
percorsi principali (la fase 7 li ha già provati, la 8 non cambia il codice);
merge commit, non squash (§10).

### 5.9 PR di chiusura: review e prova della ROM (10/12)

`/pr-review` (con `/code-review` medio) sull'intero diff `master...plan/pokeride`,
commit `b02afe5`. Trappole nuove in `.claude/rules/pokeride.md`. Prova sul
**`.sav` dell'utente** (plus.11, 6 medaglie, Percorso 43): carica sulla ROM del
branch (`saveVersion` 18, migrazione dalla plus.11 provata), poi Capsule e
medaglie di Kanto date in RAM.

- **5 correzioni, ognuna con la controprova** sulla ROM del branch senza la
  correzione (stesso salvataggio, stesso punto):
  1. **Cavalcatura esausta**: Vileplume a 0 PS, menu squadra aperto e chiuso.
     Prima: si resta su Vileplume ("FNT"). Ora: passa a Scizor (gfx 0x502d →
     0x60d4). Riordinare la squadra non cambia cavalcatura (Vileplume dal posto
     0 al 2, resta Vileplume). L'evoluzione passa dallo stesso ramo (stesso
     posto, grafica nuova) ma **non è provata** in emulatore.
  2. **Oggetto sulla prima casella d'acqua** (Percorso 43, riva (10,25),
     picnicker spostato in RAM su (9,25) con elevazione 1, come un nuotatore):
     prima si salta sopra (giocatore e oggetto entrambi su (9,25)); ora si resta
     a riva; tolto l'oggetto, si entra in acqua.
  3. **Bici in acqua** (Poliwrath a nuoto, SELECT): prima si pedala
     sull'acqua (flags 0x04) fino all'altra riva; ora "c'è un tempo e un luogo"
     e si resta in sella. Rifiutata anche in volo (Scizor sopra il laghetto di
     Smeraldopoli).
  4. **Capsule usata dalla Bici**: prima la musica restava `mus_hg_cycling`
     (letta in `gMPlayInfo_BGM`); ora torna `mus_hg_route42`. Da sella a Bici e
     ritorno, poi a piedi: il seguace torna.
  5. **Smeraldopoli con la tasca piena** (60 Strumenti chiave scritti in RAM):
     dopo "make some room", tornando verso ovest prima la scena ripartiva e
     rimetteva il giocatore a (15,32); ora si passa x=12 (fino a (10,32)).
     Liberato un posto e parlato con l'assistente da sud: Capsule data, flag
     0x4CF acceso, se ne vanno.
- **Percorsi principali** (ROM corretta): Capsule registrata su SELECT (la
  Borsa chiede TAP o HOLD: Capsule su HOLD, Bici su TAP, convivono; il punto
  "non verificato" della fase 8 è chiuso); L/R; lotta con un OWE urtato a terra
  e ritorno in sella; entrata e uscita dall'acqua; volo con 8 medaglie (B,
  sopra l'acqua non atterra, sull'erba sì).
- **Non corretto, opzionale**: il riflesso di una cavalcatura alta 64 px usa
  l'altezza del cavaliere (`UpdateObjectReflectionSprite`, reperto minore della
  review, non provato in emulatore).
- **Un falso allarme**: il seguace sparito dopo la prova 1 era Vileplume a 0
  PS in testa alla squadra; con una sequenza pulita torna.
- Corretto anche il "Branch: Branch:" della riga di stato.
- **Spazio**: ROM 32 007 252 B (95,39%, +288 B).

**Revisione dei dialoghi (10/12, utente, artifact "Dialoghi di PokeRide").**
Testi del regalo e delle medaglie riscritti dall'utente (corretti solo
maiuscole e due forme: "PROF. OAK and I", "The CAPSULE's capabilities"; la
riga oltre i 39 caratteri spezzata). Scena nuova chiesta dall'utente: si entra
a piedi da uno dei tre ingressi (Volo escluso), appare solo "ALOLA!", SAMSON e
l'assistente arrivano camminando, si fermano davanti, dialogo, poi vanno a
nord verso il Bosco Smeraldo. Tasca piena: testo adattato ("we will find you
again"), se ne vanno anche loro e la scena torna al prossimo ingresso.
Provato in emulatore: ovest (riga 31, tasca piena), sud x=25 (regalo, flag
0x4CF accesa, tutti i riquadri misurati: riga più lunga a 427 px su 2×, dentro
il box) e x=27, nord x=19, 24 e 30 (escono senza attraversare il giocatore).
Uscita da una porta (casa a (32,18)) e poi a ovest oltre x=12: nessuna scena
(prima della correzione su `warpId` partiva: le porte scrivono anche (-1,-1)).
**Il Volo non è provato** in emulatore: `SetWarpToHealLocation` scrive
`WARP_ID_NONE` con le coordinate vere, quindi la condizione è falsa.

**Review della #155 (10/12).** Un rilievo corretto: la Capsule usata dalla
Bici senza nessuno che possa portare il giocatore lo faceva scendere dalla
Bici e poi falliva. Ora scende solo se c'è una cavalcatura
(`PokeRide_HasMountAvailable`). Prova sul `.sav` di Smeraldopoli, squadra a 0
PS: prima a piedi (flags 0x21), ora resta in Bici (0x24); con Scizor a 50 PS
passa in sella (0x120). Opzionali non corretti: nessun verso quando la
cavalcatura cambia da sola, OWE sulla prima casella d'acqua che blocca senza
lotta. Scartati: seguace NPC (nessuna mappa HnS usa `setfollowernpc`), altri
warp con `WARP_ID_NONE` a (-1,-1) verso Smeraldopoli (solo connessioni e
`warp_def`).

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
