# Audit delle modalità insieme (22/12)

Domanda: le feature di Plus reggono con ogni combinazione di Nuzlocke, randomizer,
IV/EV, level cap, formule di Arceus, Pokémon nell'overworld? Le regole che ne
escono sono in `.claude/rules/game_modes.md`; qui c'è cosa è stato provato.

"Prima" = ROM costruita da `4634a56f`; "dopo" = stessa prova sulla ROM corretta.

## Errori corretti

| Errore | Dove | Prima | Dopo |
| --- | --- | --- | --- |
| Più Caramelle Rare oltre il LEVEL CAP (menu SwSh, predefinito) | `swsh_party_menu.c` | Lv. 9 → 28 con cap 11 | Lv. 11, 2 usate |
| Una Caramella Esp. XL consuma la pila | `swsh_party_menu.c` | 20 usate | 1 usata |
| Caramella Esp. su chi è sopra il cap | `pokemon.c` | Lv. 40 → 11 | nessun effetto |
| Vitamine con PLAYER EVs NO (menu SwSh) | `swsh_party_menu.c` | 200 EV | 0, nessuna usata |
| Sconfitta in Nuzlocke con un uovo in squadra | `overworld.c` | uovo sovrascritto o conteggio sbagliato | uovo spostato |
| Sconfitta in lotta con partner, Nuzlocke | `overworld.c` | il primo Pokémon, vivo, sovrascritto | squadra intatta |
| Zone Nuzlocke mancanti | `nuzlocke.c` | Isola del Sud = Percorso 1 | un bit ciascuna |
| Controllo dello spazio dei premi, OGGETTI + CHAOS | `randomizer.c`, `side_quests.c` | borsa alterata 40 volte su 40 | 0 su 40 |
| DexNav con WILD + MAP SEEDED | `dexnav.c` | 60 incontri su 60 non in elenco | 0 su 60 |
| Alfa con WILD random | `wild_encounter_ow.c` | specie originali | specie randomizzate |
| Evoluzione random per scambio | `evolution_scene.c` | il livello cambia in 488 casi su 735 | 0 su 735 |
| Tipi random, Folletto OFF | `randomizer.h` | Folletto assegnato (914 segnalazioni in 6 giri) | 0 |
| Veleno che si sopravvive, PS 0 | `field_poison.c` | 65535 PS | 0 |
| Pokémon del TcloneR | `battle_setup.c` | IV/EV dell'allenatore, fino a 1008 EV | regole del giocatore, max 510 |
| Soprannomi obbligatori con NICKNAMES OFF | `option_menu.c` | domanda saltata | domanda fatta |
| Blocco One Type rimasto dalla lotta prima | `battle_main.c` | - | - |
| Revive in lotta in Nuzlocke EASY | `item_use.c` | - | - |
| Censimento con CHAOS | `side_quests.c` | - | - |
| Sprite NULL nel PC con Nuzlocke | `pokemon_storage_system.c` | - | - |

"-" = corretto a lettura, **senza** una prova prima/dopo in emulatore.

Il numero della riga delle evoluzioni misura il calcolo, applicato e no: nella
scena normale il riallineamento c'era già, mancava in quella di scambio, che
non è stata giocata.

## Prove larghe

- **Generazione, 606 combinazioni casuali** di tutte le opzioni sulla ROM corretta
  (circa 770 su quella di prima): specie, tipi, abilità, squadre degli
  allenatori, selvatici, starter, uova, oggetti, evoluzioni. Controllati: specie
  valida, PS e statistiche, mosse doppie o senza PP, IV. Nessun errore oltre a
  quelli in tabella.
- **Lotte vere, dall'inizio alla fine**, con squadra, opzioni, livello e avversario casuali e tasti
  a caso: 190 complete (143 + 47), nessun blocco e nessuna schermata blu. Un `assertf` avrebbe fermato la prova.
- Schermate guardate: DexNav con e senza elenco, overworld con WILD random.

## Dopo la review (23/12)

Tre errori **introdotti da queste correzioni**, trovati dalla review della PR #260
(prima = commit `b81ae7d2`):

| Errore | Prima | Dopo |
| --- | --- | --- |
| CHAOS: un premio già controllato estratto di nuovo, con la memoria piena di avanzi | 50 volte su 50 | 0 su 50 |
| TcloneR con PLAYER IVs YES: IV forzati di TRAINER IVs HARD | sempre 31 | media 14,7 |
| Veleno che si sopravvive, PS 0: script del veleno a ogni ciclo | sì | no |

Con `master` unito: `make check BUILD=hns TEST_SCOPE=core` (141 passati, 6 falliti attesi),
`tools/smoke/smoke.py --maps` (484 mappe), altre 35 lotte a caso, le prove della tabella
per borsa, zone, caramelle Esp., sconfitte, evoluzioni e DexNav.

## Non provato

- Una partita giocata per intero, il Link, il Parco Lotta.
- Pesca, sciami, erranti e Pokéride con il randomizer: solo lettura del codice, parziale.
- Le lotte a caso trovano blocchi e schermate blu, non un danno calcolato male.

## Lasciato com'è: decisioni dell'utente (23/12)

- **Nuzlocke HARD** cancella il salvataggio anche se si perde **prima** di avere le
  Poké Ball (ereditato da HnS): va bene così.
- **Ricorda mosse con MOSSE random**: elenca il learnset originale, non quello
  randomizzato. Resta l'originale.
- **Folletto OFF**: le specie dalla sesta generazione in poi restano Folletto,
  e l'efficacia dei tipi random rimescola anche quel tipo. Lo mantengono.

- **One Type**: un Pokémon scriptato o donato del tipo sbagliato si può avere, ma finisce
  nel PC senza poterlo ritirare. Resta così.

## Dopo il merge: una cattura completa col TcloneR

Lotta vera contro Wade (Percorso 31, dal suo script), Poké Ball lanciata dalla borsa,
soprannome rifiutato, ritorno alla mappa. Confronto fra il Pokémon in campo e quello avuto:

| Caso | Esito |
| --- | --- |
| Opzioni predefinite, Nuzlocke, ARCEUS FORMULAS | in squadra, identico |
| Squadra piena, scambio rifiutato / accettato | nel PC / al posto del ceduto |
| TRAINER IVs HARD + TRAINER EVs EXTREM | IV ritirati, EV 252x4 -> 127x4 |
| Gli stessi, con PLAYER IVs 31 e PLAYER EVs NO | IV 31, EV 0 |
| Salvataggio dal menu e ricarica | squadra e contatore uguali |
| Senza TcloneR | cattura bloccata, Ball non consumata |
| **One Type, tipo sbagliato, squadra piena, scambio accettato** | **errore**: nel PC tutti e due, primo posto vuoto, `gPlayerPartyCount` 0 |

Ogni cattura consuma una Ball e aggiunge 1 a `VAR_TCLONER_COUNT`. L'errore c'era già prima
dell'audit: `Cmd_givecaughtmon` proponeva lo scambio e poi `GiveCapturedMonToPlayer`
mandava comunque il clone nel PC. Ora con il tipo sbagliato lo scambio non si propone.

### Lotte doppie e soprannome

Stesso codice, nessun errore. Soprannome scritto dalla tastiera del gioco in tutti i casi.

| Caso | Esito |
| --- | --- |
| Soprannome: posto libero / squadra piena / scambio | in squadra / nel PC / al posto del ceduto, nome giusto |
| Doppia, due avversari in piedi | Ball rifiutata, non consumata |
| Gemelle Ann e Anne, KO quello di destra o di sinistra | preso quello rimasto (Clefairy o Furret) |
| Ball scelta, poi B nel menu del secondo Pokémon | la Ball torna in borsa (4 -> 5) |
| Doppia, squadra piena, scambio | al posto del ceduto |
| Ron e Brent insieme (Percorso 43), derubato l'uno o l'altro | l'altro risulta battuto e paga 1560 |

Brent era stato spostato di qualche casella per farsi vedere da tutti e due nello stesso passo.

## Come: sonde C iniettate nella ROM

Vedi "Sonde C" in `docs/claude/emulator.md`.
