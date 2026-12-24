---
paths:
  - "test/**"
  - "include/test/**"
---

# Test (`make check BUILD=hns`)

Piano e storia: `docs/plans/test-suite.md`.

**Lanciarli.** `TEST_SCOPE=core` = solo `test/*.c` (in CI). Tutto: circa 10
minuti su 4 core, dopo circa 6 di build da zero. `TESTS="nome"` filtra per
prefisso, `TESTS="test/battle/x.c"` per file. La ROM di prova sta in
`build/hns-test`. Il riepilogo elenca **solo i primi 50** falliti: gli altri
si cercano nel log o file per file. `INVALID` e `ASSUMPTION_FAIL` non sono verdi.

**Con cosa gioca il runner.** `ClearSaveBlocks()` azzera tutto, poi
`SetRecommendedGameMode()` (la stessa della partita nuova). Una modalità
nuova che cambia la lotta va lì, non copiata nel runner. Un test che vuole
un'opzione diversa la scrive in `gSaveBlock3Ptr` nel suo `GIVEN`.

**Testi attesi**
- Maiuscole e minuscole valgono uguale (`FoldCase`): si scrive "Wobbuffet".
- Le forme regionali hanno il suffisso: "Ponyta-G", "Dugtrio-A".
- Più statistiche insieme sono **un** messaggio: "Attack and Defense rose!"
  (`battle_messages.md`). Un `MESSAGE` per statistica non trova niente.

**Regole di Gen 3** (`include/config/battle.h`): danno ad area, sonno, Quick
Ball ×4, elettrici paralizzabili. Un test che prova un'altra generazione la
dichiara con `WITH_CONFIG(B_X, GEN_N)`, che funziona **solo** se il codice
legge `GetConfig(B_X)`: dove c'è `B_X` nudo l'override è ignorato in silenzio.

**IA in doppio**: HnS vuole più di 100 punti per colpire l'alleato
(`ChooseMoveOrAction_Doubles`). Senza `AI_FLAGS` ogni bersaglio vale 100,
l'utilizzatore compreso: non fissare il bersaglio in un pareggio.
