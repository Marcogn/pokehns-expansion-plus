# Piano: editor degli EV (port da Pokemon_Emerald_Legacy_Enhanced)

**Stato (19/12): da iniziare.** Piano scritto, nessuna fase fatta. Branch: `plan/ev-editor` (da creare dalla prima `/next-phase`, CLAUDE.md §10).

## 1. Cosa si fa

Dal menu di un Pokémon della squadra, una voce nuova apre una schermata a tutto
schermo in cui si **modificano gli EV** (solo EV, **niente IV**) del Pokémon,
con L/R per scorrere la squadra. La voce è **bloccata all'inizio**: la sblocca
una piccola missione del quest book (§2, D3).

Fonte: `src/ui_stat_editor.c` (1044 righe), `include/ui_stat_editor.h`,
`graphics/ui_menu/` del repo `Exclsior/Pokemon_Emerald_Legacy_Enhanced`
(commit `e967f8b`, 05/08/2025). Il README di quel repo la attribuisce a
**TeamAquasHideout** (wiki di pret, "Add a EV / IV Stat Editor UI"); il repo non ha un file di licenza
(`ls`), quindi il credito va in `CHANGELOG.md` e nel README di questo repo.

## 2. Decisioni prese (utente, 19/12)

- **D1 — Accesso**: voce nel **menu squadra**, come in Legacy (non nella Summary). Il menu squadra qui esiste in due versioni (classica, SWSH): la voce va in entrambe.
- **D2 — Costo**: gratis, con i limiti di gioco `MAX_PER_STAT_EVS` (252) e `MAX_TOTAL_EVS` (510) (`include/constants/pokemon.h:234-235`).
- **D3 — Sblocco**: missione con un NPC "allenatore di EV" a cui si portano oggetti da potenziamento (vitamine/piume). Quali oggetti, quanti, dove sta l'NPC: **da fissare in fase 3** (vedi §6, aperti).
- Solo EV: la tabella di Legacy modifica EV e IV nella stessa lista (`ui_stat_editor.c:785-786`); gli IV vanno tolti, non nascosti.

## 3. Fatti verificati

- **Legacy è pokeemerald, non expansion**: stesso `CalculateMonStats`, ma `ui_stat_editor.c` include header e API di pret (`src/ui_stat_editor.c:1-40`): le firme vanno confrontate una per una (CLAUDE.md §6).
- Legacy apre l'editor dal menu squadra: `src/party_menu.c:2728` aggiunge `MENU_STAT_EDIT` se `FlagGet(FLAG_ENABLE_STAT_EDITOR) && FlagGet(FLAG_SHOW_STAT_EDITOR)` e `numActions < 6`; `CursorCb_StatEdit` → `StatEditor_Init(ChangePokemonStatsPartyScreen_CB)` (`party_menu.c:4385-4400`); il ritorno è `CB2_ReturnToPartyMenuFromStatEdit`.
- La modifica: `ChangeAndUpdateStat()` (`ui_stat_editor.c:~885-910`) fa `SetMonData` + `CalculateMonStats` e **mantiene i PS persi** quando si cambia l'EV dei PS (clamp a 0 se negativo): va tenuto.
- Grafica Legacy: `graphics/ui_menu/` = `background_tileset.png/.bin`, `background_pal.pal`, `selector.png`, quattro icone tasto (A, B, R, D-pad), tutte piccole (≤ 2 KB ciascuna). **Le palette sono tarate sulla grafica di Legacy**: regola §2, si ricavano da questo repo e si renderizzano prima di scriverle.
- Questo repo **non ha** un editor degli EV (`grep` su `src/` e sui piani: nessun risultato); ha l'Hyper Training della missione J (`side-quests.md`, IV), che è un'altra cosa.
- Questo repo ha **due menu squadra** (`src/party_menu.c`, `src/swsh_party_menu.c`) con 301 funzioni condivise in `src/party_menu_shared.inc.c` (`party-menu-dedup.md`): una voce nuova va in entrambi, e `sCursorOptions[]` (`party_menu_shared.inc.c:787`) è il punto in cui le azioni si agganciano.
- Quest book: missioni secondarie A-N (`side-quests.md` §1) più la O di Bellocchio (`quest_book.md`); la prossima lettera libera è **P** (da confermare in fase 3). Var `VAR_SQ_<MISSIONE>`, flag in `include/constants/flags.h`, ricetta in `docs/plans/quest-log.md` §6 e skill `/add-quest`.
- **Non si può costruire la ROM in questa sessione**: manca `arm-none-eabi-gcc` (`make hns` si ferma su `trainerproc`, errore 127). Lo spazio ROM in §4 va quindi misurato nella fase 1 su una sessione con la toolchain.

## 4. Spazio da misurare (non ancora misurato)

- **ROM**: soglie CI 98% avviso, 99,5% errore (`.claude/rules/megas.md`); le mega da sole arrivano a 99,46%. L'editor pesa grosso modo il sorgente (1044 righe) più ~3 KB di grafica compressa: **cifra da misurare** con `make hns` prima e dopo la fase 1, come fa `build.yml`. Se supera il 99,5% il piano si ferma lì.
- **Salvataggio**: nessun campo nuovo. Lo sblocco è un flag (e una var di missione) già nelle aree libere; **verificare** in fase 3 che il flag scelto sia a zero (`save.md`, polarità: zero = bloccato = comportamento di prima).
- **VRAM/palette**: schermata a sé, con il suo `SetVBlankCallback`; teme chiaro/scuro/COLOR (§5, fase 2).

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Port della schermata solo EV**: `ui_stat_editor.c/.h`, grafica ricavata da questo repo, IV tolti; aperta per ora da una voce provvisoria (debug o menu squadra con flag di prova); misura ROM prima/dopo | **Sonnet 5.5** | build verde con `UNUSED_ERROR=0`; percentuale ROM annotata nel piano; screenshot in emulatore della schermata con 6 EV diversi; i PS persi sono conservati; tetti 252/510 verificati con un caso che fallirebbe senza il controllo. **Non serve il `.srm`** |
| 2 | **Menu squadra** (classico + SWSH): voce `STAT`/EV in `sCursorOptions[]`, condizione di visibilità (flag di sblocco), ritorno al menu sullo stesso Pokémon; temi chiaro, scuro e COLOR della schermata | **Opus 5.5** | screenshot in entrambi i menu squadra e nei due temi + un COLOR; voce assente a flag spento e un `.sav` vecchio carica con la voce assente; `numActions` a 6 non taglia altre voci. **Serve il `.srm`** per la prova a flag acceso (o flag da debug R+START) |
| 3 | **Missione di sblocco** (lettera P, voce nel quest book): NPC, oggetti richiesti, flag/var, premio = lo sblocco; `/add-quest` | **Sonnet 5.5** | missione accettata, avanzata, completata in emulatore con screenshot del quest book; dopo il completamento la voce compare nel menu squadra; prima, no. **Serve il `.srm`** |
| 4 | **Documentazione**: `CHANGELOG.md` (con il credito a TeamAquasHideout e a Legacy), regola `.claude/rules/ev_editor.md` (+ indice CLAUDE.md §7), `docs/plus/` (FAQ/OPTIONS se serve), riga nell'indice dei piani | **Haiku 5.5** | `/doc-sync` senza voci mancanti; la CI di `OPTIONS.md` passa |
| 5 | **Revisione finale**: `/code-review` a livello medium sull'intero diff, punti aperti provati in emulatore, ROM consegnata, PR `plan/ev-editor` → `master` (CLAUDE.md §10) | **Opus 5.5** | CI verde, `/pr-review`, ROM completa da 32 MB provata in emulatore |

## 6. Aperti e scartato

**Da decidere con l'utente prima della fase 3:**
- **Oggetti e luogo della missione**: quali oggetti (es. una vitamina per ogni statistica? le piume?), quanti, dove sta l'NPC; se condividere l'NPC di J (Hyper Training) o averne uno nuovo.
- **Nome della voce** nel menu squadra (in Legacy è "Stat Editor").
- **Se il tetto di 510 è un obbligo dell'editor** o solo avviso: Legacy non l'ho verificato (da leggere in fase 1).

**Scartato:**
- Editor anche degli IV (l'utente chiede solo EV; l'Hyper Training di J copre già gli IV).
- Accesso dalla Summary (D1: si è scelto il menu squadra).
- Costo in soldi o limite di usi (D2).
