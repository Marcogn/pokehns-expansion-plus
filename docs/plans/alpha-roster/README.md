# Roster degli alfa (D23 di `overworld-catch.md`)

Pagina: **https://claude.ai/artifact/XstwiYjQqVnynkhwHGhZ83** (privata
dell'utente, slug `fa0d5c0b-5737-4656-bd3b-7af0420ad4c8`).

| file | cosa |
| --- | --- |
| `extract_maps.py` | da `src/data/wild_encounters.json` (mappe `_HNS` con `land_mons`) e da `gen_N_families.h` → `data.json`: per mappa specie, quota degli slot per orario, livelli, proposta; in `water` le mappe con un surf vero (non tutto `NONE`), con surf e tre canne (quota dentro il gruppo di slot della canna), livelli del surf, "solo di giorno/notte" |
| `index.html` | la pagina; legge `data.json` con `fetch` |
| `export_roster.py` | dump del db (`db_list maps` e `db_list water` con `as_file`) + regole → `roster.json` (senza il dump `water` tiene quello che c'è) |
| **`roster.json`** | **le scelte congelate: è il file che legge il codice** (fase 12) |

Ripubblicare dopo un cambio delle tabelle: `python3
docs/plans/alpha-roster/extract_maps.py`, poi `publish_files` con slug e i due
file (`index.html`, `data.json`). Le scelte stanno nel database dell'artifact
e sopravvivono.

## Le scelte nel repo

`roster.json` (esportato il 06/12): `rules` (le quattro risposte) e `maps`
(una riga per mappa, nell'ordine di `data.json`). Se l'utente cambia la
pagina: `db_list` collection `maps` con `as_file`, `db_get config/rules`, poi

    python3 docs/plans/alpha-roster/export_roster.py <file del dump> '<regole json>'

e commit. Lo script fallisce se una mappa non è decisa o se una specie è
sconosciuta o leggendaria.

## Dati salvati (db dell'artifact)

- collection **`water`** (scheda Acqua, dal 06/12): stessi campi di `maps`,
  id dalla lista `water` di `data.json`. Pagina con `#acqua:<mappa>`.
- collection **`maps`**, un documento per mappa **solo se l'utente l'ha
  decisa**; id = nome della mappa senza `MAP_` e `_HNS` (es. `ROUTE29`).
  Campi: `roster` (id di specie senza `SPECIES_`, 0-3; **vuoto = nessun alfa**),
  `note` (testo dell'utente: leggerlo), `reviewed`, `at`.
  **Mappa senza documento = non ancora decisa**: la proposta della pagina non
  vale come scelta.
- doc **`config/rules`**: risposte alle quattro domande (`spawn`
  roster|species, `offtable` no|yes, `time` respect|ignore, `floors`
  map|dungeon). Assente o campo mancante = domanda aperta.

Si leggono con `db_list` (collection `maps`) e `db_get` (`config/rules`).

## Fatti del 05/12 (`master` `9b000ee1`)

- 148 mappe con incontri a terra; 25 escluse (Zona Safari di Kanto e di Johto,
  Gara Pigliamosche, le due isole con soli leggendari): **123 da decidere**.
- Slot a terra 20/20/10/10/10/10/5/5/4/4/1/1 (`encounter_rates`), sommati per
  specie e per orario (`Day`, `Night`; le mappe di Alola e Sinjoh hanno una
  sola tabella, "sempre"). `MT_SILVER_SNOW` ha la tabella del giorno ripetuta:
  si tiene la prima.
- Proposta: le tre famiglie con BST più alto fra le specie della tabella,
  leggendari, misteriosi e Ultracreature esclusi. È meccanica: su un percorso
  iniziale ripropone quasi tutta la tabella.
- Il livello mostrato per l'alfa è il massimo della tabella + 10 (P10),
  **prima** del level scaling.
