# Piano: meno codice copiato fra i due menu squadra

**Stato (08/12): fase 1 fatta (§5.1), prossima la 2 (Sonnet 5.5).** Branch: `plan/party-menu-dedup`
(lo crea la prima `/next-phase` se manca). Una fase per sessione (§5).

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
