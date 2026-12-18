---
paths:
  - "src/data/battle_environment_plus.h"
  - "src/data/battle_environment.h"
  - "graphics/battle_environment/**"
  - "tools/battle_bg/**"
---

# Sfondi di lotta Plus (CDRX73)

Pacchetto "Usable Battle background" di u/CDRX73 (r/PokemonROMhacks, "Free-to-use
for everyone"): 23 PNG 240×112 a scena intera, senza pedane. Il RAR non è nel
repo; i file convertiti sì, in `graphics/battle_environment/plus/`.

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
- **Entry vuota** (`blank_entry`): le scene non hanno pedane da far scorrere;
  con l'entry HnS sarebbero passate le ellissi vecchie sopra la scena nuova.
- Non usate: DESERT e DESERT NIGHT (niente deserti a Johto/Kanto), MOUNTAIN 2.

## Formato (vincoli GBA verificati)

- BG3, char base 2 (0x8000) fino alla map base 24 di BG0 (0xC000): **512 tile**.
  Il massimo convertito è 383 compresa la tile vuota (UNDERWATER).
- Palette BG **2-4** (3×15 colori, la 0 è trasparente): le 0, 1, 5, 6 e 13 sono della UI
  (`battle_ui.md`). Quantizzazione per tile (`tools/battle_bg/quantize.py`):
  ogni tile sceglie una delle 3 palette. Errore medio massimo 2,5 (UNDERWATER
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
