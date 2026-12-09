# PokeRide: ricerca (archivio)

Materiale di `docs/plans/pokeride.md` che non serve per implementare.
Fatto il 08-09/12 leggendo il branch e provando il cherry-pick su `master`
(`cc83c780`).

## Sorgente

- Repo: <https://github.com/silversisama/EE-Ride-System>, branch
  `ride-system`. Un solo commit, `dbca61f70` "PokeRide System"
  (LuckyCapybara, 20/07/2026), sopra `Expansion 1.15.0` (`150649546`).
- Dal README: port del Ride System di **pokabbie** (Emerald Rogue), con
  modifiche di **Aio Silver** e **Lucky Capybara**. Vanno nei credits.
- 34 file, +14 222 / -69. Il grosso è `src/data/pokeride_info.h`
  (12 558 righe, una voce per specie). Codice: `src/pokeride.c` (1 118
  righe), `include/pokeride.h`, ganci in `field_player_avatar.c`,
  `event_object_movement.c`, `field_control_avatar.c`,
  `field_effect.c`, `field_effect_helpers.c`, `item_use.c`, `overworld.c`,
  `new_game.c`, `bike.c`.

## Cherry-pick di prova su `master`

`git cherry-pick -n dbca61f70` su una copia di `cc83c780`: conflitti in
`README.md`, `include/constants/event_objects.h`, `include/constants/items.h`,
`include/global.h`, `spritesheet_rules.mk`, `src/data/items.h`,
`src/event_object_movement.c`, `src/new_game.c`. Tutti aggiunte vicine
tranne `GetObjectObjectCollidesWith` (OWE contro esenzione del Ride), che è
una scelta: §2 del piano.

## Specie nella tabella (405)

Conteggio per permesso (una specie può averne più di uno):

| Permesso | Specie |
| --- | --- |
| solo `CAN_RIDE` | 105 |
| `CAN_CLIMB` | 145 |
| `CAN_SWIM` | 77 |
| `CAN_FLY` | 103 |

Esempi di Johto/Kanto: arrampicata Meganium, Venusaur, Onix/Steelix,
Ursaring, Donphan, Tyranitar, Snorlax, Furret; nuoto Feraligatr, Blastoise,
Lapras, Gyarados, Lanturn, Quagsire, Kingdra, Mantine, Suicune; volo
Charizard, Pidgeot, Fearow, Noctowl, Crobat, Dragonite, Skarmory,
Aerodactyl, Lugia, Ho-Oh; solo cavalcare Arcanine, Typhlosion, Rapidash,
Tauros, Piloswine, Houndoom.

Gli `overworld.png` dei Pokémon sono identici nei due repo (md5 di
Venusaur, Charizard, Blastoise, Pikachu, Lapras): gli spostamenti della
tabella valgono anche qui.

## Sprite del giocatore in sella

Nel branch: `graphics/object_events/pics/people/{brendan,may}/riding.png`,
`red/red_riding.png`, `leaf/green_riding.png`, 144×32 (9 riquadri 16×32).
`sPicTable_BrendanRiding` usa **solo i riquadri 0, 1, 2** (busto giù, su,
lato), ripetuti per le animazioni di cammino. Il busto è la metà alta dello
sprite che cammina, senza gambe.

Fonti considerate per Gold e Kris:

- **Pokémon GS Chronicles** (Ruki Studio, hack binaria di FireRed): ha i
  PokeRide al posto delle MN (fonti secondarie:
  [pokemerald.com](https://pokemerald.com/pokemon-gs-chronicles-download-updated-v2-6/),
  [pokeharbor](https://www.pokeharbor.com/2021/06/pokemon-gs-chronicles/)).
  Il thread su PokéCommunity risponde 403 e Hackdex 429 da questa sessione:
  non ho trovato una release pubblica delle risorse né i termini d'uso.
  Scartata (§6 del piano): serve un permesso, e gli sprite non si estraggono
  da una ROM.
- **Derivarli da `gold/walking_hns.png` e `kris/walking_hns.png`**: scelta
  dell'utente (09/12).
