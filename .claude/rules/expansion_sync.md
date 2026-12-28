---
paths:
  - "include/constants/expansion.h"
  - "migration_scripts/**"
  - "graphics_file_rules.mk"
  - "spritesheet_rules.mk"
  - "data/specials.inc"
---

# Salire di versione di pokeemerald-expansion

Siamo alla **1.15.3** (merge vero del 28/12/2026). Le tappe fino alla 1.18.0:
`docs/plans/expansion-1.18.md`; ogni PR si unisce con un **merge commit**.
Prima, HnS era su un commit del 29/04/2026 (`3efb836f`), **prima** del tag
1.15.2 pur dichiarandola: la base giusta la dice `git merge-base`, non
`expansion.h`. Il clone della sessione è shallow: prima `git fetch --unshallow
--filter=blob:none origin master`, poi il tag di rh-hideout.

- **`INCGFX`**: upstream scrive gli argomenti di `gbagfx` nel sorgente e ha
  tolto le regole dai `.mk`. **Una regola nostra diversa da quella di upstream
  si perde senza conflitti**: Steelix e Wailord (4×4 da noi, 8×8 loro) e
  Zarude Dada (nessun argomento) sarebbero usciti a pezzi. File e regole solo di HnS
  restano `INCBIN` + `.mk`.
- **Verifica della grafica**: si compila `master` in un worktree e si
  confrontano i byte di ogni simbolo `INCBIN`/`INCGFX` fra i due `.elf`. Ogni
  differenza deve venire da un file cambiato da upstream (1.15.3: 55 su
  18.205, animazioni di Gen 7 e follower).
- **Una `special` con `waitstate=1` in `specials.inc` aspetta da sola**: il
  `waitstate` subito dopo è ignorato, ma **con un altro comando in mezzo è una
  seconda attesa e lo script non finisce più** (lotta con Arceus a Sinjoh,
  provata in emulatore). Per non aspettare: `callnative`. La CI lancia
  `tools/check_waitstates.py`.
- **Script di migrazione**: `migration_scripts/<versione>/`, da lanciare sui
  nostri file dopo il merge (`delete_implicit_waitstates.py hns`).
- **Targhetta del nome**: `TrySpawnNamebox` vuole il testo già espanso;
  `SpeakerName_ResolveForMessage()` va prima (`ExpandStringAndStartDrawFieldMessage`).
- **Divinazione** passa da `DoMoveDamageCalc` con i dati di un altro Pokémon al
  posto di chi è in campo, e la 1.15.3 non li rimetteva a posto se il bersaglio
  è immune (corretto qui come nella 1.18.0). Bastava **conoscerla**: dopo "non
  ha effetto" `battle_tv.c` ricalcola tutte le mosse. Nei test quel codice non
  gira (sono lotte `RECORDED_LINK`): si prova in emulatore.
