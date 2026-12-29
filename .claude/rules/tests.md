---
paths:
  - "test/**"
  - "include/test/**"
---

# Test (`make check BUILD=hns`)

Piano e storia: `docs/plans/test-suite.md`. Cosa è coperto e cosa no:
`docs/claude/test-coverage.md`.

**È un obbligo** (utente, 24/12): ogni funzione nuova, port, correzione o
cambio di comportamento ha un test nello stesso commit, e la sua riga in
`test-coverage.md`. Un bug corretto ha un test che prima falliva.
1. Il valore atteso viene dalla **regola scritta** (piano, FAQ, formula fatta a
   mano), non da quello che stampa il gioco: copiarlo approva anche il bug.
2. **Si toglie la riga di gioco che copre e si guarda il test cadere**, una
   modifica alla volta: se resta verde prova un'altra strada (successo con
   Divinazione, piano §4.2).
3. Logica in una funzione `static` chiusa in un menu: si separa e si espone,
   come `SortBoxSlots`.
4. Disegno e script delle mappe: smoke o emulatore, scritto nella PR.

**Dove va.** `test/*.c` (in CI a ogni PR) se basta lo stato del gioco;
`test/battle/` solo se serve una lotta. Un file per area; le funzioni piccole
in `plus_features.c`, le righe del menu sfide in `challenges.c`.

**Lanciarli.** `TEST_SCOPE=core` = solo `test/*.c` (in CI). Tutto: circa 10
minuti su 4 core, dopo circa 6 di build da zero. `TESTS="nome"` filtra per
prefisso, `TESTS="test/battle/x.c"` per file. La ROM di prova sta in
`build/hns-test`. Il riepilogo elenca **solo i primi 50** falliti: gli altri
si cercano nel log o file per file. `INVALID` e `ASSUMPTION_FAIL` non sono verdi.

**In CI**: `build.yml` fa `core` a ogni PR (non se cambiano solo documenti:
`tools/ci_needs_build.sh`), `battle-tests.yml` la suite intera
solo se la PR tocca i suoi `paths`: **un file nuovo che cambia la lotta fuori
di lì va aggiunto alla lista**. Entrambi passano `TEST_SKIP_IS_FAIL='\x01'`:
senza, qui un `ASSUMPTION_FAIL` esce con 0 (`Makefile`, `TEST_SKIP_IS_FAIL`).

**Con cosa gioca il runner.** `ClearSaveBlocks()` azzera tutto, poi
`SetRecommendedGameMode()` (la stessa della partita nuova). Una modalità
nuova che cambia la lotta va lì, non copiata nel runner. Un test che vuole
un'opzione diversa la scrive in `gSaveBlock3Ptr` nel suo `GIVEN`. L'azzeramento
è **fra un test e l'altro, non fra i `PARAMETRIZE`**: ogni caso scrive il suo
valore, anche lo zero (e `FlagClear` sui flag messi con `FlagSet`; `FLAG_SET`
ne accetta uno solo).

**Danno**: il tiro di default è il **più basso** (85%), non il più alto. Per un
valore esatto `WITH_RNG(RNG_DAMAGE_MODIFIER, 0)`, uno solo per mossa.

**Trappole**
- In un `TEST` senza lotta `RandomUniform` dà **sempre il valore più alto**: un
  tiro si prova in lotta con `WITH_RNG` (`Random()` invece è libero).
- `WITH_RNG` vale solo durante l'azione di chi lo porta: in `THEN` va rimesso
  `gCurrentTurnActionNumber` (`test/battle/plus_features.c`, cattura critica).
- Personalità bassa con allenatore 0 è **shiny**: `NOT_SHINY`.
- `gTrainers` dei test è un'altra tabella: niente nomi né squadre di HnS.
- **Un `COMPOUND_STRING` dentro un ciclo finisce con quel giro**: se il puntatore serve dopo, il
  test legge lo stack e passa o cade a caso. Una `static const u8 s[] = _("...")` fuori.
- **Squadra e scatole non vengono svuotate** fra un test e l'altro:
  `ZeroPlayerPartyMons()` e `ResetPokemonStorageSystem()` in ogni test che le
  usa. Da solo il file è verde, in CI (altro ordine) no: provare con `core`. Un task
  lasciato vivo fa fallire il test: `ResetTasks()`.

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

**Un test che apre una schermata vera** (`ui_kit.c`, `summary_screen.c`) eredita lo stato
lasciato dagli altri, e l'ordine in CI è diverso: `ResetPaletteFade()` prima di un task che
aspetta la dissolvenza (se no "task not freed"), un nome al giocatore, `VBlankIntrWait()` a
ogni fotogramma.

**`ProcessDma3Requests` non fa niente oltre la riga 224**: chiamata a mano in un test, prima
si aspetta `REG_VCOUNT == 160`. Se no, a seconda dell'ordine dei test, il buffer resta allocato
("menu.c: N bytes not freed", rosso in CI e verde in locale, #341).
