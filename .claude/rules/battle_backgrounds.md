---
paths:
  - "src/data/battle_environment_plus.h"
  - "src/data/battle_environment.h"
  - "graphics/battle_environment/**"
  - "tools/battle_bg/**"
---

# Sfondi di lotta Plus (CDRX73 + pedane PurrfectDoodle)

Scene: "Usable Battle background" di u/CDRX73 (r/PokemonROMhacks, "Free-to-use
for everyone"), 23 PNG 240×112 senza pedane. Pedane: `Battle Backgrounds/
PurrfectDoodle` del Team Aqua's Asset Repo (crediti: PurrfectDoodle/Eva, Zatsu,
Guille, RavePossum, Ruki). Nessuno dei due pacchetti è nel repo; i file
convertiti sì, in `graphics/battle_environment/plus/`. Rigenerarli:
`tools/battle_bg/build_plus.py <cartella CDRX73> <cartella PurrfectDoodle> <dst> <cartella CFRU>`.

## Pedane

- Ritagliate dagli sfondi PurrfectDoodle (fondo a righe piatte): flood fill dal
  bordo alto sui colori dell'angolo in alto a sinistra; il resto è pedana.
  Posizioni già quelle di Emerald (nemico x 112-238 y 40-79, giocatore x 0-126
  y 90-111): combaciano con gli sprite senza spostarle.
- Incollate **prima** della quantizzazione, quindi stanno in BG3 come la scena.
- Notte/tramonto: ricolorate imparando la luce dalla scena stessa (giorno vs
  notte, righe 40-111). Due metodi, scelti a vista per scena: **lookup**
  (colore più vicino → suo colore di notte) per erba, sentiero, mare, lago,
  neve; **affine** (minimi quadrati, liscio) per spiaggia e montagna, dove il
  lookup rigava le dune. Grotta marrone: pedana grigia desaturata e passata
  CAVE NIGHT→CAVE.
- **Armonizzate** col terreno (`composite.py --harmonize=0.75,0.5`, in tutti i
  JOBS): in YCbCr, nemico e giocatore a parte, si campiona un anello di 6 px
  attorno alla pedana (righe ≥ 30). Croma tirata al mediano dell'anello
  tenendo il 35% del contrasto; luminanza spostata del 50% verso il mediano,
  ma **pesata**: i pixel sotto il 12° percentile (il contorno) restano scuri,
  sennò sulla sabbia chiara il contorno si schiariva e si spezzava a trattini.
  Scelto a vista fra 0/0, 0.5/0.3, 0.75/0.5 (richiesta utente: "un pugno
  nell'occhio").
- Abbinamenti: erba alta→long_grass, sentiero→grassy_plains, spiaggia e
  montagna marrone→sand, mare→water, lago→pond_water, neve→snow, grotte e
  montagna grigia→cave, sott'acqua→underwater.

## Come entrano

- **Tabella separata** `sPlusBattleGfx` (`src/data/battle_environment_plus.h`),
  consultata **prima** di `sModernBattleGfx` solo con BATTLE TERRAIN = MODERN
  (`UseModernBattleEnvironment`). La tabella HnS resta intatta per i sync: un
  ambiente assente dalla tabella Plus ha ancora l'arte HnS.
- Una scena per ora del giorno (`BATTLE_TERRAIN_TIME_*`): **tile e tilemap
  propri**, non solo palette. Misurato: tranne CAVE→CAVE NIGHT (8 colori, uno a
  uno) e MOUNTAIN→MOUNTAIN 2, ogni coppia giorno/notte ha colori del giorno che
  vanno su più colori della notte (DESERT 32 su 33): sono pixel ridisegnati.
- Slot vuoto → giorno. Le grotte non cambiano con l'ora.
- **Entry vuota** (`blank_entry`): le pedane sono già in BG3; con l'entry HnS
  sarebbero passate le ellissi vecchie sopra la scena nuova. **Si decide sullo
  sfondo disegnato** (`GetPlusBattleScene(GetBattleEnvironmentOverride())`),
  non sull'ambiente passato a `LoadBattleEnvironmentEntryGfx`: Superquattro,
  Lance (classi `_HNS`, non nel controllo LEADER/CHAMPION di
  `DrawBattleEntryBackground`) e Torre Lotta (entry fissa BUILDING) avevano
  l'entry di BUILDING e le sue ellissi scorrevano sulla palestra (review di
  #207, riprodotto e corretto a fotogrammi). Le copie di pedane ai lati durante
  l'ingresso sono BG3 che scorre sulla tilemap specchiata: volute.
- **Montagna grigia**: MOUNTAIN 2 sui percorsi 3, 4, 9, 10 (`sPlusGrayMountainMaps`, `IsPlayerOnPlusMap`),
  roccia di Kanto `RGB(189,148,139)` contro `RGB(192,168,120)` di Johto, campionata
  da un render offline delle mappe. Notte: MOUNTAIN NIGHT come la marrone.
- **Grotte ricolorate** (`recolor.py`, passo `RECOLOR` di `build_plus.py`): il
  pacchetto non ha grotta marrone con acqua, vulcanica e di ghiaccio.
  Trasferimento per rango di luminanza in YCbCr (Y del riferimento allo stesso
  rango, croma mediano del riferimento attorno a quel rango, 30% del contrasto
  di croma proprio). **Rango per colore, non per pixel**: con i pareggi rotti
  in ordine di scansione un'area piatta diventava a righe orizzontali.
  CAVE_WATER = CAVE 2 verso CAVE (acqua lasciata com'è: è un ruscello, non il
  lago di HnS); VOLCANO_CAVE = CAVE verso `volcano_modern`; SNOW_CAVE = CAVE
  NIGHT verso `snow_cave_modern`, pedana snow. I due riferimenti HnS sono
  `BG_Cave_Scalding` e `BG_Cave_TormaDepths` di CFRU (Team Aqua's Asset Repo),
  identici a 5 bit: se ne prendono solo i colori.
- **Palestra**: `BG_Gym.png` di CFRU (Team Aqua's Asset Repo, cartella CFRU,
  crediti al team di Complete-Fire-Red-Upgrade), 64×32 intero con le sue
  pedane: se ne prende il 240×112 visibile (errore 0, 225 tile). Va su LEADER
  e GYM; in HnS però i capipalestra hanno LEADER **per classe**, mentre gli
  altri allenatori delle palestre lottano in BLUE_BUILDING (lista di
  `battle_setup.c`) o BUILDING (interno): `sPlusGymMaps` li porta sulla
  palestra solo con quei due ambienti. Ebanopoli e Spumarine restano
  VOLCANO_CAVE; Sandra 1 e Blaine hanno la grotta per id. Gli altri sfondi
  CFRU (Indoor, Spooky) sono piatti come quelli di Smeraldo: non usati.
- **Superquattro, Campione, Torre Lotta**: la stessa palestra con il rosso
  (pareti e pedane: tinta < 0.04 o > 0.93, saturazione > 0.35) ritinto
  (`retint.py`) verso l'accento della palestra HnS della stanza: il colore più
  saturo con valore > 0.25 di `stadium_modern/{will,koga,bruno,karen,lance}.pal`
  e `building_modern/battle_frontier.pal`. Luminosità invariata; pavimento,
  bianco e finestra intatti. Lance va su CHAMPION (la sua stanza e la classe).
- **Interni HnS** (BUILDING giallo, BLUE_BUILDING blu): tile e tilemap del
  Vanilla+ di RavePossum (tilemap identiche byte per byte, palette HnS); anche
  `sky_modern` e `stadium_modern` vengono da lì. Nel repo Team Aqua non c'è un
  interno dipinto: Ruki, RavePossum e Chairry sono a righe, `building_2` di
  Leob0505 è roccia in stile Zelda.
- **Cielo (Torre Campana, RAYQUAZA): resta HnS.** HnS, PurrfectDoodle `sky` e
  ShinyDragonHunter `RayquazaBattle` sono tutti a righe piatte con la stessa
  ellisse; un cielo composto dalla fascia di nuvole di BEACH (righe 0-15) dava
  nuvole tagliate dritte e righe di colore piatte: scartato (18/12).
- Non usate: DESERT e DESERT NIGHT (niente deserti a Johto/Kanto).
- **Offset di `location` in SaveBlock1 è +8**, non lo 0x04 del commento: letto
  dal disassemblato (`ldrsb [r3, #8]`). Per scrivere la mappa via GDB.

## Formato (vincoli GBA verificati)

- BG3, char base 2 (0x8000) fino alla map base 24 di BG0 (0xC000): **512 tile**.
  Il massimo convertito è 402 compresa la tile vuota (PATH NIGHT, con pedane).
- Palette BG **2-4** (3×15 colori, la 0 è trasparente): le 0, 1, 5, 6 e 13 sono della UI
  (`battle_ui.md`). Quantizzazione per tile (`tools/battle_bg/quantize.py`):
  ogni tile sceglie una delle 3 palette. Errore medio massimo 3,6 (UNDERWATER
  533 colori, LAKE NIGHT 152); a schermo non si distingue.
- Tilemap 64×32 (`screenSize = 1`): fuori dall'immagine (colonne 30-63, righe
  14-31) è **specchiata**, per le animazioni che scorrono BG3.
- `LoadChosenBattleElement` casi 3-5 caricano lo sfondo vanilla ma non sono
  chiamati (solo 0 e 1): il ricaricamento dopo Borsa/Squadra passa da
  `DrawMainBattleBackground`, che usa la tabella Plus.

## Verifica (18/12, emulatore)

ROM strumentata con un `volatile u8` che forza l'ambiente, scritto via GDB, e
Borsa aperta e chiusa per ricaricare lo sfondo: tutti gli ambienti coperti
più BUILDING e CAVE_WATER (restano HnS). Ore con `faketime` + savestate
(12:00, 18:30, 02:00). Pixel a schermo contro il PNG originale (a 5 bit): 0
differenze nelle zone senza sprite, di giorno e di notte. ROM 95,49% → 95,81%.
Con pedane e montagna grigia (stesso metodo, posizione scritta via GDB su
percorso 9): pedane sotto gli sprite, tutte le ore; ROM 95,89%.
Armonizzazione (stesso giorno): ricontrollati in lotta di giorno sabbia,
mare, lago, montagna, sentiero, grotta e di notte spiaggia, lago, montagna;
max 402 tile (PATH NIGHT); ROM 95,89%.
Grotte ricolorate (stesso giorno): CAVE_WATER (25), VOLCANO_CAVE (33),
SNOW_CAVE (34) forzate in lotta; ROM 95,94%. Un savestate di una ROM
precedente crasha (PC 0x4) dopo una ricompilazione: nuova partita.
Palestra (stesso giorno): LEADER forzato; BUILDING e BLUE_BUILDING con la
posizione scritta via GDB sulla palestra di Violapoli (gruppo 3, mappa 5) →
palestra, e a casa → HnS. ROM 95,95%.
Lega (stesso giorno): WILL/KOGA/BRUNO/KAREN (27-30), CHAMPION (19),
FRONTIER (10) forzati in lotta; ROM 96,00%.
