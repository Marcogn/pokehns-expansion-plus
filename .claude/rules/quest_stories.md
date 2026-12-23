---
paths:
  - "src/data/quests.h"
  - "data/maps/AzaleaTown_KurtsHouse_hns/scripts.inc"
  - "data/maps/Route13_hns/scripts.inc"
  - "data/maps/Route25_BillsHouse_hns/scripts.inc"
  - "data/maps/ViridianForest_hns/scripts.inc"
  - "data/maps/MtSilver_PokemonCenter_hns/scripts.inc"
---

# Quest book: missioni lette dalla storia

Il resto del libro: `quest_book.md`.

### P, Legends & Mysteries (id 27)

- Senza NPC né premio; riga = specie **catturata nel Pokédex**. `getSubquestMap` ≠ NULL
  → riga non fatta con **solo** il luogo (da `FLAG_IS_CHAMPION`), altrimenti l'`hint`.
- `RANDOMIZE_FIXED_MON` estrae **a ogni lotta**: niente luoghi, tranne vaganti e Arceus
  (mai randomizzati). Leggendario nuovo: riga in `sLegendsSubquests` e il 29 nei testi.

### Q, storie di HnS (id 28-32)

- Niente `!` né accettazione: `questadded` al primo dialogo. Stato dalle var della storia;
  flag 0x4EE-0x4F1 solo per ciò che il gioco non ricorda (Meara e capitano senza oggetto).
- Baoba si apre con la **telefonata** (`VAR_BAOBA_QUEST_STATE` 1). Il banner ricarica le
  palette (`LoadMessageBoxAndBorderGfx`): una chiamata lascia le sue in 14 e 15.
- **Pichu Spunzorek**: il Pokédex non lo distingue; `FLAG_CAUGHT_SPIKY_EARED_PICHU` dallo
  script, e nei vecchi salvataggi la ricerca in squadra e PC (la Lega lo fa tornare anche se preso).
- **Lastre di Sinjoh** (`sSinjohPlates` e `sSinjohPlateHolders`, stesso ordine): fatte
  quando è battuto chi le teneva, non dallo strumento (si vende). Un regale è battuto con
  var 2 **e** flag HIDE: la sola var dice che il flauto l'ha chiamato. Luoghi da storia 6.

### The Journey (`story-quests.md`)

- Passo = **primo non fatto** di `sJourneyDone` (`JOURNEY_*`; varianti in
  `GetJourneyProgress`). **Condizioni che non tornano indietro**
  (`VAR_LEAGUE_STATE` torna a 1: `FLAG_IS_CHAMPION`).
- **Kanto**: nave = `VAR_VERMILION_CITY_STATE` ≥ 1. **Centrale obbligatoria**:
  Misty nascosta dallo sbarco fino al Percorso 25 (`VAR_CERULEAN_CITY_STATE` 3).
  `FLAG_DEFEATED_RED` chiude tutto (lo sbarco azzera le medaglie 9-16); la Sala
  d'Onore di Kanto riabbassa `FLAG_HIDE_SUDOWOODO` (coperto da `FLAG_IS_CHAMPION`).
- Torre Radio = 7ª medaglia (`SetupElmRocketCall`, tre palestre), non Pryce.
- Id 0, 1 nascosti (`QUEST_HIDDEN_QUESTS`, `QuestLog_IsListed`).
