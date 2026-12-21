# Piano: editor di IV ed EV dal Tizio di Zafferanopoli (port da Team Aqua's Hideout)

**Stato (21/12): da iniziare.** Piano scritto il 19/12; il 21/12 **compresso da 5 a 2 fasi** (poco utilizzo settimanale) e completato con D6-D8. Nessuna fase fatta. Branch: `plan/ev-editor` (da creare dalla prima `/next-phase`, CLAUDE.md §10).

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
- **D6 — Opzione PLAYER IVs diversa da Normale (21/12, utente)**: la missione J ha **due rami**. *Opzione attiva*: niente Lv 100 né Hyper Training; il Tizio chiede subito i 100.000 ₽ e sblocca l'editor **solo per gli EV** (gli IV li decide l'opzione). Se in seguito l'opzione torna a Normale, dopo il pagamento il Tizio chiede di portare un Pokémon al **Lv 100** e da lì l'editor gestisce **anche gli IV**, senza passare dall'Hyper Training. *Opzione Normale*: il percorso di D3 (Lv 100 → Tappo d'Oro → pagamento → editor completo). Da confermare in fase 2 con l'utente: "e basta" = editor solo EV (lettura di questa sessione). **Il Lv 100 del ramo tardivo non dà il Tappo d'Oro** (utente, 21/12): sblocca subito gli IV nell'editor, l'Hyper Training non esiste più.
- **D9 — Tappi dopo lo sblocco (21/12, utente)**: da quando l'editor gestisce gli IV (in tutti e due i rami) i Tappi non servono più, e **il Tizio lo dice** nel dialogo, suggerendo di rivenderli. Prezzi di vendita **oggi**, misurati: `I_PRICE` = `GEN_LATEST` e `I_SELL_VALUE_FRACTION` = `GEN_3` (`include/config/item.h:16-17`), quindi vendita = prezzo / 2 (`GetItemSellPrice`, `src/item.c:1021`). Tappo 20.000 → **10.000 ₽**, Tappo d'Oro 60.000 → **30.000 ₽** (`src/data/items.h:2741, 2758`). L'utente aveva indicato 10k/20k: il Tappo coincide già. Il Tappo d'Oro oggi rende di più, e abbassarlo a 20k cambierebbe anche il prezzo d'acquisto dal montanaro di Via Vittoria. **Proposta: prezzi invariati**, da confermare in fase 2.
- **D7 — Pokémon già Hyper Trained (21/12)**: modificare l'IV di una statistica **spegne il flag Hyper Trained di quella statistica**: il valore mostrato è quello usato dal gioco.
- **D8 — Livello (21/12)**: l'editor si usa su **qualunque livello** (si è già pagato).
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
| 1 | **Schermata completa** (fasi 1+2 di prima): port da Team Aqua con il salto di 10 di Legacy; grafica ricavata da questo repo; temi chiaro, scuro e COLOR; `SetVBlankCallback` proprio e ritorno al campo; IV grezzi e flag Hyper Trained (D7); **modo "solo EV"** con gli IV mostrati ma bloccati (D6); apertura provvisoria da debug; % ROM prima/dopo | **Opus 5.5** | build verde con `UNUSED_ERROR=0`, % ROM nel piano; screenshot con 6 EV e 6 IV diversi in tema chiaro, scuro e un COLOR, più il modo solo EV; tetti 252/510/31 provati con un caso che fallirebbe senza il controllo; PS persi conservati; un Pokémon Hyper Trained (creato da debug): dopo la modifica di quell'IV il flag è spento e la statistica coincide con quella calcolata. **Senza `.srm`** |
| 2 | **Missione J a due rami, documentazione e chiusura** (fasi 3-5 di prima): flag di pagamento (pool missioni, a zero verificato), stati nuovi dopo `HYPER_STATE_DONE` e ramo con l'opzione attiva (D6, riletta a ogni dialogo come oggi), 100.000 ₽, `HyperService` sostituito dall'editor, testi del libro (`/add-quest` per la parte del libro); `CHANGELOG.md` con i crediti, regola `.claude/rules/ev_editor.md` e riga in CLAUDE.md §7, `quest_book.md` §J; poi `/code-review` medium sull'intero diff, ROM consegnata, PR `plan/ev-editor` → `master` | **Sonnet 5.5** | in emulatore, ramo Normale: soldi insufficienti (rifiuto, nessun ₽ tolto), pagamento (−100.000 ₽, missione chiusa, editor completo), seconda visita (gratis, niente Hyper Training). Ramo opzione attiva: pagamento subito, editor solo EV; opzione rimessa a Normale → richiesta del Lv 100 → IV sbloccati. **Un `.sav` con J già finita**: la missione si riapre e il Tappo non arriva due volte. CI verde, `/code-review` senza punti bloccanti. **Serve il `.srm`** (o un `.sav` con J finita fatto da debug) |

## 6. Aperti, trappole e scartato

**Decise il 21/12** (prima aperte qui): PLAYER IVs → D6, Hyper Trained → D7, livello → D8. Resta aperto solo: dopo il pagamento l'Hyper Training sparisce del tutto, anche con Tappi in borsa (proposta già nel piano, da non riaprire salvo l'utente).

**Trappole note:**
- Hyper Training = flag, non IV (§3): l'editor deve mostrare l'IV *effettivo* o spegnere il flag, altrimenti si vede un IV che il gioco ignora.
- Lo stato "completata" della J è derivato da `FLAG_SQ_HYPER_DONE`: cambiarlo riapre la missione a chi l'aveva finita (voluto, ma da provare con un `.sav` vero).
- `giveitem` sovrascrive `gStringVar1` e `0x8006/7` (`quest_book.md`): rifare il testo dopo.

**Scartato:**
- Voce nei menu squadra (D1) o nella Summary.
- Editor solo EV come unico modo (D4); resta solo come modo dell'opzione PLAYER IVs (D6).
- NPC nuovo (D3: stesso Tizio).
- Costo a ogni uso o limite di usi (D2).
