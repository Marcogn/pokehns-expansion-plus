# Piano: editor di IV ed EV dal Tizio di Zafferanopoli (port da Team Aqua's Hideout)

**Stato (21/12): fasi 1 e 2 fatte**; resta la chiusura: PR `plan/ev-editor` → `master` (CI verde, `/code-review`, ROM del branch). Piano scritto il 19/12; il 21/12 compresso da 5 a 2 fasi e completato con D6-D8. Branch: `plan/ev-editor` (creato il 21/12, CLAUDE.md §10).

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
- **D10 — PLAYER EVs = NO (21/12, utente, dalla review di #248)**: finché vale la sfida (EV bloccati fino a Rosso, come lotte e vitamine) la colonna EV dell'editor è bloccata; se lo sono anche gli IV il Tizio rifiuta e dice perché.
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
- La sessione del 19/12 non aveva `arm-none-eabi-gcc`; il 21/12 si installa con `apt-get` (pacchetti di `build.yml`) e `make hns` va. Spazio misurato in §5.1.

## 4. Spazio da misurare (non ancora misurato)

- **ROM**: soglie CI 98% avviso, 99,5% errore (`.claude/rules/megas.md`; le mega da sole: 99,46%). Si misura con `make hns` prima/dopo la fase 1, come `build.yml`. Oltre il 99,5% il piano si ferma.
- **Salvataggio**: nessun campo nuovo. Un flag di pagamento nel pool delle missioni (a zero = non pagato = comportamento di prima, `save.md`).
- **VRAM/palette**: schermata a sé con il suo `SetVBlankCallback`, e `LoadPalette` mai fra una dissolvenza al nero e la schermata dopo (CLAUDE.md §6).

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Schermata completa** (fasi 1+2 di prima): port da Team Aqua con il salto di 10 di Legacy; grafica ricavata da questo repo; temi chiaro, scuro e COLOR; `SetVBlankCallback` proprio e ritorno al campo; IV grezzi e flag Hyper Trained (D7); **modo "solo EV"** con gli IV mostrati ma bloccati (D6); apertura provvisoria da debug; % ROM prima/dopo | **Opus 5.5** | build verde con `UNUSED_ERROR=0`, % ROM nel piano; screenshot con 6 EV e 6 IV diversi in tema chiaro, scuro e un COLOR, più il modo solo EV; tetti 252/510/31 provati con un caso che fallirebbe senza il controllo; PS persi conservati; un Pokémon Hyper Trained (creato da debug): dopo la modifica di quell'IV il flag è spento e la statistica coincide con quella calcolata. **Senza `.srm`** |
| 2 | **Missione J a due rami, documentazione e chiusura** (fasi 3-5 di prima): flag di pagamento (pool missioni, a zero verificato), stati nuovi dopo `HYPER_STATE_DONE` e ramo con l'opzione attiva (D6, riletta a ogni dialogo come oggi), 100.000 ₽, `HyperService` sostituito dall'editor, testi del libro (`/add-quest` per la parte del libro); `CHANGELOG.md` con i crediti, regola `.claude/rules/ev_editor.md` e riga in CLAUDE.md §7, `quest_book.md` §J; poi `/code-review` medium sull'intero diff, ROM consegnata, PR `plan/ev-editor` → `master` | **Sonnet 5.5** | in emulatore, ramo Normale: soldi insufficienti (rifiuto, nessun ₽ tolto), pagamento (−100.000 ₽, missione chiusa, editor completo), seconda visita (gratis, niente Hyper Training). Ramo opzione attiva: pagamento subito, editor solo EV; opzione rimessa a Normale → richiesta del Lv 100 → IV sbloccati. **Un `.sav` con J già finita**: la missione si riapre e il Tappo non arriva due volte. CI verde, `/code-review` senza punti bloccanti. **Serve il `.srm`** (o un `.sav` con J finita fatto da debug) |

### 5.1 Fase 1, com'è stata fatta (21/12)

- **File**: `src/ui_stat_editor.c`, `include/ui_stat_editor.h`; `special OpenStatEditor` (`data/specials.inc`); tre voci di debug in `Party → Edit Pokemon` (`Hyper Train All`, `Stat Editor`, `Stat Editor (EVs)`, script in `data/scripts/debug.inc`). Fatti e trappole: `.claude/rules/ev_editor.md` (nuova, riga in CLAUDE.md §7).
- **Port**: logica di Team Aqua riscritta, non copiata riga per riga: celle invece dello sprite selettore, tetti in `GetCellMax`, passi ±1 / ±10 (Legacy) / Max / 0. **Nessuna grafica di Team Aqua**: sfondo a tinta unita, pannelli con la cornice del giocatore, glifi dei tasti del font; chiaro, scuro e COLOR passano da `ApplyUiThemeTextPalette` / `ApplyUiThemeWindowFramePalette` più 6 entry proprie (pal 15, 10-15).
- **Differenze volute dal sorgente**: D7 (IV effettivo, flag spento alla modifica); modo solo EV (D6: IV attenuati, il cursore non ci arriva, titolo "EV EDITOR" e "IVs: PLAYER IVs"); PS con minimo 1 (il sorgente poteva mettere KO); Uova saltate con L/R; tasti ripetuti tenendo premuto (`JOY_REPEAT`); nickname invece del nome della specie; natura effettiva (`MON_DATA_HIDDEN_NATURE`, come la summary).
- Screenshot dei quattro temi: `docs/screenshots/stat_editor.png`.
- **Spazio**: master `2090c99` 32.221.012 byte (96,03%); con la fase 32.225.140 (96,04%), **+4.128 byte**. Misura come `build.yml`.
- **Verifica in mGBA** (partita nuova, Wobbuffet Lv 100 da `Set Party`, poi Uovo e Charmeleon da `Give X`):
  - 6 EV e 6 IV diversi (200/10/70/6/50/174; 0/21/11/30/5/31) in chiaro DEFAULT, poi scuro DEFAULT, Oro scuro, Cristallo chiaro; solo EV in Cristallo chiaro. EV salvati confermati da `Check EVs`.
  - Tetti, ognuno con un caso che senza il controllo darebbe altro: totale 510 → "Max" sull'EV dei PS resta 0 (sarebbe 252); totale 6 → "Max" dà 252 (sarebbe 504); altri cinque a 336 → "Max" sulla Velocità dà 174 (sarebbe 252); IV a 31 → R resta 31.
  - Statistiche controllate a mano con la formula (PS 571 con IV 31 / EV 200; 540 con IV 0; Velocità 130 con natura Audace).
  - D7: `Hyper Train All`, tutti gli IV a 31 in blu; IV della Difesa a 30 → colore normale (flag spento) e Difesa 169 → 168, che col flag acceso sarebbe rimasta 169.
  - PS letti e scritti in RAM con GDB (`gPlayerParty` + 86): 300/571, EV PS 200 → 0: **250/521** (senza la correzione 300/521); 10/521, IV PS (Hyper Trained) → 0: **1/490** (il sorgente: 0); 0/490, IV → 31: **0/521**.
  - Ritorno al campo: lo script riprende e chiude (`releaseall`), il menu Start risponde.
- Una volta, la prima dopo `Set Party`, A nel menu squadra è tornato al campo senza editor: lo screenshot del menu non mostrava il cursore sul Pokémon, quindi con ogni probabilità ha scelto "annulla" (`VAR_0x8004` ≥ 6). Mai più ripetuto in una decina di aperture.

**Handoff per la fase 2 (Sonnet 5.5)**

- Lo script del Tizio chiama: `special ChoosePartyMon` / `waitstate` / rifiuto se `VAR_0x8004` ≥ `PARTY_SIZE` **o se è un Uovo** (l'editor non rifiuta un Uovo: salta al Pokémon dopo, che per il giocatore sarebbe una sorpresa) / `setvar VAR_0x8005` (`TRUE` = solo EV, cioè opzione PLAYER IVs ≠ Normale o Lv 100 tardivo non ancora fatto, D6) / `special OpenStatEditor` / `waitstate`. Modello in `Debug_EventScript_OpenStatEditor`.
- `VAR_0x8005` passa intatta attraverso `ChoosePartyMon` (provato dal debug). Va decisa **a ogni dialogo**, come `Hyper_GetState` rilegge l'opzione.
- Le voci di debug restano utili per la fase 2 (Hyper Trained); decidere se tenerle.
- `CHANGELOG.md` non toccato (la fase 1 non si vede senza debug): crediti a Team Aqua's Hideout e Legacy Enhanced nella voce della fase 2. Lo `/add-quest` e `quest_book.md` §J sono fase 2.
- Non serve toccare il salvataggio per la schermata: il flag di pagamento è il solo dato nuovo.

### 5.2 Fase 2, com'è stata fatta (21/12)

- **Codice**: `Hyper_GetState` (`src/side_quests.c`) calcola sette stati `HYPER_STATE_*` (`include/constants/side_quests.h`) **a ogni dialogo**, opzione PLAYER IVs compresa: NEW / ACTIVE / DONE (tappo dato, non pagato) / PAY (opzione attiva, non pagato) / EDITOR / EDITOR_EV (pagato, opzione attiva) / LATE (pagato, opzione tornata Normale, IV ancora chiusi). Special nuovi: `Hyper_MarkPaid`, `Hyper_TryUnlockIvs`, `Hyper_PrepareEditor`; script in `SaffronCity_hns/scripts.inc` (`HyperRoute`). Flag `FLAG_SQ_HYPER_PAID` 0x4D4 e `FLAG_SQ_HYPER_IV_UNLOCKED` 0x4D5: zero nei vecchi salvataggi per il passo 17 (nessun altro branch li usa, controllato), nessun byte nuovo nel salvataggio.
- **Scelte della sessione** (da confermare dall'utente): nello stato DONE il Tizio chiede a ogni visita "vuoi l'editor?" (SÌ = paga, NO = il vecchio servizio Hyper Training, finché non si paga); nel ramo tardivo un Pokémon non Lv 100 apre comunque l'editor **solo EV** (non si resta bloccati); D9 prezzi invariati, testi con 10.000 / 30.000 ₽. Il libro ha due step (Lv 100, pagamento): con l'opzione attiva si parte dal secondo. Il punto esclamativo (`side_quest_marks.c`) vale anche per PAY non ancora accettato.
- **Testi** del Tizio nella stessa voce di quelli dell'utente: da rileggere.
- **Verifica in mGBA** (ROM di `plan/ev-editor` + `claude/trusting-faraday-j5rauu`, **`.sav` dell'utente** `Mark`, 6 medaglie): il suo salvataggio ha **PLAYER IVs attivo e J mai accettata** e 50.000 ₽ al Tizio. Con una ROM strumentata usa-e-getta (scenari che impostano opzione, flag e soldi; non committata):
  - `.sav` vero: intro PAY, "Hyper Training was added to the Quest Book", **rifiuto per soldi insufficienti** (nessun ₽ tolto); seconda visita: testo breve `PayAsk`.
  - J **già finita** (DONE, 50.000 ₽): offerta, SÌ → rifiuto; NO → vecchio servizio ("Lv. 100"). Libro: **missione riaperta, step 1** "Pay the black belt 100,000…". Il Tappo d'Oro non si ridà (DONE salta il promemoria).
  - DONE con 150.000 ₽ → pagamento (**50.000 ₽** dalla scheda allenatore), "Sell them!", editor completo; seconda visita: editor diretto, niente Hyper Training.
  - Opzione attiva con 150.000 ₽ → pagamento subito, **nessun** testo sui Tappi, editor "EV EDITOR" con IV grigi.
  - Opzione tornata Normale dopo il pagamento: testo "late", Vileplume Lv 38 → editor solo EV; Lv 100 → "The IVs are open to you, forever!" + Tappi, editor completo, e alla visita dopo l'editor è diretto (flag persistito).
- **Spazio**: 32.224.868 byte (96,04%) con la fase 2, misura come `build.yml` (+3.856 rispetto ai 32.221.012 di `master` misurati in fase 1: `master` nel frattempo si è mosso).
- **Non provato**: il ramo "opzione Normale, mai accettata" (intro/Lv 100/Tappo) è invariato nel codice ma non rigiocato; il Lv 100 con Uovo in squadra (`Hyper_PrepareEditor` rifiuta l'Uovo, non cliccato).
- **Aperti**: etichetta "IVs: PLAYER IVs" imprecisa nel ramo tardivo e "!" che si aggiorna al cambio mappa (`.claude/rules/ev_editor.md`).

### 5.3 Chiusura: review di #248 e D10 (21/12)

- `/code-review` medium sull'intero piano: un solo punto, l'editor scavalcava la sfida **PLAYER EVs = NO**. Deciso con l'utente (D10): colonna EV bloccata. `VAR_0x8005` diventa una maschera (`STAT_EDITOR_LOCK_IVS` = 1, compatibile col vecchio `TRUE`; `STAT_EDITOR_LOCK_EVS` = 2): titolo "IV EDITOR", "EVs: PLAYER EVs", EV in grigio, il cursore parte dagli IV. Entrambi bloccati: rifiuto del Tizio (`Hyper_CanEditAnything`, `HYPER_EDITOR_LOCKED`).
- **Verifica in mGBA** (`.sav` dell'utente, ROM strumentata usa-e-getta come in 5.2): opzione IV attiva + NO EVs → rifiuto prima della scelta; IV completi + NO EVs → "IV EDITOR", Sinistra non raggiunge gli EV, IV dei PS 31 → 0 = PS 116 → 105 (Lv 38: 31 × 38 / 100 = 11); ramo tardivo + NO EVs + Lv 38 → rifiuto dopo la scelta; senza sfide → editor completo invariato.
- Review di #249: due incoerenze di testo, corrette e provate in mGBA. (1) Ramo tardivo + NO EVs: il Tizio prometteva "EVs, for any!" e rifiutava un Lv 38 col testo dei due blocchi; ora "EVs wait for RED!" e "That one isn't at LV. 100!". (2) Opzione IV + NO EVs: vendeva per 100.000 ₽ un editor che non poteva far nulla fino a Rosso; ora rifiuta di venderlo ("Come back then!"), non aggiunge la missione e il "!" è spento.
- Spazio: 32.225.284 byte (96,04%) prima della review di #249.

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
