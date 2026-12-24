---
paths:
  - "src/randomizer.c"
  - "include/randomizer.h"
  - "src/nuzlocke.c"
  - "include/nuzlocke.h"
  - "src/caps.c"
  - "src/field_poison.c"
  - "src/evolution_scene.c"
  - "src/swsh_party_menu.c"
  - "src/party_menu_shared.inc.c"
  - "src/item_use.c"
---

# Modalità insieme (Nuzlocke, randomizer, IV/EV, level cap)

Audit completo e prove: `docs/claude/game-modes-audit.md`.

## Regole per una feature nuova

- **Dà un Pokémon?** Deve passare da: randomizer (selvatico, dono, fisso),
  PLAYER IVs, PLAYER EVs, tetto di 510 EV, soprannome obbligatorio. Un
  Pokémon di un allenatore: `ApplyPlayerRulesToTrainerMon` (`battle_setup.c`).
- **Mostra o cerca una specie?** Con WILD random le tabelle non dicono il vero:
  passa da `RandomizeWildEncounter` con **la stessa area e lo stesso slot** di
  `TryGenerateWildMon`, e se `IsWildRandomizerUnseeded()` non c'è un elenco.
- **Dà un oggetto, dopo averne controllato lo spazio?** In CHAOS ogni
  `ObtainItemRandomize` estrae di nuovo: si controlla con `PeekObtainedItem`, che ricorda
  l'estrazione finché l'oggetto è dato.
- **Aggiunge Esp. o livelli?** Limite `GetCurrentLevelCap()`, ma **mai abbassare**
  l'Esp. di chi è già sopra il cap (clone, alfa, scambio, dono):
  `LimitExpToLevelCap` (`battle_script_commands.c`), dopo `ApplyExperienceMultipliers`.
- **Toglie o cattura un selvatico fuori dalla lotta?** Segna la zona Nuzlocke con
  `NuzlockeUseZone`, controlli letti **prima** di toccare il Pokédex e zona di
  dove è stato incontrato. Due selvatici in una lotta: `overworld_auto_battle.md`.
- **Il menu squadra ha due stili** e SWSH è il predefinito: un blocco messo
  solo in `party_menu.c` nel gioco normale non c'è. Il codice comune va in
  `party_menu_shared.inc.c`.
- **Imposta uno stato all'inizio di una lotta?** Si azzera a fine lotta
  **senza condizioni** (`battle_main.c`): le lotte che non lo impostano lo leggono.
- **Libera un posto in squadra prima di dare un Pokémon?** Prima
  `DoesSpeciesPassOneTypeChallenge`: con One Type il tipo sbagliato va comunque nel PC
  e il posto resta vuoto (`Cmd_givecaughtmon`, clone del TcloneR).
- **EASY è un campo diverso**: `IsNuzlockeActive()` è falso in EASY. Chiedersi ogni
  volta se serve anche `IsNuzlockeEasyActive()`.

## Trappole

- **Zone Nuzlocke** (`sNuzlockeLUT`): bit usati fino a 0x76 su 0x7F. Una sezione
  non elencata legge 0, che è il Percorso 1: per questo c'è `GetNuzlockeZone`.
  Una mappa nuova con incontri vuole il suo bit; i vecchi non si spostano
  (sono nei salvataggi).
- **Whiteout Nuzlocke** (`ReplaceNuzlockeTeam`): in squadra possono restare
  uova (vanno spostate, non sovrascritte) o Pokémon vivi (lotta con partner).
- **CHAOS ignora il seme**, quindi anche MAP SEEDED (tranne le abilità).
- **Evoluzione random**: la curva d'Esp. può cambiare, in **due** scene
  (normale e scambio): `KeepLevelThroughRandomEvolution`. A Lv. 100 la tabella finisce.
- `tx_Challenges_LevelCap` è a runtime; `B_RARE_CANDY_CAP`/`B_EXP_CAP_TYPE` sono di
  compilazione e spenti: un `if` solo su quelli non scatta mai.
