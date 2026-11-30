# Missioni secondarie: diario delle fasi

Spostato da `docs/plans/side-quests.md` (29/11) per tenere il piano corto: qui
il racconto completo di ogni fase (decisioni, prove, pixel, handoff di allora).
Il piano tiene un riassunto per fase e l'handoff in corso; le trappole stanno
in `.claude/rules/quest_book.md`. Non serve per implementare.

## Fatti verificati prima della fase 1 (27/11), ora nel codice

- **Unown**: Rovine d'Alfa (`MAP_RUINS_OF_ALPH_B1F_HNS`, `_OUTSIDE_HNS`) hanno
  `SPECIES_UNOWN` con `RANDOM_UNOWN_LETTER`: tutte le 28 lettere, casuali, senza
  legame con i puzzle. Il Pokédex le conta come una specie.
- **Hyper Training**: c'erano solo le macro (`CanHyperTrain`/`HyperTrain` in
  `src/script_pokemon_util.c`); nessuna mappa le usava.
- **Red's Path** (per D): vittorie = flag di `TRAINER_REDS_PATH_<CAPO>_HNS`.
- **Cattura, due strade**: in lotta `Cmd_givecaughtmon`, nel lancio
  `GiveCaughtMon`; da qui `SideQuests_OnCatch` (fase 1).
- **Spazio (27/11)**: ROM 95,13%; quest book 4 missioni su 48; SaveBlock3 100
  byte su 116; 44 var `UNUSED` ex Smeraldo, dimostrate a zero nel `.srm`
  dell'utente in fase 1.

## 1 Fase 1, com'è stata fatta (28/11)

- **Aggancio comune**: `SideQuests_OnCatch(const struct SideQuestCatch *)` in
  `src/side_quests.c`, chiamato da `Cmd_givecaughtmon` (dopo
  `GiveCapturedMonToPlayer`, se non `MON_CANT_GIVE`) e da `GiveCaughtMon` del
  lancio. Campi: specie, personality, Ball, `overworld`, `unnoticed`,
  `firstTurn`, `trainerMon`, `thrownFromLand`, `targetOnWater`, `distance`.
  Dettagli e trappole: `quest_book.md`, sezione "Missioni secondarie".
- **Lettere Unown**: `unownLettersCaught` a SB3 +100, `SAVE_VERSION 16`. Il
  passo azzera e **riempie la maschera con gli Unown che il giocatore ha in
  squadra e nel PC** (decisione di questa fase: chi è già stato alle Rovine
  non riparte da zero; chi ha liberato i suoi sì). Oggi la riempie solo
  l'aggancio; la H la legge con `SideQuests_CountUnownLetters`.
- **Var**: `VAR_SQ_THROW_MASTER` (A), `_NINJA` (B), `_OAK_STARTERS` (D),
  `_KURT_BALLS` (E), `_JOHTO_DEX` (F), `_TYPE_COLLECTOR` (G), `_UNOWN_REPORT`
  (H), `_DAY_CARE_BASE` (I), `_REMATCHES` (K), `_DEXNAV_CENSUS` (L): 0x40D8-0x40DA
  e 0x40DE-0x40E4. C, J, M non ne hanno: stato negli slot propri del quest
  book (16 liberi) o nei flag. **Flag**: 16 da 0x498 (`SIDE_QUEST_FLAGS_START`),
  senza nome. Tutti a zero nel `.sav` dell'utente e azzerati dal passo 16.
- **ROM**: 95,14% (95,13% prima; +800 byte).
- **Verificato** (ROM strumentata: contatore e ultimo record in EWRAM, e un
  trucco per una lotta con un Unown; dettagli in
  `docs/claude/save-history.md`): `.sav` dell'utente a versione 8 caricato,
  maschera `0x400000` (la W, calcolata offline dal PC), var e flag a 0;
  cattura in lotta al turno 1 → contatore 1, `firstTurn` 1, lettera I; al
  turno 2 (dopo un cambio) → 2, `firstTurn` 0, lettera A; lancio a vuoto →
  resta 2; lancio su un Girafarig a 2 caselle → 3, `overworld`, `unnoticed`,
  `thrownFromLand`, `distance` 2. Salvato, checksum buoni, ricaricato.
  Passo 16 da solo su una copia sporcata: tutto azzerato e maschera
  ricostruita.
- **Non provato**: cattura del TcloneR (`trainerMon`) e `targetOnWater` a 1.

**Handoff per la fase 2 (Opus 5.5)**

- I contatori di A vanno in `VAR_SQ_THROW_MASTER` (16 bit: 10 + 5 + 3 entrano
  in 4 + 3 + 2 bit; il resto per lo stato o il premio). Lo stato della
  missione: slot proprio del quest book (`QUEST_OWN_SLOT_COUNT` è 0, si
  aggiunge in coda) o la var.
- "Non notato" in lotta (D2, OVERWORLD CATCH spenta) è `firstTurn` più la
  Ball (Poké, Mega, Ultra): **non** c'è un bit "non notato" per le lotte.
- `targetOnWater` legge `owe->currentMetatileBehavior` all'impatto
  (`MetatileBehavior_IsSurfableWaterOrUnderwater`); `distance` è quella di
  `FindThrowTarget`, la casella del Pokémon al lancio, non dove cade. Provare
  in emulatore il lancio da riva a un Pokémon in acqua.
- La critica col Cromamuleto (D3): `CriticalCapture` è `static` in
  `battle_script_commands.c` e legge `B_CRITICAL_CAPTURE` (oggi FALSE): per
  il lancio OW va esposta o riscritta, e `ResolveImpact` deve mostrare una
  scossa sola.
- Il client RAM senza GDB è quello di `docs/claude/emulator.md` (fase 9 di
  overworld-catch); per leggere un `.sav` offline (slot attivo, checksum,
  squadra e box decifrati) gli offset giusti sono in
  `docs/claude/save-history.md`, sezione `SAVE_VERSION 16`.
- Indirizzi della ROM pulita di questa fase: `gSaveBlock1Ptr` 0x030041C8,
  `gSaveblock3` 0x02009244 (cambiano a ogni build: rileggerli con `nm`).

## 2 Fase 2, com'è stata fatta (28/11)

- **Decisioni dell'utente** (28/11): NPC = Camper (non c'è uno sprite da
  Ranger), sul Percorso 36 a (52,17); "a segno da 5 caselle" = **catture**;
  premi delle prove 10 Quick, 10 Ultra, 10 Dive Ball, poi il Cromamuleto;
  si conta **dall'accettazione**. Prova 3 cambiata in "in acqua, da riva o
  dal Surf": gli OWE d'acqua nascono solo in Surf e a riva spariscono in
  pochi secondi (trovato in emulatore).
- **Codice**: `ThrowMaster_*` in `src/side_quests.c` (contatori, stato,
  special), layout della var in `include/constants/side_quests.h`, voce
  `QUEST_THROW_MASTER` (4) nel libro (`QUEST_SOURCE_FUNC`, step 0 cattura
  accesa / 1 spenta / 2 premio), Camper e script in `Route36_hns`.
  Critica: `CriticalCapture` pubblica, tira solo con l'amuleto in HnS;
  `RollShakes` del lancio la usa. Trappole in `quest_book.md` (sezione A).
- **Testi** (D1): dialoghi dell'utente in italiano, tradotti e impaginati
  (pagine controllate in emulatore). Scelte dell'utente sui testi: numeri
  del piano (il suo promemoria li aveva scambiati); promemoria come domanda
  sì/no che, al sì, ripete i requisiti con i conteggi; a cattura OW spenta
  il Camper cambia solo la presentazione della prima prova ("al primo
  turno"), l'avviso sulle altre due resta al quest book; una riga dopo il
  Cromamuleto che spiega la critica. Testi del quest book: bozze di
  Claude, approvate dall'utente.
- **Verificato** (ROM strumentata: contatori della critica, ultimo record di
  `SideQuests_OnCatch`, trucchi per amuleto, Ball, var, OWE congelati e
  "notato" forzato; `.sav` dell'utente, EASY CATCH spento in RAM):
  - critica: senza amuleto 0 su 100 (la funzione esce prima del dado); con
    l'amuleto 2/5/11/8 su 50 a odds 30/100/200/254 (120 catturati: tetto
    42/256, attesi ~8). Nel lancio il dado si tira; una critica uscita su un
    Abra: Ball a terra 4 fotogrammi contro 7 di una cattura normale
    (88 contro 152 frame calcolati). **Con EASY CATCH** (acceso nel `.sav`
    dell'utente) mai critica, come la Master Ball;
  - lancio: non notato a 5 caselle → prove 1 e 2; a 1-2 caselle → solo la
    1; notato (flag forzato) → nessuna; dal Surf su un Psyduck in acqua →
    prova 3;
  - lotta: cattura accesa, Poké Ball al turno 1 → non conta; cattura spenta,
    Quick Ball al turno 1 → no, Poké Ball al turno 2 → no, Ultra Ball al
    turno 1 → sì;
  - Camper: NO lascia la var a 0, SÌ la accetta; promemoria con i numeri;
    una prova fatta → 10 Quick Ball una volta sola, poi promemoria; tre
    fatte → Ultra, Dive, Cromamuleto in una conversazione, poi solo la
    battuta finale;
  - quest book: bloccata, attiva (accesa e spenta), premio (NEW), completata
    con le tre sottomissioni, tema scuro e chiaro.
- Provati dopo i testi: **borsa piena** (tasca delle Ball piena con un
  trucco, prova 3: "Too bad! The BAG is full...", var invariata, premio
  riproposto); **critica in lotta** su un Bellsprout (lampo bianco al
  lancio, una oscillazione, "Gotcha!"); **amuleto già in borsa**: il Camper
  non lo ridà e segna la missione finita (decisione dell'utente). Il "¡"
  segnalato nel messaggio delle Quick Ball era la "i" di "in the POKé
  BALLS POCKET" fotografata a metà scrittura.
- **Revisione di #89**: Camper spostato in fondo agli oggetti del Percorso 36
  (gli script dei salvataggi fatti lì vanno per indice, `field.md`); fasce
  della critica sul totale della lista ottenibile di HnS (482) invece che su
  Johto (283), su indicazione dell'utente: la fascia massima arriva a 445
  catturati, non a 262. Con 120 catturati la fascia non cambia (la 2).
- ROM: 95,14%.

**Handoff per la fase 3 (Sonnet 5.5)**

- Il cacciatore di OWE per le prove (OWE congelati al volo, "notato" forzato,
  passo lento che non fa rumore) è descritto in `docs/claude/emulator.md`,
  ultima sezione. Il `.sav` dell'utente ha **EASY CATCH acceso** (SB3 +0x2F
  bit 3): ogni prova che dipende dalle probabilità di cattura va fatta
  spegnendolo in RAM.
- B (ninja) conta lotte iniziate toccando un selvatico che non ti ha
  notato: l'aggancio non è `SideQuests_OnCatch` (non è una cattura), va
  trovato dove la lotta con un OWE parte (`StartWildBattleWithOWE*`,
  `wild_encounter_ow.c`) leggendo `IsOWEAwareOfPlayer` prima che cambi.
- Telefonate del Pokégear a metà prova: rallentano gli script di prova
  (opzione `disableMatchCall` in `ChallengeSettings`).

## 3 Fase 3, com'è stata fatta (28/11)

- **Decisioni dell'utente** (28/11): testi di B, C, J scritti da lui in
  italiano, tradotti e impaginati qui; premio di B la Focus Sash; **C**: la
  vecchia della Villa di Azzurropoli = la "manager" dell'appartamento 1F
  (prima di Red's Path completo dice il vecchio testo), parte da sola dopo la
  storia (nessun sì/no), Eevee Lv5 con **amicizia 200**; **J**: cintura nera
  appena fuori dal Dojo di Zafferanopoli a (47,13), Tappi a 20000, nessun
  premio intermedio. B: studentessa con lo sprite di Janine, **fuori** dalla
  palestra di Fucsiapoli a (7,33) (prima stava dentro a (10,17): spostata su
  richiesta dell'utente).
- **Revisione dell'utente (28/11, dopo il primo giro)**: amicizia 200 e testi
  approvati. **Hyper Training**: la prima volta gratis su tutte le
  statistiche, poi un Tappo Bottiglia per una statistica e un Tappo d'Oro per
  tutte; **l'NPC non vende tappi** ("sembrerebbe un racket"): i tappi
  arriveranno da altre missioni. Il Tappo d'Oro resta il premio della
  missione (piano §1). Il prezzo di D5 non serve più.
- **Scelte mie, da approvare**: testi che l'utente non aveva scritto (no
  alla proposta di B e J, promemoria di J con scelta del Pokémon, "non è un
  Umbreon", "non è Lv. 100", "statistica al massimo", menu Hyper/Tappo,
  "nessuno spazio" di C) e i testi del libro (approvati il 28/11); servizio
  solo su Lv 100; testi nuovi del servizio a tappi (prima volta gratis,
  quale tappo, non ce l'hai, niente da allenare, portami un tappo); il rifiuto di J dice "tutti a 31" anche con PLAYER IVs a
  30-31 (testo dell'utente); la domanda sì/no di B arriva dopo "Il premio?".
- **Amicizia 200**: `FRIENDSHIP_EVO_THRESHOLD` è 220 (`P_FRIENDSHIP_EVO_THRESHOLD`
  GEN_3) e `sFriendshipEventDeltas` dà +2 a livello da 200 in su
  (`pokemon.c:3043`): servono ~9 livelli, non uno come voleva D6. Una riga
  per cambiarlo (`EEVEE_GIFT_FRIENDSHIP`, 218 basta per un livello).
- Codice e trappole: `.claude/rules/quest_book.md` (sezione B, C, J). Nuovo:
  `Ninja_*`, `Eevee_*`, `Hyper_*` in `side_quests.c`, specials in
  `data/specials.inc`, flag `FLAG_SQ_EEVEE_*` e `FLAG_SQ_HYPER_*` (0x498-0x49B),
  `QUEST_NINJA` 5, `QUEST_EEVEE` 6, `QUEST_HYPER` 7 (7 missioni su 48: nessuna
  migrazione, nessuno slot proprio).
- **Verificato** (mGBA, nuova partita, senza `.srm`; var/flag e Pokémon via
  debug e RAM): **B**: studentessa sì/no, promemoria con "5 more to go",
  premio (Focus Sash) e battuta finale; contatto con un OWE **allertato** (due
  lotte, Hoothoot e Spinarak) → var invariata a 8; contatto con un OWE
  **non allertato** (Pokémon fermo sopra di me, A) → var 9. Libro: attivo
  ("3 left"), premio, completato, chiaro e scuro. **C**: prima di Red's Path
  il vecchio testo; dopo (flag di intro, 8 allenatori e 8 premi), racconto e
  flag accettata; promemoria + scelta del Pokémon; un Eevee al posto
  dell'Umbreon → "that isn't an UMBREON", flag a 0; con l'Umbreon: Eevee Lv5,
  amicizia 200, stesso ID del giocatore (letto dalla squadra decifrata); libro
  attivo e completato, scuro. **J**: proposta, sì, promemoria, scelta di un
  Umbreon Lv100, Tappo d'Oro; con PLAYER IVs = 1 (SB3 +16+11) rifiuta e il
  libro lo nasconde (`??????`). **Servizio a tappi** (ROM ricompilata):
  prima volta gratis sull'Umbreon → poi "already at its peak in every stat";
  un Bulbasaur Lv100 con un Tappo e un Tappo d'Oro: menu dei tappi, Tappo →
  velocità → "Done", Tappo di nuovo → "You don't have that one!" (consumato),
  Tappo d'Oro → "Done" e poi "already at its peak". B fuori dalla palestra:
  promemoria con il conto giusto.
- **Non provato**: squadra e PC pieni per l'Eevee, borsa piena nei premi di
  B e J (stesso `Common_EventScript_ShowBagIsFull` della A), lotta con un
  Pokémon mandato (il contatto azzera il dato: letto, non misurato), un
  ramo "portami un tappo" (nessun tappo in borsa e un Lv100 allenabile).
- ROM: 95,16% (text+data dell'ELF su 32 MB; 95,14% a fine fase 2).
- Il menu delle statistiche stava sopra il testo: spostato a destra
  (`multichoice 20, 0`).

- **Revisione di #90** (`/pr-review`, 28/11): un OWE che cammina addosso al
  giocatore fermo apriva lo stesso script di contatto e contava come "non
  notato": ora `TryTriggerOverworldWildEncounter` dice chi si è mosso
  (`SideQuests_NoteOWEMovedIntoPlayer`) e conta solo il giocatore (o il
  follower) che tocca. Provato: camminare addosso a un OWE non allertato
  conta (var 8 → 9). **OWE che urta il giocatore fermo** (ROM strumentata
  usa e getta: un byte di trucchi in `OverworldCatch_Update` mette un OWE
  accanto al giocatore, gli toglie "allertato" e chiama
  `GetCollisionInDirection` verso di lui, la stessa strada del vagare):
  lotta che parte, var resta 8; con il comportamento di prima (stesso
  trucco, controllo tolto) 8 → 9. Sorgenti ripristinati, ROM identica a
  quella consegnata. L'Eevee passa dal randomizer come gli altri
  regali e usa `Common_EventScript_GiftMon` (soprannome; con la squadra piena
  "transferred to SOMEONE'S PC", provato). Larghezze dei testi misurate sulla
  tabella dei glifi: la riga più lunga è 189 px, una da 188 si vede intera.

**Handoff per la fase 4 (Sonnet 5.5)**

- **Punto aperto (utente, 28/11)**: le fonti dei Tappi Bottiglia e dei Tappi
  d'Oro (chi, come, se e dove venderli). D10 li vuole già come premio di
  almeno uno step di E, F, G, H, K, L, M: proporre all'utente la
  distribuzione (e se un negozio, quale e a che prezzo) all'inizio della
  prima fase che ne dà uno. L'Hyper Training a tappi è approvato così
  com'è, Tappo d'Oro di premio compreso.

- D (starter di Oak) legge le sfide vinte di Red's Path: `RedsPath_IsChallengeWon`
  (`src/reds_path.c:161`); `QUEST_OAK_STARTERS` sarà l'id 8 (i test del libro
  slittano da soli). Flag liberi da 0x49D; `VAR_SQ_OAK_STARTERS` esiste.
- **Il cursore della striscia del menu Start si ricorda l'ultima icona**:
  apri sempre con una foto per vedere dov'è prima del tasto Destra; Start dentro
  la striscia **salva** (non è un bug).
- **Prove senza `.srm`**: `Cheat start` non serve; i flag di Red's Path sono
  `HNS_EXTENDED_CONTENT_START` (0x36A)+87 (intro) e +88..95 (premi); i flag
  degli allenatori `TRAINER_FLAGS_START` (0x500) + id di
  `TRAINER_REDS_PATH_BROCK_HNS` (653) + 0..7. Ricalcolali con un `.c` che
  include `global.h` e `constants/flags.h`.
- Warp di debug a Zafferanopoli: gruppo 0, mappa 38, warp 7 = porta del Dojo;
  Villa di Azzurropoli 1F = gruppo 17 mappa 3. Il campo numerico del menu
  parte da 0: Destra per il passo ×10/×100, Su per salire.
- Un OWE "non allertato" lo si ottiene camminando con B tenuto (passo lento) da
  fuori del cono di vista; il flag è `warpArrowSpriteId` bit 7 (offset 0x1b
  nel `struct ObjectEvent` da 0x24): `gObjectEvents` 0x02001800 in questa ROM.

## 4 Fase 4, com'è stata fatta (28/11)

- **Decisioni dell'utente** (28/11): il libro compare **dopo il primo
  racconto di Oak** (prima `??????`); con la squadra piena lo starter va al PC
  come l'Eevee. Testi di Oak dal racconto dell'utente in `new_quests.md` §2,
  tradotti e impaginati qui (righe misurate sulla tabella dei glifi: nessuna
  oltre 185 px). **Testi di Oak e del libro approvati dall'utente (29/11).**
  Scelte mie: la storia di una parte si racconta **una volta**, poi Oak
  ripete solo la domanda; "no" = "I see. Come back whenever you change your
  mind."; il discorso normale di Oak continua dopo l'offerta (è una `call`).
- Codice e trappole: `.claude/rules/quest_book.md` (sezione D). Nuovo: `Oak_*`
  in `side_quests.c`, specials in `data/specials.inc`, `QUEST_OAK_STARTERS` 8
  (9 missioni su 48, nessuna migrazione), nessun flag (tutto in
  `VAR_SQ_OAK_STARTERS`). OT "OAK", ID 15196, Ball Poké, IV casuali.
- **Verificato** (mGBA, ROM di prova usa-e-getta che parte nel laboratorio, con
  L/R/Select = 3/5/7 sfide vinte; sorgenti ripristinati): con 0 sfide Oak parla
  come prima; a 3, storia + sì → Bulbasaur Lv5 in squadra, libro attivo
  ("left to win: 2"); a 5, libro in `REWARD` con lo Squirtle, storia, sì,
  riassunto con **OT OAK, IDNo 15196, Lv10**; a 7, Charmander Lv5, tre Pokémon
  in squadra, libro completato; tema chiaro e **scuro**; "no" → rifiuto e poi
  la domanda si ripresenta. Bug trovato e corretto: `special` prima di un
  `msgbox` faceva finire lo starter nel PC (VAR_RESULT riscritto).
- **Squadra piena** (utente, 29/11): stessa strada dell'Eevee provata in C
  (`GiveScriptedMonToPlayer(&mon, PARTY_SIZE)` + `Common_EventScript_GiftMon`),
  considerata provata. **Squadra e PC pieni** invece mancavano: Oak diceva
  "Thank you" e non dava niente. Aggiunto il ramo `OakStarterNoRoom` (testo
  nuovo, "Oh! Your party and your PC are full. Make some room and come back
  to see me."), e il ringraziamento ora viene dopo l'esito (VAR_RESULT
  salvato in `VAR_0x8006` attorno al `msgbox`). Provato con una ROM di prova
  che riempie squadra e box: messaggio giusto, niente dato, la volta dopo
  Oak ripete solo la domanda; e il caso normale (grazie, "received", in
  squadra) rifatto dopo la modifica.
- **Non guardate una per una**: le pagine della storia di Charmander e le
  prime di Squirtle (righe misurate, non viste).
- ROM: 95,16% (text+data dell'ELF su 32 MB).

**Handoff per la fase 5 (Sonnet 5.5)**

- **Punto aperto da fase 3, ancora aperto**: fonti dei Tappi Bottiglia
  (D10 li vuole come premio di step di E, F, G, H, K, L, M). Proporre
  all'utente la distribuzione all'inizio della fase 5 (F e G sono le prime che
  li danno). D non ne dà.
- **Prove senza `.srm` e senza intro**: ROM usa-e-getta che in `CB2_NewGame`
  (`overworld.c`) fa `SetWarpDestination(gruppo, mappa, WARP_ID_NONE, x, y)` +
  `WarpIntoMap()` e in `main_menu.c` sostituisce `StartNewGameSceneHns()` con
  `SetMainCallback2(CB2_NewGame)`; poi Start, A al titolo. **`MAP_X = num | gruppo << 8`**.
  Una funzione `OverworldBasic` che legge i tasti serve per portare
  flag e var a soglia. `NewGameInitData` lascia `challengeSettings` a zero: serve
  `OneTypeChallenge = 31` (altrimenti ogni Pokémon dato va al PC).
  Cerca `error:` e non ` error ` nell'output della build: il secondo non
  trova niente.
- Premi di F (Cromamuleto) e G (Exp Charm): oggetti dati da script come in A
  (`giveitem` passa dal randomizer).

## 5 Fase 5, com'è stata fatta (29/11)

- **Decisioni dell'utente (29/11)**: Tappi da un montanaro a Via Vittoria
  (D5); G cambiata (5 specie per tipo, Tappo per tipo, 4 Tappi d'Oro alla
  fine: l'**Exp Charm resta senza fonte**); F e G **senza sì/no**; G con un
  aiutante nuovo (aperta dal Pokédex, dopo la review); testi di F e G dell'utente
  (tradotti dalla sessione), quelli del montanaro scritti dalla sessione con
  i "ya know?" chiesti. Righe "non ancora" e "dopo" di G e gli step del libro:
  della sessione. Premi di step di F come proposti (10 Ultra Ball, Tappo, 2
  Exp Candy XL, 2 Tappi, 3 Caramelle Rare, Cromamuleto).
- **Correzione**: avevo detto all'utente che il Pokédex ha una voce per
  specie; con `P_SEPARATE_REGIONAL_FORMS` TRUE le forme regionali hanno la
  loro, quindi contano per i loro tipi senza lavoro in più.
- Codice e trappole: `quest_book.md`, sezione "F, G e il venditore di
  Tappi". Nuovi: `QUEST_JOHTO_DEX` 9, `QUEST_TYPE_COLLECTOR` 10; flag
  0x49D-0x4A1; nessuna migrazione (var e flag già azzerati dal passo 16).
  Sprite dell'aiutante: `OBJ_EVENT_GFX_SUPER_NERD_HNS` a (10,6); montanaro
  `OBJ_EVENT_GFX_HIKER_HNS` a (29,4), corridoio libero su x 27-28.
- **Verificato** (mGBA, ROM di prova usa-e-getta che parte nel laboratorio o
  a Via Vittoria con Pokédex e 500.000 ₽; L porta il Pokédex di Johto a
  49/50/120/281/282, R cattura 4 Fuoco, poi il quinto, poi tutto; sorgenti
  ripristinati): G, racconto e poi "non ancora"; a 4 Fuoco niente, al quinto
  un Tappo "FIRE-type"; con tutto, 17 Tappi nell'ordine dei tipi (Fuoco non
  ripetuto) e 4 Tappi d'Oro, poi la riga "dopo"; libro 18/18 "Done". F: a 49
  "non ancora" e libro "49/50" Active (Pokédex: OWN 49); a 50 libro `REWARD`
  con l'Ultra Ball e "NEW", un premio solo; a 281 quattro premi e niente
  amuleto; a 282 solo il Cromamuleto e la spiegazione; poi Elm torna al suo
  discorso e non chiede più. Con il Pokédex già pieno la catena dei 6 premi
  in una volta. Montanaro: racconto la prima volta, 20.000 e 60.000,
  acquisto (503.000 → 483.000), saluto all'uscita, poi saluto breve.
- **Non provati**: borsa piena a metà catena; Cromamuleto già in borsa; tema
  scuro sul libro (nessuna grafica nuova). Nella ROM di prova il nome del
  giocatore è spazzatura (intro saltata): non è un bug.
- Il nome "Digging Duo" è quello dato dall'utente: Bulbapedia ha risposto 403,
  non verificato su una fonte.
- ROM: 95,19% (era 95,16%).
- **Review della PR #92** (`/pr-review`, livello medio): (1) la `call` di F
  stava dopo i rami di storia di Elm, e negli stati 8-9 il libro mandava a
  ritirare un premio che Elm non dava: spostata in testa, provato con lo
  stato 9 e 50 catturati (Ultra Ball, poi la battuta della Lega); (2) G
  rifaceva il giro del Pokédex per ogni riga del libro: conteggi in cache per
  frame, premio di G riprovato; (3) l'aiutante chiede il Pokédex anche prima
  di averlo: lasciato, è la scelta "aperta dall'inizio" dell'utente.
- **Dopo la review (utente, 29/11)**: testi approvati così; G parte solo con
  `FLAG_SYS_POKEDEX_GET` (prima l'aiutante dice una riga sua, della
  sessione), provato in mGBA prima e dopo il flag. Il "cinque" nella
  presentazione non è stato aggiunto.

**Handoff per la fase 6 (Sonnet 5.5)**

- **Tappi negli step** (D10): E e H ne danno almeno uno; ora si comprano
  anche, quindi bastano pochi.
- **Exp Charm** senza fonte dopo il cambio di G: dirlo all'utente se una delle
  missioni rimaste può darlo.
- Le prove della fase 5 sono ripetibili: `CB2_NewGame` con `SqTest_Setup`
  (warp + flag) e `OverworldBasic` con `SqTest_Keys`; con il nome giocatore
  vuoto contare le pressioni di A è inaffidabile: chiudere i dialoghi con B.
- I dialoghi: l'utente scrive solo le battute e lascia alla sessione gli
  step del libro e le righe di contorno ("non ancora", "dopo"): chiederle
  comunque nell'elenco.

## 6 Fase 6, com'è stata fatta (29/11)

- **Decisioni dell'utente (29/11)**: E si apre dopo il pozzo Slowpoke
  (`VAR_AZALEA_TOWN_STATE` ≥ 3), conta dall'accettazione; premi: 1 Ball Tappo,
  2 Quick x5, 3 Tappo (dalla mia proposta, "anche questi"), 4 Tappo, 5 Premier
  x5, 6 Tappo, 7 Dream x5. H: scienziato esistente (`Scientist1`), si apre
  con la medaglia di Violapoli, un Tappo a ogni step e un Tappo d'Oro alla fine.
  Testi di Kurt e dello scienziato dell'utente (tradotti qui); righe mie: "non
  ancora" di H, step del libro, descrizioni delle Ball.
- **Scelte mie, approvate dall'utente il 29/11**: la 3ª Ball dà un Tappo (lettura di "anche
  questi"); a 28 forme H dà **Tappo d'Oro + Choice Scarf** (il Choice Scarf
  è il premio del piano §1, l'utente ha nominato solo il Tappo d'Oro); Kurt
  dice la battuta "dopo" a ogni visita finita, e il promemoria solo dopo la
  prima Ball; lo scienziato dice la sua battuta "dopo" al posto del vecchio
  testo; E con sottomissioni FUNC (nessuno slot proprio, come A).
- Codice e trappole: `quest_book.md`. Nuovi: `KurtBalls_*`, `UnownReport_*`
  in `side_quests.c`, `QUEST_KURT_BALLS` 11, `QUEST_UNOWN_REPORT` 12 (13
  missioni su 48), nessun flag nuovo (tutto in `VAR_SQ_KURT_BALLS` e
  `VAR_SQ_UNOWN_REPORT`), nessuna migrazione.
- **Verificato** (mGBA, ROM di prova usa-e-getta senza `.srm` che parte nella
  casa di Kurt o nel laboratorio; L cattura la Ball successiva, Select+L una
  Poké Ball, R una lettera Unown, Select+R sette; sorgenti ripristinati):
  **E**: intro, sì, lista a due righe per pagina (7 Ball), Poké Ball non
  conta, Love Ball → Tappo, le altre sei → Quick x5, Tappo, Tappo, Premier
  x5, Tappo, testo finale e Dream x5, poi il negozio di Kurt; dopo, la
  battuta "dopo"; libro: completata, "Kurt's Balls" 7/7 Done. **H**: intro,
  sì, "non ancora" con 0 forme; a 7 → "7 forms" e un Tappo; a 28 (da 7)
  → due Tappi, testo finale, Tappo d'Oro e Choice Scarf, poi la battuta
  "dopo". **Senza medaglia** lo scienziato dice il vecchio testo.
- **Prove aggiunte (29/11, su richiesta dell'utente)**, con una seconda ROM
  di prova (tema scuro, EASY CATCH, Typhlosion in squadra, trucchi su
  Select + tasto) e un salvataggio fra una build e l'altra:
  - **Kurt prima del pozzo** (stato 2, Kurt visibile a forza): solo il suo
    discorso, nessuna proposta;
  - **catture vere**: Love Ball lanciata in una lotta selvatica (Pidgey) e
    **Moon Ball lanciata nel campo** (Percorso 30, Caterpie) contano; libro
    2/7 con Love e Moon;
  - **libro attivo e "premio in attesa"**, tema scuro: E "1/7 so far" con la
    foto di Kurt, premio con la foto del Tappo, sottomissioni 1/7; H "8/14";
  - **borsa piena** (tasche Strumenti e Ball piene): Kurt dice "The BAG is
    full", niente premio; svuotata, il Tappo arriva una volta. H al passo
    finale con la borsa piena: testo finale, "BAG is full", niente dato,
    si ripresenta; svuotata, Tappo d'Oro e Choice Scarf, poi la battuta "dopo";
  - **H con lotte vere**: accettata con 7 lettere già prese (Tappo subito);
    Unown lettera A già presa → resta 7; Unown a lettera casuale → 8 (un
    primo casuale era rimasto a 7: lettera già presa, o cattura non vista).
  Sorgenti ripristinati, ROM ricompilata **identica** (SHA-1) a quella
  consegnata.
- **Revisione di #93** (`/pr-review`, livello medio, 29/11): il passo finale
  di H controllava lo spazio con due `checkitemspace` separati (passano
  entrambi con **una** casella libera, Tappo d'Oro e Choice Scarf vanno nella
  stessa tasca) e non guardava l'esito dei `giveitem` (col randomizer l'oggetto
  dato non è quello controllato). Provato in mGBA con una casella libera:
  prima, Tappo dato, Scarf persa in silenzio, missione chiusa; dopo, Tappo
  dato e segnato (bit 4), "BAG is full", la volta dopo solo la Scarf,
  liberata una casella arriva e poi la battuta "dopo". README: E e H
  aggiunte. Nit: commento con il nome dello special, immagini del libro
  "prima del randomizer".
- ROM: 95,20% (95,19% a fine fase 5).

**Handoff per la fase 7 (Sonnet 5.5)**

- Tappi: E e H li danno; mancano K, L, M (D10: almeno uno ciascuno).
  **Exp Charm** senza fonte: L (Eviolite) e M non lo dànno; dirlo all'utente.
- Prove senza `.srm`: `/tmp` non si conserva. Ricetta: in `main_menu.c`
  `StartNewGameSceneHns()` → `SetMainCallback2(CB2_NewGame)`; in
  `CB2_NewGame` dopo `NewGameInitData` un setup (`OneTypeChallenge = 31`,
  flag, `SetWarpDestination(gruppo, mappa, WARP_ID_NONE, x, y)` +
  `WarpIntoMap()`, gruppo di `MAP_X` = parte alta, mappa = parte bassa);
  in `OverworldBasic` i tasti L/R/Select. `git checkout` dei due file a fine
  prova. Gli NPC del laboratorio **vagano**: avvicinarsi con uno screenshot
  prima di A. Con il nome giocatore vuoto i testi mostrano glifi spazzatura.
- Toolchain: in un container nuovo `apt-get update` e i pacchetti di
  `emulator.md`; il `make hns` con `| head` si interrompe (SIGPIPE): lasciare
  correre e filtrare dopo.

## Fase 7: I (Egg Survey) e M (Safari Challenge) (29/11)

- **Scelte dell'utente (29/11)**: I con ragazzo nuovo (youngster) nella
  pensione, apribile appena si entra, step 1/3/5/7 = Tappo e 10 = Ovalcromamuleto;
  M con NPC nuovo nell'ingresso del Safari, dopo la medaglia di Fucsiapoli, specie
  Beldum/Castform/Bagon/Absol (spiaggia/boscaglia/caverna/montagna), un Tappo
  d'Oro; Exp Charm resta fuori; **K ricostruita** (piano §5.8; prima messa dopo la finale, poi anticipata alle fasi 9-10 dopo la review di #94).
- **Deviazioni dal piano**: I conta le uova da sé (4 bit in
  `VAR_SQ_EGG_SURVEY`) invece di salvare una base di `GAME_STAT_HATCHED_EGGS`;
  `VAR_SQ_REMATCHES` (di K, che non usa più le rivincite) è diventata
  `VAR_SQ_SAFARI_WARDEN` (M). Nessun flag nuovo, nessuna migrazione (le var
  erano già azzerate dal passo 16); id libro 13 (I) e 14 (M): 15 missioni su 48.
- **Verificato** (mGBA, ROM di prova usa-e-getta senza `.srm`: avvio nella
  pensione, L = uovo pronto a schiudersi con `daycare.stepCounter` a 256, L+B =
  conto a 9, L+A = medaglia, R/R+B/R+A/R+Su = lotta Safari con Beldum/Castform/
  Bagon/Absol, L+R = giro di warp pensione/ingresso/4 aree; sorgenti ripristinati):
  - **I**: intro (pagine a due righe, sì), "10 more to go", **schiusa vera**
    (uovo a zero cicli) → "1 Tappo" a 1 uovo; con il conto a 9 il Tappo del
    7° e dopo la 10ª schiusa vera testo finale e Ovalcromamuleto, poi la battuta
    "dopo"; libro: completata con l'immagine del Charm, e a missione attiva
    "Eggs still to hatch: 10" con la foto del ragazzo.
  - **M**: senza medaglia la battuta "serve la SOUL BADGE"; con la medaglia
    intro, sì e i quattro nomi; Beldum alla spiaggia, Castform alla boscaglia e
    Bagon alla caverna (Safari Ball, EASY CATCH) contano (libro 3/4, "Done" sulle
    prime tre); **Absol preso nella boscaglia non conta** (resta 3/4); Absol alla
    montagna → il custode dà il Tappo d'Oro una volta e poi dice la battuta "dopo".
- **Trappole trovate**: a (6,6) il custode sta sulla casella di arrivo di un warp
  cheat e l'addetto del Safari è vicino (parla con quello se ci si sposta di
  una casella); nel Safari Start chiede di uscire e non apre il libro;
  una pressione di A insieme a un trucco su L apre il dialogo e il trucco non
  parte; sulla tastiera dei soprannomi il primo Start porta il cursore su OK,
  serve poi A.
- **Trucchi per le ROM di prova** (spostati dalla regola): tema scuro via GDB =
  `challengeSettings.darkUi` (bit 2 del byte a `gSaveblock3 + 47`), azzerarlo dà
  il tema chiaro; in una ROM di prova a mano `NewGameInitData` lascia
  `OneTypeChallenge` a 0 (= tipo Normale: i Pokémon di altro tipo finiscono nel
  PC), il valore "off" è 31 (campo `tx_Challenges_OneTypeChallenge`).
- ROM: 95,21%.

## 8 Fase 8, diario delle prove (29/11)

- Container nuovo: toolchain ARM e emulatore da installare (`apt-get update` e
  i pacchetti di `emulator.md`; `faketime` per il giorno). `make hns` senza
  toolchain fallisce sulle mappe, il messaggio sembra un errore dei JSON.
- ROM di prova: `StartNewGameSceneHns()` → `CB2_NewGame`, setup in
  `CB2_NewGame` (flag, Pokédex, `LABSTATE` 6, flag Pokégear, warp), tasti in
  `OverworldBasic`: L = marca tutte le specie di un percorso meno l'ultima,
  R = la cattura finale (chiama `Census_OnCatch`), Select+L/R/Su = specie in
  più percorsi (Caterpie 30-31, Poliwag 30/31/44, Rattata = 4 percorsi),
  Select+B = riempie la borsa. I log escono con `DebugPrintfLevel(4, ...)` e
  `mgba -l 31 ... > log`.
- **Bug trovato guardando il prodotto**: la chiamata diceva "0Route 29":
  `gStringVar1` teneva ancora il conteggio dei premi scritto da
  `Census_GetScriptState`. Ora `*dest = EOS` prima di comporre l'elenco.
- Il teletrasporto `SetWarpDestination` + `DoWarp` dal gioco avviato è finito
  in mappe diverse dalle volute (Percorso 30/40 → altre mappe): per il DexNav
  si è usato solo il Percorso 29 di partenza (giorno e notte).
- Una cattura sul Percorso 29 durante un'andata e ritorno ha fatto partire una
  lotta subito dopo il warp anche con `DisableWildEncounters(TRUE)`.


## 9 Fase 9, diario delle prove (30/11)

- `.sav` dell'utente: nome "plus.11" ma **`saveVersion` 8**; giocatore sul
  Percorso 43, 6 medaglie, 62 allenatori dei percorsi battuti, 11 percorsi
  completi (30, 31, 32, 33, 35, 36, 37, 38, 40, 42, 47).
- Lettore del `.sav` in Python (slot attivo = `counter` più alto, SB1 = settori
  1-4 da 0xF80 byte, flag a +6540, var a +6844): basta salvare in gioco e
  rileggere il file, niente GDB. Per un `.sav` "sporco": riscrivere SB1 nei
  quattro settori e ricalcolare il checksum di ognuno (dimensione dati 3968).
- ROM di prova: `Debug_EventScript_Script_7` = `goto
  CherrygroveCity_EventScript_AceTrainer`, `Script_8` = `checktrainerflag` Jenn,
  poi `trainerbattle_no_intro` (Jenn la prima volta, Brent la seconda). Lotte
  vinte premendo A; `debug.inc` ripristinato prima del commit.
- `checktrainerflag` scrive il risultato del confronto, non `VAR_RESULT`:
  `goto_if FALSE, ...`.
- Strip menu: Pokédex, DexNav, Party, Bag, **Quests**, Options; R = Pokégear,
  Start = Salva. Nel Pokégear la voce CALL è la terza.
- Cara vaga e col passo lento (B tenuto) il giocatore la insegue senza
  agganciarla: per i testi basta lo script di debug.
- ROM 95,25%.

## 10-11 Fasi 10 e 11, diario delle prove (30/11)

- Container nuovo: toolchain ARM ed emulatore da `apt-get update` (la prima
  `make` falliva con "Errors occurred while generating map-related sources":
  era `arm-none-eabi-cpp` mancante, non le mappe).
- `.sav` dell'utente (nuovo upload "plus.11"): Percorso 43, 6 medaglie,
  Pokédex 120, tema scuro, PLAYER IVs ≠ 0 (J bloccata), niente medaglia di
  Fucsiapoli (M bloccata). Quest book: 2/17 missioni.
- ROM di prova (ripristinata prima del commit): `Script_7` = giro di `warp`
  davanti ai 14 NPC (var 0x40C6 come contatore), `Script_8` = stati (uova 1,
  ninja 5, tutte le missioni accettate, medaglia di Fucsiapoli,
  `DebugTest_ClearMaxIVs` in `debug.c`), poi l'ultimo premio di K (flag
  0x4A9-0x4CE tranne il Percorso 30, **indice 2**: il primo tentativo con
  l'indice 20 lasciava il Percorso 1, non completo, e Cody restava senza
  segno); Cody con `MOVEMENT_TYPE_FACE_DOWN`.
- **Il primo aggancio "fine script" non vedeva uno script di un frame**:
  `ScriptContext_IsEnabled` è vero solo fra due frame; lo Script 8 (solo
  `setvar`) finiva dentro lo stesso `ScriptContext_RunScript`. Ora
  `SideQuestMarks_SetDirty` è chiamato lì.
- Altezza del segno misurata: con −22 dal centro dell'NPC 11 px fra "!" e
  testa, con −16 circa 5.
- Giro con il `.sav` dell'utente: rosso su scienziato delle Rovine, nipote
  della pensione, aiutante G, Kurt, Camper, Al, Cara, Cody; blu su Elm (F);
  niente su Oak, Villa, cintura nera, custode (bloccate). H accettata → rosso
  sparito a fine dialogo; I con un uovo → blu → ritiro → sparito, poi "Let
  me see..." / "9 more to go!". Con tutte accettate: blu su Elm, aiutante,
  nipote, studentessa, Al, Cara, Cody = le voci "Reward" del libro; niente
  dove il libro dice "Active".
- Dopo il Pokédex (schermo intero) il segno torna; di notte (faketime 23:30)
  è tinto come gli NPC.
- Quest book con tutte accettate: 14/17 (le 13 più Johto Badges) nel tema
  scuro e nel chiaro (DARK UI → LIGHT dalle opzioni), testi dentro i riquadri.
- K, ultimo premio: "Here's the prize for Route 30" → Muscle Band → Gold
  Bottle Cap → congratulazioni finali; segno blu sparito.
- Automazione: dopo il Continue il menu della striscia riparte dalla prima
  icona (Pokédex), non dall'ultima usata; nella schermata del titolo un `x`
  troppo presto apre le opzioni.
- Fatto spostato dalla regola (spazio): **Try Battle del debug accende il
  flag 0x4FF** (opponentB 0xFFFF, `TRAINER_FLAGS_START + 0xFFFF` in u16):
  un salvataggio passato da lì non ha 0x4FF a zero.

## 11b Review di #98 (30/11, `/pr-review`)

- Palette OBJ misurate con GDB (`sSpritePaletteTags`, 16 u16, `x/16hx` dopo
  `interrupt` e 3 s di attesa: `dump binary memory` non scriveva nulla): Percorso
  43 7 libere; Vermilion col fumetto di Cara (tag 0x5E51) **8-9 libere** in sei
  punti. Il fumetto non toglie palette agli NPC: punto scartato.
- Corretti: rilettura dei segni su ogni frame lento (ora solo da `ResumeMap`),
  creazione durante una dissolvenza (palette accesa su schermo scuro),
  `CreateSpriteAtEnd` (aggiornato dopo l'NPC). Provato: fumetto all'ingresso a
  Borgo Foglianova e di ritorno dal Pokédex.
