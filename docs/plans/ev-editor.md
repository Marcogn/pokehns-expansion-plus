# Piano: editor di IV ed EV dal Tizio di Zafferanopoli (port da Team Aqua's Hideout)

**Stato (19/12): da iniziare.** Piano scritto e **riscritto lo stesso giorno** dopo la decisione D1 dell'utente (niente menu squadra: l'editor lo fa solo l'NPC dell'Hyper Training). Nessuna fase fatta. Branch: `plan/ev-editor` (da creare dalla prima `/next-phase`, CLAUDE.md §10).

## 1. Cosa si fa

La missione J ("Allenamento Hyper", `side-quests.md`) ha oggi un solo traguardo: portare al Tizio di Zafferanopoli un Pokémon al Lv 100, ricevere il Tappo d'Oro e poi usare il suo Hyper Training. Il piano la estende:

1. **Come oggi**: Lv 100 → Tappo d'Oro → Hyper Training (primo gratis, poi con Tappi).
2. **Nuovo**: dopo il Tappo d'Oro la missione **resta aperta**. Pagando **100.000 ₽ una tantum** al Tizio, la missione si **chiude** e lui offre l'**editor di IV ed EV** (schermata a tutto schermo di Team Aqua's Hideout), **gratis** per sempre. **L'Hyper Training sparisce per sempre**: l'editor lo sostituisce.
3. L'editor **non è in nessun menu**: si apre solo parlando con il Tizio.

## 2. Decisioni prese (utente, 19/12)

- **D1 — Accesso**: solo dal Tizio (script), nessuna voce nei menu squadra né nella Summary. (Prima era "voce nel menu squadra": superata.)
- **D2 — Costo**: sblocco **100.000 ₽ una tantum**; poi gratis, con i limiti di gioco (EV 252 per statistica e 510 totali, IV 31: `MAX_PER_STAT_EVS`, `MAX_TOTAL_EVS`, `MAX_PER_STAT_IVS`).
- **D3 — Missione**: la J esistente, non una nuova. Fa due tappe: Lv 100 + Tappo d'Oro (com'è), poi il pagamento. Chiusa al pagamento.
- **D4 — IV ed EV**: l'editor gestisce **entrambi** (le prime righe di questa sessione dicevano "solo EV": superato). L'Hyper Training si elimina dopo lo sblocco.
- **D5 — Sorgente**: Team Aqua's Hideout (§3), più la modifica di Legacy "salto di 10 punti" (§3). Credito a entrambi nel `CHANGELOG.md` e nel README.

## 3. Fatti verificati

**Sorgente**
- Pagina del wiki di pret "Add a EV / IV Stat Editor UI": rimanda al ramo `sandbox` di `TeamAquasHideout/pokeemerald`; nessun autore, nessuna licenza, un contatto Discord. File: `src/ui_stat_editor.c` (1033 righe, ultimo commit `969279d`, 17/05/2025), `include/ui_stat_editor.h`, `graphics/ui_menu/`.
- **Usa già `MAX_PER_STAT_EVS`, `MAX_TOTAL_EVS`, `MAX_PER_STAT_IVS`** e blocca il totale a 510. Il ramo apre dal menu squadra, ma `StatEditor_Init(MainCallback)` prende **la strada di ritorno** (`savedCallback`) e legge lo slot da `gSpecialVar_0x8004`: si apre da uno script dopo `ChoosePartyMon`, con ritorno al campo.
- **Legacy Enhanced** (`Exclsior/Pokemon_Emerald_Legacy_Enhanced`, commit `e967f8b`) è lo stesso file con 85 righe diverse: testo "Save & Back", `GetNature(mon, TRUE)` (firma di quel repo), tetti scritti a mano (255 per statistica: peggio) e i **salti di 10 punti** (`BULK_INCREASE_DECREASE_AMOUNT`, due stati di input in più). Si prende **solo** il salto di 10, riscritto sui tetti giusti.
- La modifica applica `SetMonData` + `CalculateMonStats` e **mantiene i PS persi** quando cambia l'EV dei PS: va tenuta.

**Questo repo**
- NPC: `SaffronCity_EventScript_HyperTrainer` (`data/maps/SaffronCity_hns/scripts.inc:192`), `LOCALID_SAFFRON_HYPER_TRAINER`; stati `HYPER_STATE_*` (`include/constants/side_quests.h:62-65`), `Hyper_GetState` (`src/side_quests.c:585`) che rilegge **a ogni dialogo** l'opzione di sfida PLAYER IVs (`tx_Challenges_MaxPartyIVs`, `include/global.h:316`: 0 = normale, IV casuali; 1 = tutti 31; 2 = 30-31, `src/pokemon.c:3270-3290`) e rifiuta se è **diversa da Normale** (D8 di `side-quests.md`). Non riguarda i valori degli IV di un Pokémon: ogni IV casuale va da 0 a 31 e può essere 0, quindi l'editor deve mostrare e accettare anche lo 0.
- Missione: `QUEST_HYPER`; **lo stato "completata" è derivato da `FLAG_SQ_HYPER_DONE`** (`src/data/quests.h:943-952`), non salvato a parte; un solo passo (`sHyperSteps`) e un `done`. Flag `FLAG_SQ_HYPER_ACCEPTED/DONE/FREE_USED` = `SIDE_QUEST_FLAGS_START + 2..4` (`include/constants/flags_hns.h:1204-1206`); nel pool 0x498-0x4D3 l'ultimo usato è +15, quindi il pagamento ha un flag libero da **verificare a zero** (`save.md`).
- **Il Hyper Training di qui non cambia gli IV**: imposta `MON_DATA_HYPER_TRAINED_*`, e `CalculateMonStats` (`src/pokemon.c:3831`) usa **31** quando il flag è acceso. L'editor scrive invece gli IV grezzi: **trappola** (§6).
- Servizio attuale: `SaffronCity_EventScript_HyperService` (primo gratis, poi Tappo/Tappo d'Oro); l'NPC non vende Tappi (D5 di `side-quests.md`, li vende il montanaro a Via Vittoria).
- Soldi: `MAX_MONEY` 9.999.999 (`include/money.h:4`); macro `checkmoney`/`removemoney` in `asm/macros/event.inc:1403-1411`.
- **Non si può costruire la ROM in questa sessione**: manca `arm-none-eabi-gcc` (`make hns` si ferma su `trainerproc`, errore 127). Spazio ROM da misurare in fase 1.

## 4. Spazio da misurare (non ancora misurato)

- **ROM**: soglie CI 98% avviso, 99,5% errore (`.claude/rules/megas.md`; le mega da sole: 99,46%). Si misura con `make hns` prima/dopo la fase 1, come `build.yml`. Oltre il 99,5% il piano si ferma.
- **Salvataggio**: nessun campo nuovo. Un flag di pagamento nel pool delle missioni (a zero = non pagato = comportamento di prima, `save.md`).
- **VRAM/palette**: schermata a sé con il suo `SetVBlankCallback`, e `LoadPalette` mai fra una dissolvenza al nero e la schermata dopo (CLAUDE.md §6).

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Port della schermata** (IV ed EV) da Team Aqua, con salto di 10 di Legacy; grafica ricavata da questo repo; apertura provvisoria da debug; misura ROM prima/dopo | **Sonnet 5.5** | build verde con `UNUSED_ERROR=0`; % ROM annotata nel piano; screenshot con 6 EV e 6 IV diversi; tetti 252/510/31 provati con un caso che fallirebbe senza il controllo; PS persi conservati. **Senza `.srm`** |
| 2 | **Integrazione col gioco**: temi chiaro, scuro e COLOR; **IV grezzi e flag di Hyper Training** (§6); ritorno al campo; `SetVBlankCallback` proprio | **Opus 5.5** | screenshot nei due temi e in un COLOR; un Pokémon già Hyper Trained: l'editor non mostra un IV che il gioco non usa e dopo la modifica la statistica coincide con quella calcolata (caso che fallisce senza la correzione). **Serve il `.srm`** (o un Pokémon Hyper Trained creato da debug) |
| 3 | **Missione J a due tappe e Tizio**: flag di pagamento, nuovo stato dopo `HYPER_STATE_DONE`, 100.000 ₽, chiusura della missione, `HyperService` sostituito dall'editor, testi del libro; `/add-quest` per la parte del libro | **Sonnet 5.5** | in emulatore: pagare con soldi insufficienti (rifiuto, niente soldi tolti), pagare (−100.000 ₽, missione chiusa, editor aperto), riparlargli (editor gratis, nessun Hyper Training). **Un `.sav` con J già finita** riapre la missione (stato derivato) e il Tappo non viene dato due volte. **Serve il `.srm`** |
| 4 | **Documentazione**: `CHANGELOG.md` (credito a Team Aqua's Hideout e a Legacy), regola `.claude/rules/ev_editor.md` e riga in CLAUDE.md §7, `quest_book.md` §J, FAQ | **Haiku 5.5** | `/doc-sync` senza voci mancanti; CI `OPTIONS.md` verde |
| 5 | **Revisione finale**: `/code-review` livello medium sull'intero diff, punti aperti provati, ROM completa consegnata, PR `plan/ev-editor` → `master` (CLAUDE.md §10) | **Opus 5.5** | CI verde, `/pr-review`, ROM da 32 MB provata in emulatore |

## 6. Aperti, trappole e scartato

**Da decidere con l'utente (con la mia proposta):**
- **Opzione PLAYER IVs diversa da Normale**: oggi il Tizio rifiuta tutto (D8). L'editor tocca gli IV, quindi *proposta*: stesso rifiuto per tutto, nessun ramo nuovo; l'alternativa è lasciare solo gli EV con l'opzione attiva.
- **Livello 100**: l'Hyper Training lo richiedeva; *proposta*: l'editor **no**, perché si paga 100.000 ₽.
- **Giocatori che hanno già pagato Tappi**: nessun rimborso; i Pokémon già Hyper Trained mantengono lo stato finché non si edita lo IV (*proposta*: modificare uno IV spegne il flag Hyper Trained di quella statistica, da provare in fase 2).
- **Chiusura del Hyper Training**: dopo il pagamento sparisce del tutto, anche con Tappi in borsa (che restano utili come oggetti).

**Trappole note:**
- Hyper Training = flag, non IV (§3): l'editor deve mostrare l'IV *effettivo* o spegnere il flag, altrimenti si vede un IV che il gioco ignora.
- Lo stato "completata" della J è derivato da `FLAG_SQ_HYPER_DONE`: cambiarlo riapre la missione a chi l'aveva finita (voluto, ma da provare con un `.sav` vero).
- `giveitem` sovrascrive `gStringVar1` e `0x8006/7` (`quest_book.md`): rifare il testo dopo.

**Scartato:**
- Voce nei menu squadra (D1) o nella Summary.
- Editor solo EV (D4).
- NPC nuovo (D3: stesso Tizio).
- Costo a ogni uso o limite di usi (D2).
