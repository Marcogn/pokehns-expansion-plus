# Piano: issue aperte (dicembre)

**Stato (11/12): piano scritto, nessuna fase fatta. **In coda**: l'utente
vuole prima [`story-quests.md`](story-quests.md), poi questo, poi
[`elite-four-quests.md`](elite-four-quests.md). Branch: `plan/open-issues-1`
(lo crea la prima `/next-phase` se manca).**

Raccoglie le issue aperte al 11/12 **tranne** #160 (de-capitalizzazione,
esclusa dall'utente) e #7 (ha già il suo piano,
[`test-suite.md`](test-suite.md)). Ogni issue ha contesto, piano e criteri
di accettazione già scritti su GitHub: qui solo decisioni, ordine e modelli.
Ogni fase chiude la sua issue (`Closes #N` nella PR della fase verso
`plan/open-issues-1`; l'issue si chiude col merge finale in `master`).

## 1. Cosa si fa

| Issue | Cosa |
| --- | --- |
| #150 | Cattura critica: sempre possibile, più probabile col Catching Charm; l'animazione solo per le critiche vere |
| #159 | Opzioni e Sfide: ON sempre a sinistra, OFF a destra, senza cambiare cosa è salvato |
| #149 | Surf: tenere B = andatura lenta e silenziosa, come a terra |
| #163 | Alfa: mai su caselle che il giocatore non può raggiungere |
| #146 | Riquadro PS dello shiny nel tema scuro: di nuovo riconoscibile |

## 2. Decisioni prese

Risposte dell'utente (11/12).

| # | Decisione |
| --- | --- |
| D1 | **#150: la cattura critica è sempre attiva, anche se rara**, e il **Catching Charm la rende molto più facile** (utente 11/12, esempio suo: 0,5 % senza, 10 % col Charm; numeri d'esempio, non decisi). Vale con EASY CATCH spenta (con EASY CATCH la cattura è già sicura). Oggi invece in HnS la critica esiste **solo** col Charm, che la moltiplica ×2 (`B_CATCHING_CHARM_BOOST` 100). **Quello che l'utente ha visto** (Victreebel alfa già catturato: la Ball trema una volta a mezz'aria e lo prende subito; Heracross e Aipom da Bottintesta, molte Ball) è la regola Gen 9 delle specie già catturate: un'animazione accesa **dopo** una cattura già riuscita, l'esito non cambia (§3). Secondo caso (11/12): Magikarp alfa con Ultra Ball, un tremolio a mezz'aria e preso subito; stessa regola (Magikarp già catturato), e con tasso 255 e Ultra Ball (`odds` 170 a PS pieni) la cattura riesce comunque circa 2 volte su 3: **niente di specifico degli alfa nel codice** (in lotta `isAlpha` pesa solo con ARCEUS FORMULAS, `battle_script_commands.c:11358`). Va tolta in HnS: l'animazione deve voler dire una critica vera. Lotta e lancio nel campo devono coincidere (già condividono `CriticalCapture`). **Le percentuali le sceglie l'utente in fase 1** da una tabella delle probabilità reali (dipendono anche dal tasso di cattura della specie, dalla Ball e dal Pokédex, §3). |
| D2 | **#159: ON / OFF**, ON a sinistra (la maggioranza delle righe di Opzioni). Cambia solo la posizione a schermo; il valore salvato e la polarità restano quelli di oggi. |
| D3 | **#149: B sul Surf = silenzioso**, come la camminata lenta a terra (`creeping`), se la verifica conferma che oggi non lo è. |
| D4 | **#163, #146**: nessuna scelta nuova; i punti aperti delle issue si decidono nella fase (per #146 l'utente sceglie fra i render). |
| D5 | **Alfa: difficoltà di cattura normale** (utente 11/12, dopo il caso del Magikarp, preso in lotta senza Charm): né più difficili né più facili di un Pokémon normale dello stesso livello. È già così con la formula classica; con ARCEUS FORMULAS resta il +4 di rango di Arceus (`arceus.md`). Nessuna modifica. |

## 3. Fatti verificati (11/12, `master` 5aaefb67)

- **#150**: `CriticalCapture` (`src/battle_script_commands.c:11417`) in HnS
  esce subito senza Charm (`:11427`, `#if IS_HNS`); con il Charm il tiro
  vale solo da 30/650 del Pokédex ottenibile in su, in cinque fasce
  (`:11449-11460`: ×0,5 / 1 / 1,5 / 2 / 2,5 sul valore di cattura `odds`,
  0-255, che già contiene tasso della specie, Ball, PS e stato), poi
  `odds / 6`: probabilità della critica = `min(255, odds × fascia) / 6 / 256`.
  Con `odds` basso (specie difficile, PS pieni) la critica è rarissima
  anche col Charm: la tabella della fase 1 lo mostra in numeri. La critica vera lascia **una sola
  scossa** da superare (`maxShakes = BALL_1_SHAKE`, `:11539`).
  `FinalizeCapture` (`:10907`) accende `isCriticalCapture` anche per
  `B_CRITICAL_CAPTURE_IF_OWNED >= GEN_9` (oggi `GEN_LATEST`,
  `include/config/battle.h:367`) e specie già catturata: gira **dopo** che
  la cattura è riuscita, quindi è **solo animazione**. Il lancio nel campo
  chiama la stessa `CriticalCapture` (`src/overworld_catch.c:1136`).
  Testi che dicono "il Charm attiva le critiche": `Route36_hns/scripts.inc:478`
  ("makes critical captures likelier": resta giusto), `docs/plus/FAQ.md:91`
  (da riscrivere), descrizione dell'oggetto da controllare.
- **#159**: le due coppie `sChoices_OnOff`/`sChoices_OffOn` in
  `src/option_menu.c` (~234, ~280) e `src/challenge_menu.c` (~342, ~347);
  i confronti a indice grezzo da rivedere sono elencati nell'issue.
  `docs/plus/OPTIONS.md` è generato (`tools/gen_options_doc.py`, CI).
- **#149**: `PlayerNotOnBikeMoving` (`src/field_player_avatar.c` ~911-940)
  accende `creeping` sul Surf solo durante la ricerca DexNav;
  `GetPlayerNoiseDistance` (`src/wild_encounter_ow.c` ~2410). Il Surf ha
  due velocità, nessuna lenta.
- **#163**: `TrySelectTileForOWE` / `TryMakeOWEAlpha` (`src/wild_encounter_ow.c`);
  regole in `.claude/rules/alpha.md` e `overworld_encounters.md`.
- **#146**: `sDarkShinyHealthboxPalGen3`/`Gen4` (`src/battle_gfx_sfx_util.c`);
  regole in `.claude/rules/battle_ui.md`.

## 4. Spazio misurato

ROM 95,46 % (CI di `master` 5aaefb67, 1 523 052 byte liberi): nessuna
fase aggiunge più di qualche KB. **Salvataggio: nessuna fase lo tocca**
(#159 cambia solo la visualizzazione, di proposito).

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **#150 cattura critica** (D1): tabella delle probabilità reali (tassi di cattura tipici × Ball × fasce del Pokédex, con e senza Charm) e scelta dell'utente di base e moltiplicatore; poi togliere in HnS il blocco senza Charm e la regola Gen 9 delle specie possedute; FAQ e testi | **Sonnet 5.5** | build verde; ROM strumentata o GDB: senza Charm le critiche capitano con la frequenza scelta e col Charm con quella scelta, contate su molti lanci in lotta **e** nel campo; una specie già catturata senza tiro critico **non** mostra più l'animazione |
| 2 | **#159 ON / OFF** (D2): mappa posizione a schermo ↔ valore salvato, descrizioni in pari, confronti a indice grezzo, `OPTIONS.md` rigenerato | **Opus 5.5** | build e CI verdi; screenshot di ogni scheda di Opzioni e Sfide nei due temi; un `.sav` vecchio carica con **ogni** impostazione uguale (confronto dei byte di `ChallengeSettings` e delle opzioni prima/dopo); il blocco a senso unico delle Sfide dal PC segue il valore, non la posizione. **Serve il `.srm`** |
| 3 | **#149 Surf silenzioso** (D3): prima la riproduzione (suono o vista?), poi andatura lenta del Surf con `creeping` | **Sonnet 5.5** | riproduzione documentata (chi nota il giocatore e quando, B tenuto e no, `autorunSurf` acceso e spento); dopo la modifica un Pokémon d'acqua a 3 caselle non si accorge col B tenuto; a terra e DexNav invariati |
| 4 | **#163 alfa raggiungibili**: ricerca limitata al rettangolo di spawn, solo dopo il tiro dell'alfa riuscito | **Opus 5.5** | criteri dell'issue: decine di spawn forzati (`Toggle Force Alpha`) su una mappa con erba recintata, mai nella parte chiusa; spawn normali su terra e Surf; nessun picco di frame misurato su un percorso grande |
| 5 | **#146 riquadro shiny scuro**: render dei riquadri veri (Gen 3 e 4), due o tre proposte, scelta dell'utente, contrasto misurato | **Sonnet 5.5** | screenshot shiny e non shiny, tema scuro, Gen 3 e 4, singola e doppia; contrasto del testo misurato sui pixel; tema chiaro invariato |
| 6 | **Revisione finale**: `/code-review` medio sull'intero diff, `CHANGELOG.md`, regole toccate (`alpha.md`, `overworld_catch.md`, `battle_ui.md`, `save.md` se serve), ROM consegnata | **Opus 5.5** | CI verde; ROM provata in emulatore col `.srm` dell'utente (opzioni invariate, una cattura, un alfa). **Serve il `.srm`** |

L'ordine mette prima le decisioni già prese e le fasi piccole; la 4 e la 5
sono indipendenti e si possono scambiare.

## 6. Scartato, e perché

- **#159 invertendo gli array**: capovolgerebbe il significato di ogni
  impostazione nei salvataggi esistenti (polarità, `save.md`).
- **#150 tenendo la regola Gen 9 anche nel lancio**: l'utente vuole che la
  critica sia un evento vero, non un'animazione.
- **#7 qui**: ha già un piano aperto con le sue fasi (`test-suite.md`).
