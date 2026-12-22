---
paths:
  - "src/elite_four_quests.c"
  - "include/elite_four_quests.h"
  - "include/constants/elite_four_quests.h"
  - "data/scripts/elite_four_quests.inc"
---

# Missioni dei vecchi Superquattro (piano `docs/plans/elite-four-quests.md`)

Schema unico: qualcuno racconta, qualcun altro ha il ricordo, il Superquattro lo
aspetta con la squadra di Rosso/Blu e dà un uovo shiny.

| | Racconta | Ricordo | Lotta | Uovo | Dopo |
| --- | --- | --- | --- | --- | --- |
| Lorelei | pescatore, Fucsiapoli (21,36) | Blaine | Spumarine B1F (35,45) | Lapras | resta |
| Agatha | Oak, poi Mr. Fuji | vecchio di Lavandonia | Casa delle Anime (7,13), **sera e notte** | Gastly | resta |
| Bruno | maestro del Dojo (17,7) | Chuck | Dojo (13,8) | Machop | va via |
| Lance | Clair, palestra | anziano del Santuario | Tana, Caverna (26,12) | Dratini | va via |

- **Stato tutto in flag**: 0x4DD-0x4ED (`FLAG_E4_*(quest)`) più il flag di
  "battuto" (id 676-679). `EliteFour_GetState` è l'unico lettore: script, libro e
  punti esclamativi passano di lì. Niente passo di salvataggio.
- **Ordine `E4_*` = id allenatori = id missione (23-26)**: non riordinare.
- Aggancio negli script altrui: `e4questgoto quest, stato, destinazione` dopo
  `lock`/`faceplayer`; gli script di qui chiudono la conversazione da soli.
- Chi aspetta è nascosto da `FLAG_TEMP_ELITE_FOUR_QUEST` (= `FLAG_TEMP_9`), deciso
  da `EliteFour_UpdateNpc` nell'`OnTransition`: una sola per mappa.
- **Dopo la 16ª medaglia Blaine non è mai alle Spumarine**: sta a Cannella, poi al
  Dojo. Chuck: Fiorlisopoli o Dojo. L'aggancio c'è in tutti i posti.
- **Uovo** (`ScriptGiveStoryEgg`): shiny e mai randomizzato. La specie si
  randomizza **alla schiusa** (`CreateHatchedMon`), non alla consegna: il bit
  `MON_DATA_MODERN_FATEFUL_ENCOUNTER` la ferma. Conta per l'Egg Survey.
- Senza posto né in squadra né nel PC: stato `WON`, lo ridà parlando di nuovo.
- **Ricordi = strumenti chiave**: `giveitem` non li randomizza, non si vendono.
- **Sprite in campo**: quelli di FireRed sono dietro `#if IS_FRLG`. Lorelei e
  Agatha hanno una copia nel blocco HnS con palette propria (0x119E, 0x119F).
  Una grafica assente non dà errori: **compare il bambino ninja**
  (`GetObjectEventGraphicsInfo`).
- **Fuori dal level scaling** (`IsTrainerExcludedFromScaling`): i Dragonair di
  Lance diventavano Dragonite.
- Classe di Lance = Elite Four, non Champion: con Champion l'arena era quella
  della Lega dentro la grotta.
