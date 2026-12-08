# Piano: meno codice copiato fra i due menu squadra

**Stato (08/12): chiuso, fasi 1-4 fatte (§5.1-§5.4).** Branch: `plan/party-menu-dedup`; la fase 1 è entrata in `master` con #128,
le 2-4 con la PR di chiusura `plan/party-menu-dedup` → `master`. Una fase per sessione (§5).

## 1. Cosa si fa

Il menu squadra esiste in due varianti compilate insieme (opzione `PARTY
MENU`, `.claude/rules/party_menu.md`): `src/party_menu.c` (classico) e
`src/swsh_party_menu.c` (SwSh, da Soulgold). La seconda è nata come copia
della prima: oggi **291 funzioni sono identiche** (~3 700 righe) e un fix va
scritto due volte; quando se ne scrive uno solo le varianti divergono senza
che nessuno lo veda (il toggle del follower mancava nella SwSh, le caramelle
applicate due volte erano solo nella SwSh).

Il piano porta le funzioni identiche in **un solo file sorgente**, incluso da
tutte e due le varianti, e rilegge le piccole divergenze per trovare i fix
rimasti a metà. Il giocatore non vede niente, salvo i fix portati (fase 3).

## 2. Decisioni prese (utente, 08/12)

| # | Decisione |
| --- | --- |
| D1 | **Solo il sorgente si condivide.** Le funzioni identiche vanno in un file incluso da entrambe le varianti, che le compilano ognuna con i propri `static`: ROM e comportamento invariati. Scartati il codice compilato una volta e la rimozione del menu classico (§6). |
| D2 | **Le divergenze piccole si rileggono** (89 funzioni con al più 10 righe diverse): un fix rimasto in una variante si porta nell'altra, con prova in emulatore; una differenza voluta si annota. Le 36 funzioni molto diverse (oltre 10 righe) restano separate. |

## 3. Fatti verificati (08/12, `master` @ `a5486df6`)

**Misura.** Corpo di ogni funzione definita a colonna 0 (riga della firma che
finisce con `)`, riga dopo `{`, fino alla `}` che chiude), righe senza spazi
iniziali e finali, prefissi `ClassicPartyMenu_`/`SwShPartyMenu_` tolti;
confronto per nome.

| | SwSh | classico |
| --- | --- | --- |
| funzioni | 519 | 435 |
| stesso nome in tutte e due | 416 | 416 |
| identiche | 291 (3 688 righe) | 291 |
| stesso nome, corpo diverso | 125 | 125 |
| solo in questa variante | 103 | 19 |

Righe cambiate delle 125 divergenti (`difflib`, max dei due lati per blocco):
49 con 1-3, 40 con 4-10, 20 con 11-30, 16 oltre 30 (le più grandi:
`ReloadPartyMenu` 80, `SetPartyMonFieldSelectionActions` 79, `ShowPartyMenu`
68, `ItemUseCB_Medicine` 62, `UpdatePartySelectionDoubleLayout` 56,
`ItemUseCB_RareCandy` 54).

**Come sono compilate le varianti.**

- Ognuna definisce `PARTY_MENU_VARIANT_CLASSIC` / `_SWSH` e include
  `include/party_menu_variant.h` (`party_menu.c:4-5`,
  `swsh_party_menu.c:4-5`), che rinomina ogni funzione pubblica con un
  prefisso; `src/party_menu_dispatch.c` tiene l'API pubblica e lo stato
  condiviso (`gPartyMenu`, `gSelectedOrderFromParty`...) e sceglie la
  variante leggendo `challengeSettings.partyMenuStyle`. Header e dispatcher
  si aggiornano **a mano** (`tools/gen_party_menu_variant.py` elenca solo i
  simboli).
- Delle 291 identiche, **71 sono pubbliche** (rinominate dalla macro: il
  testo è lo stesso, il simbolo no) e **220 `static`** nella SwSh (219 nel
  classico). **51** leggono dati `static` della propria variante (per esempio
  `sPartyMenuInternal`, `sPartyMenuBoxes`): condivisibili nel sorgente, non
  nella ROM.
- **Prototipi**: delle `static` identiche, 36 (SwSh) e 38 (classico) non
  hanno un prototipo in testa al file. Un file incluso in un punto solo
  richiede che ogni funzione chiamata sia dichiarata prima: vanno aggiunti.
- **`*.inc.c` non si compila da sé**: `C_SRCS` li esclude (`Makefile:322`),
  quindi `src/party_menu_shared.inc.c` è incluso e non diventa un `.o`.
  Nessun file del repo usa ancora questa convenzione.
- **Le dipendenze seguono l'include**: `scaninc` risolve gli `#include "..."`
  relativi a `src/` (`build/hns/src/quest_log.d` elenca
  `src/data/quests.h`), quindi un cambio al file condiviso ricompila tutte e
  due le varianti.
- `-Werror -Wall` (`Makefile:179`): una `static` del file condiviso che una
  variante non chiama è `-Wunused-function` → errore. Con `UNUSED_ERROR=0`
  (default e CI) è solo un avviso, ma va evitato: una funzione chiamata da
  una sola variante non è "condivisa".
- **Il bug sospettato in `CheckBattleEntriesAndGetMessage`**, identica nelle
  due varianti, non è raggiungibile (port report §4): resta com'è.

## 4. Spazio misurato (08/12)

- ROM: 31 971 764 byte usati, **95,28 %** (`make hns`, metodo di `build.yml`).
  D1 non la cambia: ogni variante compila ancora le sue copie.
- Oggetti: `swsh_party_menu.o` 71 747 byte di `.text`, `party_menu.o`
  54 766, `party_menu_dispatch.o` 3 224.
- Salvataggio, VRAM, palette: nessun cambio.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Strumento e file condiviso.** `tools/party_menu_dup.py` con il metodo del §3 (elenco, conteggi, `--check` che fallisce se una funzione identica sta in tutte e due le varianti fuori dal file condiviso), in CI accanto agli altri `--check`. Prototipi mancanti aggiunti in testa ai due file. Le funzioni identiche **chiamate da tutte e due le varianti** spostate in `src/party_menu_shared.inc.c`, incluso da entrambe dopo le dichiarazioni; le altre restano dove sono e l'elenco va nel diario della fase | **Sonnet 5.5** | build verde, nessun avviso nuovo nei due file (`-Wunused-function` nel log di `make hns`); **`nm -S` di `party_menu.o` e `swsh_party_menu.o` uguale a prima per nome e dimensione di ogni simbolo** (l'ordine può cambiare), ROM usata uguale ±0 byte; `--check` verde e rosso su una copia rimessa a mano. In emulatore, con tutte e due le varianti: aprire la squadra dal menu, scambiare due Pokémon, dare e togliere uno strumento, usare una Pozione, una Caramella Rara, una MT, aprire il summary e tornare. Il `.srm` dell'utente **non serve** (nuova partita + debug) |
| 2 | **Censimento delle 89 divergenze piccole.** Per ognuna: il diff, la classe (differenza di layout/grafica voluta; fix presente in una sola variante; differenza solo di nomi o spazi), e da dove viene (blame dove c'è, Soulgold `/home/user/soulgold` per la SwSh). Quelle che risultano identiche a meno di nomi passano nel file condiviso. Tabella nel diario del piano | **Sonnet 5.5** | build verde e cancello di `nm -S` della fase 1 sulle funzioni spostate; tabella con tutte e 89 le righe, ognuna con la classe e una riga di motivo; l'elenco dei "fix in una sola variante" consegnato all'utente prima della fase 3 |
| 3 | **Portare i fix rimasti a metà** (solo quelli della fase 2 confermati dall'utente). Ogni fix con un caso che fallisce prima e passa dopo, provato nella variante che non lo aveva; voce nel CHANGELOG se il giocatore lo vede | **Opus 5.5** | build verde; per ogni fix screenshot o lettura di memoria prima/dopo nella variante corretta, e la stessa prova nell'altra variante (non deve cambiare); `.srm` dell'utente **solo** se un fix tocca uno stato raggiungibile solo in partita (lo dice la fase 2) |
| 4 | **Documentazione e revisione finale.** `party_menu.md` (regola: cosa sta nel file condiviso, come si aggiunge una funzione, il `--check`), port report, `docs/plans/README.md`; `/code-review` a livello medium sull'intero `plan/party-menu-dedup`; ROM del branch provata in emulatore con il giro della fase 1 nelle due varianti; PR `plan/party-menu-dedup` → `master` | **Opus 5.5** | CI verde sul branch del piano, review senza punti bloccanti, giro in emulatore fatto nelle due varianti, ROM consegnata in chat |

### 5.1 Fase 1, com'è stata fatta (08/12)

- `tools/party_menu_dup.py`: senza argomenti stampa il censimento; `--check`
  (in CI, `build.yml`) esce 1 se una funzione identica sta ancora in tutte e
  due le varianti; `--apply` sposta (usato una volta). Il confronto tiene
  conto dei `#define` fra una funzione e l'altra (`tHP`, `tKeepOpen`,
  `tSlot*`): due testi uguali con macro diverse **non** sono identici.
- **Spostate 287 funzioni** (216 `static`, 71 pubbliche) in
  `src/party_menu_shared.inc.c` (4 021 righe), incluso **in fondo** a
  `party_menu.c` e (prima dell'`#endif` finale) a `swsh_party_menu.c`. Le 4
  rimaste dei 291 del §3 non erano identiche a parità di macro. Il file
  ridefinisce all'inizio le macro che le varianti avevano a metà file, dove
  le funzioni stavano.
- Prototipi: in testa a ogni variante, prima della prima funzione, quelli
  delle `static` spostate e delle pubbliche non dichiarate in un header
  (senza, `-Werror` per dichiarazione implicita).
- Il Makefile non compila i `*.inc.c` da soli (`C_SRCS` esclude `.inc.c`) e
  `scaninc` segue l'`#include`: toccare il file condiviso ricostruisce
  entrambe le varianti.
- **Cancello.** Build verde, nessun avviso nuovo. ROM usata **−80 byte** (non
  ±0: il linker ha riordinato i pool). `nm -S`: stessi nomi e dimensioni per
  tutti i simboli **tranne 4 del menu classico**, la cui `.text` è uguale
  (verificato con `objdump -d`: differiscono solo offset di `.rodata` e
  `nop` di allineamento, quindi la dimensione del simbolo). `--check` verde, rosso con una funzione rimessa a mano in
  entrambi i file, di nuovo verde dopo averla tolta.
- **Emulatore** (nuova partita + debug, niente `.srm`), in tutte e due le
  varianti: apertura dalla striscia, scambio di due Pokémon, summary e
  ritorno, **dare e togliere** uno strumento (Pozione), **Pozione dalla
  borsa** su un Pokémon avvelenato a 47/51 (SwSh 48→51, classica 47→51:
  «restored by N point(s)», Pozione consumata, status intatto), **MT10**
  dalla borsa (schermata «ABLE!/LEARNED», «already knows» sul Pokémon che la
  sapeva, «learned HIDDEN POWER!» sull'altro), Caramella Esp. XS con salita
  di livello e finestra delle statistiche (SwSh +2/+1…, classica valori
  assoluti: come prima). **Non provata: la Caramella Rara** (le altre due
  Caramelle passano dallo stesso `ItemUse_ApplyExpCandy`). Il calo di PS
  senza lotta: debug `Party → Edit Pokemon → Inflict Status1 → Single →
  Poison`, poi qualche decina di passi.
- Trappola emersa: nel debug `Flags & Vars → Set Flag` il cursore parte da
  1 a ogni apertura; `FLAG_SYS_POKEMON_GET` è **0x860** (2144), non 0x890
  (`FLAG_SYS_TV_HOME`). Sbagliare flag ha acceso il menu del Safari.

**Handoff per la fase 2 (Sonnet 5.5).** Le 125 funzioni «stesso nome, corpo
diverso» sono ancora nei due file: `party_menu_dup.py` le elenca (la seconda
riga del rapporto conta solo le identiche con macro diversa). Una funzione
che risulta identica a meno di nomi si sposta con `--apply` dopo averla
resa uguale in entrambi i file. Il cancello `nm -S` resta quello della fase
1 (confronta con una build di `master`: `before_*.nm`). Per l'emulatore:
Pokémon con Give X → Pokémon (Basic), oggetti con Give item (Potion 28,
Exp. Candy XS 103, TM01 582); l'opzione PARTY MENU è la sesta riga di
Generale.

### 5.2 Fase 2, com'è stata fatta (08/12)

- **Conteggio.** Rimisurate dopo la fase 1: 128 funzioni con lo stesso nome e
  testo diverso, **92** con al più 10 righe cambiate. Le 89 del §3 sono quelle
  diverse nel corpo; le 3 in più differiscono solo nella firma
  (`DoesSelectedMonKnowHM` e `Task_FirstBattleEnterParty_DarkenScreen`
  `UNUSED` nella SwSh, `IsFusionMon` `static` nella SwSh). La tabella le tiene
  tutte e 92.
- **Provenienza.** Ogni funzione confrontata con Soulgold (`Marcogn/soulgold`
  @ `310bf6a9`, clonato in sola lettura: `/home/user/soulgold` non c'era):
  **la nostra SwSh è uguale alla SwSh di SG** in 85 delle 92 (le altre 7:
  toggle del follower in due funzioni, `TRUE` al posto di `1` in
  `ExecuteTableBasedItemEffect`, `RemoveBagItem` al posto di
  `RemoveHeldItemFromBag` in due, icone senza `CreateMonIcon2`, un commento:
  adattamenti già noti). Quindi quasi ogni differenza viene da SG;
  dove **SG ha la stessa riga nelle sue due varianti** e il nostro classico no,
  è un fix che SG ha fatto e il classico HnS non ha (F1, F3, F5, F6); dove il
  classico ha una regola (di HnS o di SG stesso) che la SwSh di SG non ha, è
  la SwSh a essere indietro (F4, F7).
- **Classi.** **G** grafica o layout della SwSh, voluta (40). **U** flusso
  della SwSh di SG, voluto: niente riquadro fisso del prompt, si torna alla
  lista invece di chiudere, conferme in più (30). **0** nessun effetto in HnS:
  codice FRLG, costanti uguali, scritture che nessuno legge (10). **F** regola
  o fix presente in una sola variante (9 funzioni, 7 voci F1-F7). **N** solo
  nomi o commenti (3): **spostate** nel file condiviso.
- **Spostate**: `CursorCb_PkmnFollower` (testo unificato, commenti del
  classico ridotti), `GetPartyMenuActionsType` (tolto il `TODO` di SG),
  `CB2_OpenPartyPokedex` (commento del classico anche nella SwSh). Ora il file
  condiviso ha **290** funzioni.
- **`--apply` riscriveva il file condiviso da zero**: rilanciato, avrebbe
  cancellato le 287 della fase 1 (scriveva solo le nuove). Ora aggiunge in
  coda, riparte dallo stato delle macro del file, aggiunge i prototipi al
  blocco della prima volta e non rimette l'`#include`.
- **Cancello.** Build verde, avvisi uguali a prima (431 righe in tutte e due le build,
  nessuna nei file del menu squadra). Confronto con una build del branch del
  piano prima della fase (`git worktree` a parte): `nm -S` di `party_menu.o`
  e `swsh_party_menu.o` **identico** per nome, tipo e dimensione di ogni
  simbolo; ROM usata **31 971 684 byte in tutte e due (±0)**. La ROM cambia
  in 11 548 byte perché le tre funzioni hanno cambiato posto: i byte di ogni
  funzione nei `.o` sono uguali nel classico, mentre nella SwSh 17 funzioni
  differiscono solo nei `.word` con rilocazione su `.text` (puntatori a
  funzioni dello stesso file, il cui offset è cambiato) e negli indirizzi;
  normalizzati quelli, il disassemblato è uguale in tutte e due le varianti.
  `--check` verde; `--apply` rilanciato: «Nothing to move». Niente
  emulatore: il cancello della fase non lo chiede e il codice prodotto è lo
  stesso.

#### Tabella delle 92 divergenze

| # | Funzione | Righe | Classe | Motivo |
| --- | --- | --- | --- | --- |
| 1 | `DoesSelectedMonKnowHM` | 1 | 0 | `UNUSED` nella SwSh perché il suo unico chiamante è commentato (vedi `HandleChooseMonSelection`) |
| 2 | `DisplayCancelChooseMonYesNo` | 1 | G | copia della tilemap del bg 2 dove la SwSh disegna i messaggi |
| 3 | `Task_WaitForLinkAndReturnToChooseMon` | 1 | U | il classico riscrive il prompt fisso «Choose a Pokémon», la SwSh non ha il riquadro fisso |
| 4 | `DrawEmptySlot` | 1 | G | tilemap e larghezza dello slot vuoto SwSh |
| 5 | `DisplayPartyPokemonHPCheck` | 1 | G | la SwSh ridisegna con `RedrawPartyMonInfo` |
| 6 | `DisplayPartyPokemonMaxHPCheck` | 1 | G | idem |
| 7 | `DisplayPartyPokemonMaxHP` | 1 | G | PS a 4 cifre allineati a destra nel riquadro SwSh |
| 8 | `DisplaySelectionWindow` | 1 | G | tile della cornice 0x63 (SwSh) contro 0x4F |
| 9 | `PartyMenuDisplayYesNoMenu` | 1 | G | idem, tile della cornice |
| 10 | `CreateLevelUpStatsWindow` | 1 | G | idem, tile della cornice |
| 11 | `GetPartyMenuActionsType` | 1 | N | solo un `TODO` di SG: **spostata** |
| 12 | `MoveAndBufferPartySlot` | 1 | G | tile vuota SwSh al posto della 0 |
| 13 | `CursorCb_Mail` | 1 | U | prompt fisso solo nel classico |
| 14 | `CursorCb_NoEntry` | 1 | U | la SwSh ridisegna info e prompt (`RefreshSelectedMonInfoAndPrompt`) |
| 15 | `AnimateSelectedPartyIcon` | 1 | G | spostamento dell'icona −2 contro −4 |
| 16 | `PartyMenuStartSpriteAnim` | 1 | G | controllo dello sprite valido: la SwSh crea sprite che possono mancare (sprite grande, ombra); nel classico ogni slot ha i suoi |
| 17 | `ItemUseCB_BattleChooseMove` | 1 | U | prompt fisso solo nel classico |
| 18 | `Task_AbilityCapsule` | 1 | U | chiusura: la SwSh toglie lo sprite del messaggio, il classico riscrive il prompt |
| 19 | `Task_AbilityPatch` | 1 | U | idem |
| 20 | `Task_Mint` | 1 | U | idem |
| 21 | `ItemUseCB_PPRecovery` | 1 | U | prompt fisso solo nel classico |
| 22 | `ReturnToUseOnWhichMon` | 1 | U | idem |
| 23 | `ItemUseCB_PPUp` | 1 | U | idem |
| 24 | `DisplayLearnMoveMessageAndClose` | 1 | U | la SwSh torna alla lista dopo una MT/mossa, il classico chiude il menu (scelta di SG) |
| 25 | `Task_HandleStopLearningMove` | 1 | U | idem |
| 26 | `Task_HandleStopLearningMoveYesNoInput` | 1 | U | idem |
| 27 | `ItemUseCB_EvolutionStone` | 1 | U | la SwSh torna alla lista se la pietra non ha effetto, il classico al task del chiamante |
| 28 | `IsFusionMon` | 1 | 0 | `static` nella SwSh, pubblica nel classico (nessuno fuori la chiama: `nm` e grep) |
| 29 | `SpriteCB_FormChangeIconMosaic` | 1 | G | mosaico di 15 frame (SwSh, `MOSAIC_ANIM_DURATION`) contro 10 |
| 30 | `TryItemUseFormChange` | 1 | U | torna alla lista contro task del chiamante |
| 31 | `ItemUseCB_RotomCatalog` | 1 | U | prompt fisso solo nel classico |
| 32 | `Task_ContinueChoosingHalfParty` | 1 | U | idem |
| 33 | `CursorCb_LearnMovesSubMenu` | 1 | U | idem |
| 34 | `FirstBattleEnterParty_CreateWindowAndMsg1Printer` | 1 | 0 | tutorial della prima lotta di FRLG (`IS_FRLG`), mai raggiunto in HnS |
| 35 | `Task_FirstBattleEnterParty_DarkenScreen` | 1 | 0 | idem (`UNUSED` nella SwSh) |
| 36 | `Task_FirstBattleEnterParty_StartPrintMsg2` | 1 | 0 | idem; nella SwSh il testo è un segnaposto di SG (`gText_Are`) |
| 37 | `RenderPartyMenuBoxes` | 2 | G | contatore in un campo proprio della struttura SwSh (`switchCounter`) |
| 38 | `CreatePartyMonSpritesLoop` | 2 | G | idem |
| 39 | `Task_PrintAndWaitForText` | 2 | G | la SwSh toglie lo sprite del messaggio e copia il bg 2 |
| 40 | `CreateSelectionWindow` | 2 | U | prompt fisso solo nel classico |
| 41 | `Task_SlideSelectedSlotsOffscreen` | 2 | G | scorrimento degli slot SwSh (posizioni con segno, uscita a sinistra) |
| 42 | `CB2_OpenPartyPokedex` | 2 | N | solo un commento: **spostata** |
| 43 | `CreatePartyMonIconSprite` | 2 | 0 | la SwSh passa `isShiny`, che `CreatePartyMonIconSpriteParameterized` poi non usa (SG chiama `CreateMonIcon2`, qui non c'è) |
| 44 | `CreateHeldItemSpriteForTrade` | 2 | G | sottopriorità fissa contro relativa |
| 45 | `ItemUseCB_ShinGenome` | 2 | 0 | la SwSh scrive `tMonShininess`/`tSpecies` che `Task_ShinGenome` non legge |
| 46 | `CB2_ReturnToPartyMenuWhileLearningMove` | 2 | F | **F1**: il classico rimette il livello se `sFinalLevel != 0`, la SwSh (e SG in tutte e due) solo durante un passaggio di livello |
| 47 | `GetBattleEntryLevelCap` | 2 | 0 | ramo Lv. 50 solo nel classico, ma `FRONTIER_MAX_LEVEL_50_ENTER` è 100 = `FRONTIER_MAX_LEVEL_OPEN` |
| 48 | `HandleChooseMonCancel` | 3 | G | azioni SwSh in più (sposta strumento, fusione) e cornice di selezione |
| 49 | `DisplayPartyPokemonHP` | 3 | G | PS a 4 cifre solo nel riquadro classico (la SwSh li scrive con la barra) |
| 50 | `CursorCb_Switch` | 3 | G | lo slot d'origine resta selezionato senza animare l'icona; prompt fisso solo nel classico |
| 51 | `CreatePartyMonIconSpriteParameterized` | 3 | G | parametro `isShiny` (inutilizzato) e offset dello slot SwSh |
| 52 | `PartyMenuTryEvolution` | 3 | F | parte di **F1** (`ResetLevelUpMoveLearningState` azzera anche il flag) |
| 53 | `GetCurrentPartySlotPtr` | 4 | G | azioni SwSh in più (sposta strumento, fusione) |
| 54 | `Task_PartyMenuModifyHP` | 4 | G | toglie la cornice di selezione dopo Softboiled |
| 55 | `InitPartyMenuWindows` | 4 | G | finestre SwSh |
| 56 | `DisplayPartyPokemonHPBar` | 4 | G | barra PS SwSh (altezza da `dimensions[23]`) |
| 57 | `MovePartyMenuBoxSprites` | 4 | G | offset per slot SwSh |
| 58 | `CursorCb_Cancel1` | 4 | U | la SwSh ridisegna info e prompt |
| 59 | `CB2_GiveHoldItem` | 4 | U | la SwSh entra in `PARTY_ACTION_GIVE_ITEM` e salva lo strumento in `bagItem` (lo legge `Task_GiveHoldItem` SwSh) |
| 60 | `CursorCb_Enter` | 4 | U | la SwSh chiama il task del menu all'ultimo iscritto invece di spostare il cursore su Conferma |
| 61 | `Task_CancelAfterAorBPress` | 4 | U | la SwSh torna alla lista invece di `CursorCb_Cancel1` |
| 62 | `CreatePartyMonStatusSpriteParameterized` | 4 | G | priorità e offset SwSh |
| 63 | `UpdateMonDisplayInfoAfterRareCandy` | 4 | G | ridisegno SwSh |
| 64 | `RenderPartyMenuBox` | 5 | G | finestre delle mosse in lotta (SwSh); nome diverso della funzione per MT/tutore/strumento evolutivo |
| 65 | `BlitBitmapToPartyWindow` | 5 | G | rimappatura delle tile SwSh |
| 66 | `CursorCb_Toss` | 5 | F | **F2**: la SwSh rifiuta di gettare uno strumento importante (`CanItemBeTossed`), il classico no |
| 67 | `GetPartyBoxPaletteFlags` | 6 | G | palette di selezione SwSh (scambio, sposta strumento, fusione) |
| 68 | `UpdateCurrentPartySelection` | 6 | G | sprite di puntamento, finestre mosse e sprite grande SwSh |
| 69 | `SetPartyMonLearnMoveSelectionActions` | 6 | F | **F3**: ordine delle voci di Ricorda mosse: classico Livello/Uovo/MT/Tutore, SwSh (e SG in tutte e due) Livello/Tutore/Uovo/MT |
| 70 | `Task_HandleTossHeldItemYesNoInput` | 6 | F | parte di **F2** |
| 71 | `Task_ShinGenome` | 6 | U | chiusura (come `Task_Mint`) e commenti |
| 72 | `Task_TryItemUseFusionChange` | 6 | G | mosaico 15 frame e sprite grande SwSh |
| 73 | `GetBattleEntryEligibility` | 6 | F | **F4**: la SwSh ha la regola di SG (divieti solo al Lv. 50, sulla specie base) e ignora l'opzione HnS `tx_Features_FrontierBans` e la lobby della Piramide HnS (strumenti tenuti) |
| 74 | `InitPartyMenu` | 7 | G | campi della struttura SwSh |
| 75 | `VBlankCB_PartyMenu` | 7 | G | sfondo che scorre, scanline, animazione dello sprite grande |
| 76 | `CreatePartyMonSprites` | 7 | G | niente Poké Ball nello slot SwSh |
| 77 | `CreatePartyMonStatusSprite` | 7 | G | priorità e offset SwSh |
| 78 | `Task_HandleSwitchItemsFromBagYesNoInput` | 7 | U | la SwSh aggiorna subito sprite e cursore, il classico chiude il menu |
| 79 | `Task_ValidateChosenHalfParty` | 7 | U | la SwSh chiede «Andiamo con questa squadra?» |
| 80 | `GetMonNickname` | 8 | 0 | la SwSh scrive «EGG» per un uovo, ma `GetMonData(MON_DATA_NICKNAME)` lo fa già (`pokemon.c:4677`) |
| 81 | `CursorCb_FieldMove` | 8 | F | **F5**: la SwSh (e SG in tutte e due) per Sub senza medaglia dice «Can't use that here» invece di «need a new badge»; il resto è il messaggio non fisso |
| 82 | `DisplayCantUseFlashMessage` | 8 | U | messaggio non fisso |
| 83 | `DisplayCantUseSurfMessage` | 8 | U | idem |
| 84 | `CheckBattleEntriesAndGetMessage` | 8 | U | la SwSh restituisce il testo invece dell'id (il ramo sospetto non è raggiungibile: port report §4) |
| 85 | `OpenPartyMenuInBattle` | 8 | 0 | ramo FRLG della prima lotta |
| 86 | `LoadPartyMenuBoxes` | 9 | G | colonna unica SwSh |
| 87 | `HandleChooseMonSelection` | 9 | F | **F6**: cattura con squadra piena: la SwSh (e SG in tutte e due) lascia mandare al PC un Pokémon che conosce una MN, il classico no (`B_CATCH_SWAP_CHECK_HMS` = TRUE); il resto è la conferma Sì/No di SG |
| 88 | `CursorCb_PkmnFollower` | 9 | N | solo commenti (il port del toggle): **spostata** |
| 89 | `SwitchPartyMon` | 9 | F | **F7**: il classico aggiorna `VAR_SURF_MON_SLOT` quando scambi il Pokémon che fa Surf, la SwSh no |
| 90 | `GiveItemToSelectedMon` | 9 | U | la SwSh aggiorna subito sprite e cursore prima del messaggio |
| 91 | `SwitchSelectedMons` | 10 | G | scorrimento a sinistra e sprite SwSh da togliere |
| 92 | `Task_TryItemUseFormChange` | 10 | G | mosaico e sprite grande SwSh |

#### Fix in una sola variante (da confermare per la fase 3)

| Voce | Dove manca | Cosa succede | Raggiungibile? |
| --- | --- | --- | --- |
| **F1** | classico | Caramella Esp. **senza** salita di livello: `sFinalLevel` resta al livello di quel Pokémon (lo azzera solo `PartyMenuTryEvolution`, che qui non passa). Una MT dopo, su un Pokémon con 4 mosse, apre il summary per dimenticare una mossa e al ritorno `CB2_ReturnToPartyMenuWhileLearningMove` **gli scrive quel livello**. La SwSh usa un flag (`sLevelUpMoveLearningInProgress`), come SG in tutte e due | sì in teoria (letto dal codice, **non provato**): è il primo caso da riprodurre in fase 3 |
| **F2** | classico | si può gettare uno strumento tenuto «importante» (`GetItemImportance`); la SwSh lo rifiuta | solo se un Pokémon tiene uno strumento importante: da verificare se in HnS si può dare |
| **F3** | classico | ordine di Ricorda mosse: Livello/Uovo/MT/Tutore contro Livello/Tutore/Uovo/MT di SwSh e SG | sì, solo estetico: decide l'utente quale ordine |
| **F4** | SwSh | iscrizione al Frontier: ignora l'opzione HnS sui divieti (`tx_Features_FrontierBans`) e usa la regola di SG (divieti solo al Lv. 50, sulla specie base); alla lobby della Piramide HnS lascia iscrivere Pokémon con strumenti | sì, nel Frontier (debug/warp); il `.srm` aiuta se l'utente ci è già |
| **F5** | classico | Sub senza medaglia: «need a new badge» (classico) contro «Can't use that here» (SwSh e SG) | solo se Sub è usabile in HnS senza la medaglia: da verificare; probabilmente scelta di testo |
| **F6** | SwSh | cattura con squadra piena: la SwSh lascia mandare al PC un Pokémon con una MN (`B_CATCH_SWAP_CHECK_HMS` = TRUE la vieta); SG l'ha tolta apposta in tutte e due | sì: decide l'utente quale regola vale |
| **F7** | SwSh | scambiare di posto il Pokémon che sta facendo Surf non aggiorna `VAR_SURF_MON_SLOT` (lo fa solo il classico): lo sprite in acqua (`surfable.c`) legge lo slot vecchio | sì, sul mare con il menu SwSh; caso più probabile dopo F1 |

**Handoff per la fase 3 (Opus 5.5).** Portare **solo** le voci che l'utente
conferma (consegnate in chat l'08/12). Ordine suggerito: F7 e F1 (bug veri,
raggiungibili), poi F4, poi le scelte (F3, F6), per ultime F2 e F5 (prima
verificare che siano raggiungibili). Dove il fix rende uguale la funzione,
`tools/party_menu_dup.py --apply` la sposta nel condiviso (ora aggiunge in
coda). F1 nel classico: il modo più corto è portare
`RestoreLevelAfterMoveSummary`/`ResetLevelUpMoveLearningState` e il flag
`sLevelUpMoveLearningInProgress` (EWRAM, `party_menu.c:255`), impostato dove
la SwSh lo imposta (`ItemUseCB_RareCandy`, se `sFinalLevel > sInitialLevel`).
Prova di F1: Caramella Esp. XS su A senza salire, poi MT su B con 4 mosse,
dimentica una mossa, guarda il livello di B prima/dopo. F7: Surf, menu SwSh,
scambia il primo con un altro, chiudi e guarda lo sprite in acqua. Il
`.srm` dell'utente serve solo per F4 se non si arriva al Frontier col debug.

### 5.3 Fase 3, com'è stata fatta (08/12)

- **Scelte dell'utente** (08/12, sulla tabella F del §5.2): F1 sì; F7 sì
  (l'utente non vuole che cambi il Pokémon sotto l'allenatore: è proprio
  ciò che succedeva **senza** il fix); F4 sistemare; F3 uniformare; F6
  tenere il classico (niente PC per chi ha una MN); F2 verificare; F5
  verificare e uniformare il testo.
- **Portati** (ogni funzione resa uguale è passata con `--apply`, 11 in
  tutto: il condiviso ha **301** funzioni, 117 restano diverse):
  - F1 nel classico: `sLevelUpMoveLearningInProgress` (EWRAM),
    `RestoreLevelAfterMoveSummary`, `ResetLevelUpMoveLearningState` come
    nella SwSh; il flag si alza in `ItemUseCB_RareCandy` solo se il livello
    sale. Condivise ora: le due funzioni, `CB2_ReturnToPartyMenuWhileLearningMove`,
    `PartyMenuTryEvolution`;
  - F7 nella SwSh: `SwitchPartyMon` del classico (condivisa);
  - F4 nella SwSh: `GetBattleEntryEligibility` del classico (condivisa),
    tolta `IsFrontierSpeciesBanEnforcedForBattleEntry`;
  - F3: ordine Livello/Tutore/Uovo/MT, quello del ciclo del relearner
    (`move_relearner.c`, «as in the summary»); `SetPartyMonLearnMoveSelectionActions`
    condivisa;
  - F6 nella SwSh: tolto il commento attorno al controllo MN; anche
    `DoesSelectedMonKnowHM` condivisa. La conferma Sì/No della SwSh resta;
  - F5 nella SwSh: tolto il ramo di Sub, resta «need a new badge» (Sub vuole
    la medaglia 7, `IsFieldMoveUnlocked_Dive`): il testo del classico è
    quello giusto;
  - F2: **non raggiungibile in partita**: la borsa non lascia dare uno
    strumento importante (`ItemMenu_Give`, dare dal PC), nessuna specie
    selvatica o allenatore ne tiene uno. Portato lo stesso nel classico
    (`CanItemBeTossed`): costa niente e rende uguali `CursorCb_Toss` e
    `Task_HandleTossHeldItemYesNoInput` (condivise).
- **Correzione al §5.2 su F3**: il sottomenu di Ricorda mosse nel menu
  squadra è **spento** in HnS (`P_PARTY_MOVE_RELEARNER` FALSE,
  `include/config/summary_screen.h:40`), in tutte e due le varianti: F3 non
  si vede in gioco. Il §5.2 lo dava per visibile.
- **Cancello.** Build verde, nessun avviso nei file del menu; ROM usata
  31 971 892 byte (+208 rispetto alla fase 2, 95,28 %). Emulatore con il
  `.sav` dell'utente (v2.0.6.plus.11, menu SwSh), ROM prima/dopo:
  - **F1, classico** (opzione scritta in RAM, SB3 +0x2F bit 0-1 = 0): con
    la squadra al level cap una Caramella non si usa, quindi Bulbasaur Lv. 21
    dal debug (slot 6 svuotato in RAM). Caramella Esp. XS su Bulbasaur (non
    sale), poi MT01 su Electivire Lv. 38 con 4 mosse, dimentica Scavo dal
    summary. **Prima: `sFinalLevel` resta 21 ed Electivire torna Lv. 21**
    (PS 116/116, statistiche da 38). **Dopo: `sFinalLevel` 0, Electivire
    Lv. 38**;
  - **F7, SwSh**: scambio dello slot indicato da `VAR_SURF_MON_SLOT`
    (`gSaveBlock1Ptr` + 0x1ABC + 0xFD·2). **Prima**: Vileplume 0→1, la
    variabile resta 0 (ora Quilava). **Dopo**: Poliwrath (chi fa Surf nel
    salvataggio) 5→0, la variabile segue, 5→0;
  - **F6, SwSh, dopo**: cattura con squadra piena (Venonat, Master Ball),
    Poliwrath (Surf) → «Cannot send that mon to the box, because it knows a
    HM move»; Quilava → «Send QUILAVA to the PC?» come prima;
  - **non provati in emulatore**: F4 (Frontier), F5 (serve un Pokémon con
    Sub e meno di 7 medaglie), F2 (non raggiungibile), F3 (spento). In tutti
    e quattro la funzione SwSh è ora **la stessa del classico** (file
    condiviso), cioè il comportamento che il classico aveva già.

**Handoff per la fase 4 (Opus 5.5).** Restano 117 funzioni con lo stesso
nome e corpo diverso: il §5.2 ha le classi (tolte le 11 di questa fase).
Nella revisione dell'intero `plan/party-menu-dedup` guardare in particolare
`party_menu_dup.py --apply` (ora aggiunge in coda), i prototipi aggiunti in
testa alle varianti e `sLevelUpMoveLearningInProgress` nel classico. Il giro
in emulatore della fase 1 va rifatto nelle due varianti; per il classico
l'opzione si scrive in RAM (SB3 +0x2F, bit 0-1) o dal menu Opzioni (sesta
riga di Generale). Trappole della sessione: la squadra dell'utente è al
level cap (38), quindi Caramelle e Caramelle Rare non si usano su di lei; il
menu a strisce ricorda l'ultima voce (tre volte Destra dal Pokédex = Borsa
solo alla prima apertura).

### 5.4 Fase 4, com'è stata fatta (08/12)

- **Prima una sorpresa sul branch**: la fase 1 è già in `master` (#128, la
  PR della revisione del codice, ha portato con sé i due commit `phase 1`).
  Quindi il diff `master...plan/party-menu-dedup` contiene le fasi 2-4, non
  tutto il piano; la PR di chiusura lo dice. `master` non aveva altro di
  nuovo: il merge nel branch della sessione ha aggiunto solo il suo merge commit.
- **Documenti.** `party_menu.md`: la regola ora si carica anche aprendo
  `party_menu_shared.inc.c` e `tools/party_menu_dup.py` (prima no: proprio
  il file dove va scritto il codice comune non la faceva scattare); sezione
  del condiviso riscritta (come si aggiunge una funzione, prototipi in tutte e
  due le varianti, macro, `--check`/`--apply`, le 117 rimaste, il flag di
  livello); la nota del follower diceva "copie `static`" in ogni file, ora
  sono nel condiviso. Port report: riga del menu SwSh. Indice dei piani:
  questo passa fra i chiusi.
- **Revisione** (medium, tutto il diff delle fasi 2-3 contro `master`):
  nessun punto bloccante. Riletti in particolare: `ItemUseCB_RareCandy` del
  classico (`ResetLevelUpMoveLearningState` sta solo nel ramo "non ha
  effetto", dopo la lettura di `sInitialLevel`: il confronto
  `sFinalLevel > sInitialLevel` resta giusto), i due rami di
  `CursorCb_FieldMove` (uguali a parte i messaggi non fissi della SwSh e la
  graffa aggiunta da `cdce8257`), `HandleChooseMonSelection` della SwSh con
  `DoesSelectedMonKnowHM` condivisa, `CanItemBeTossed` (unica definizione
  nel condiviso, usata anche da `swsh_party_menu.c:4007`), e `--apply`
  rilanciato (aggiunge prototipi al blocco esistente, non rimette
  l'`#include`). `--check` verde, `--apply`: «Nothing to move».
- **Build** di `0407f99b` (branch del piano + `master`): verde, 431 righe di
  avvisi come nella fase 2, nessuna nei file del menu squadra; ROM usata
  31 971 876 byte (95,28 %).
- **Emulatore**, `.sav` dell'utente (v2.0.6.plus.11), giro della fase 1:
  - **SwSh**: apertura dalla striscia; summary e ritorno al menu della voce;
    scambio Vileplume ↔ Quilava; **Take** (MIRACLE SEED) e **Give** (ESCAPE
    ROPE) dalla borsa; **Pozione dalla borsa** su Quilava a 50/104 (PS
    scritti in RAM, `gPlayerParty` + 86) → 70/104, Pozioni 5 → 4; **MT01**
    su Quilava con 4 mosse: «Which move should be forgotten?», summary,
    dimentica MUD SHOT, «learned FOCUS PUNCH!», Lv. 38 al ritorno, torna alla
    borsa. Il follower sparisce dopo lo scambio del capofila e torna al
    primo passo con quello nuovo (azzeramento voluto in `CursorCb_Switch`);
  - **classico** (SB3 +0x2F da 0x1D a 0x1C in RAM): summary e ritorno;
    scambio Quilava ↔ Vileplume; **Take** (EVERSTONE) e **Give** (REPEL);
    **Pozione** su Quilava 70 → 90; MT01 su Quilava: «already knows»;
    **MT23** su Electivire con 4 mosse: summary, dimentica DIG, «learned
    IRON TAIL!», **Lv. 38** al ritorno (il caso di F1 senza Caramella prima).
  - Non rifatta la Caramella Rara: la squadra è al level cap (come in fase 3).
  - Trappola: B dal menu squadra torna al menu a strisce ancora aperto, e
    START lì **salva** (successo sulla copia del `.sav` nello scratchpad).
- Strumenti per la RAM senza GDB (demone sullo stub di `mgba -g`, come in
  `emulator.md`), tasti con `xdotool`: niente di nuovo da annotare in regola.

## 6. Scartato, e perché

- **Codice comune compilato una volta** (risparmia una parte dei ~55-72 KB):
  51 funzioni identiche leggono stato `static` della propria variante, che
  ha tipi e contenuti diversi; condividerlo vuol dire unificare le strutture
  interne delle due varianti. Rischio alto per lo 0,2 % della ROM, oggi al
  95,28 %. Da riconsiderare solo se la ROM torna vicino al limite (megaevoluzioni,
  `megas.md`).
- **Togliere il menu classico**: libererebbe ~55 KB e la copia sparirebbe,
  ma toglie un'opzione ai giocatori che la usano. Non scelto (08/12).
- **Generare la variante SwSh dalla classica** (patch applicata in build):
  le 36 funzioni molto diverse e le 103 solo SwSh renderebbero la patch più
  fragile del codice che sostituisce.
