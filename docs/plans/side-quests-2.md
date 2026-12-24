# Piano: missioni secondarie, secondo blocco (21 missioni)

**Stato: CHIUSO (24/12).** Fatte 1-10, 12, 13, 15-22 e 25 (§5.2-§5.5, §5.8, §5.9), fondamenta e ordine di storia
(§5.7), chiusura (§5.10). La **23 è eliminata** e la **24 è in standby** (decisione dell'utente): vivono in
`new_quests.md`. Branch: `plan/side-quests-2`; PR #258, #271, #276, #280, #281; chiusura #282.

Prima del codice leggere `.claude/rules/quest_book.md`, la ricetta `/add-quest` e
`docs/plans/side-quests.md` §2 (D1, regola dei dialoghi).

## 1. Cosa si fa

Previste 23, **fatte 21** (la 23 eliminata, la 24 in standby: §5.8). Il libro mostra **52** missioni, The Journey
compresa (54 id: due sono nascosti). Nomi provvisori, quelli veri nei §5; i numeri sono
quelli della proposta discussa con l'utente (11 e 14 scartati, §6).

| # | Missione | Dove | Cosa chiede | Premio |
| --- | --- | --- | --- | --- |
| 1 | Repellenti per il bosco | varco del Bosco Smeraldo (`Gate_Route2_ViridianForest_hns`, senza NPC) | 3 Repellenti (`MtMoon_Shop_hns`) | Ball |
| 2 | Latte per i marinai | `OlivineCity_Cafe_hns` | 6 Latte Mumu (`Route39_FarmHouse_hns`) | Caramelle Esp |
| 3 | Zuppa di funghi | Azalina | 5 Minifunghi (comuni sui Paras, Bosco di Lecci) | Pietrafoglia |
| 4 | La danza dei Clefairy | `MtMoon_Outside_hns`, notte | un ricercatore studia la danza: 1 Poké Bambola e 3 Lemonsucco (negozio accanto); poi la scena | un **Cleffa** si unisce a te |
| 5 | Ricostruire Cannella | `CinnabarIsland_hns`, Blaine | tre giri di consegne (acqua, cure, Fune di Fuga) | **uovo di Slugma shiny** |
| 6 | Uno Snubbull da Gara | `LilycoveCity_ContestLobby_hns` (sala Gare di Smeraldopoli) | mostrare Snubbull (Percorsi 34-35, 5-8) | sciarpa da Gara |
| 7 | Un vero Clefairy | `VermilionCity_FanClub_hns`, `ClefairyGuy` | mostrare Clefairy (Percorsi 3-4 di notte, Monte Luna) | Pietralunare |
| 8 | La Copiona e Ditto | `SaffronCity_CopyCatsHouse_2F_hns` | mostrare Ditto (Percorsi 34-35) | Velopolvere |
| 9 | Il postino dei regali | Mogania | mostrare Delibird (Via Gelata di notte, Spumarine) | **uovo di Smoochum** |
| 10 | Aiuto infermiera | `FuchsiaCity_PokemonCenter_hns` | **cedere** una Chansey (Percorsi 12-15 e 47); fino ad allora il Centro non cura | Fortunuovo |
| 12 | L'ombra della Torre Sprout | `SproutTower_3F_hns`, notte | lotta: Gengar, dopo la medaglia di Angelo, Lv 25 | cattura |
| 13 | Guasto alla Centrale | `Route10_PowerPlantEntrance_hns`, dopo `FLAG_RETURNED_MACHINE_PART` | lotta: **Manectric Lv 55** | cattura |
| 15 | I cinque fossili | `PewterCity_Museum_1F_hns` | far rivivere Omanyte, Kabuto, Aerodactyl, Lileep, Anorith | da decidere |
| 16 | Il toro della fattoria | `Route39_hns` | lotta: **Tauros alfa Lv 30** | cattura, Latte Mumu |
| 17 | Lo sciame | `NationalPark_Normal_hns` | tre Beedrill di fila, **Lv 16, 17, 19**, senza cure in mezzo | Velenaculeo |
| 18 | Da zero a 68 | `IndigoPlateau_PokemonCenter_hns` | Pokémon a Lv ≥ 68, incontrato a Lv ≤ 10 | Tappo d'Oro |
| 19 | La foto che brilla | `NationalPark_Normal_hns` | uno shiny; **il Gyarados rosso non vale e l'NPC lo dice** | Tappo Bottiglia |
| 20 | Il Magikarp testardo | `LakeOfRage_hns` | Magikarp a Lv ≥ 50 | Avanzi |
| 21 | La luce del faro | `OlivineCity_Lighthouse_hns` | Ampharos allevato da Mareep (Percorsi 31-32) | Calamita |
| 22 | Stella delle Gare | sala Gare di Smeraldopoli | Pokémon con un fiocco vinto in Gara | sciarpa da Gara |
| ~~23~~ | **eliminata** (24/12): la sostituirà Snowveil, `new_quests.md`. Era: Lo scambio infinito | sei NPC, da Borgo Foglianova a Ebanopoli | catena di scambi di oggetti | oggetto raro finale |
| ~~24~~ | **in standby** (24/12): Lettere sul mare | Olivinopoli e Aranciopoli (M/N Acqua) | consegne avanti e indietro | da decidere |
| 25 | Il gigante nella nebbia | Capo Celeste (`Route25_hns`), nonno di Bill | lotta: **Dragonite alfa Lv 65** | cattura |

## 2. Decisioni prese (utente, 22/12)

| # | Decisione |
| --- | --- |
| D1 | **Terza generazione solo da Campione e a Kanto**: niente specie di Gen 3 (né come premio né come avversario) prima. L'esperienza resta essenzialmente Gen 2. Nessuna specie dalla Gen 4 in poi. Quindi i premi di Johto sono strumenti o Pokémon di Gen 1-2. |
| D2 | **Randomizer dei selvatici**: le missioni che chiedono una specie accettano un Pokémon **del tipo giusto**. |
| D3 | **10: Centro proprio bloccato.** Si entra ma Joy non cura e lo dice; la Chansey del Centro non c'è finché non se ne cede una. Chi perde torna **all'ultimo Centro usabile visitato** (Azzurropoli arrivando dalla pista ciclabile). Il punto di volo di Fucsiapoli resta. |
| D4 | **4: scena della danza** dal sorgente di Cristallo (§3.2); la 7 resta quindi con Clefairy. |
| D5 | **5: Slugma shiny.** La battuta (OH-OH-OH) passa al Magcargo di Blaine, che è nella sua squadra (`trainers_hns.party`). |
| D6 | **13 Manectric, 16 Tauros alfa, 17 livelli 16/17/19, 15 i cinque fossili**: approvati. |
| D7 | **25**: approvata; la notte si fa da script (§3.3). |
| D8 | **19**: il Gyarados rosso non vale, detto apertamente. |
| D9 | **Nessun tetto di 40** per ora. |
| D10 | **19**: valgono solo shiny **catturati**, non uova e regali. Slugma della 5 e le quattro uova dei Superquattro sono shiny sicuri e renderebbero la missione gratis. |
| D11 | **10**: il blocco vale anche per i salvataggi avanzati (D3 alla lettera), con lo spostamento del punto di ritorno descritto al §3.4. È l'eccezione voluta alla regola "zero = comportamento di prima". |
| D12 | **9**: uovo di Smoochum: Gen 2, a tema, selvatico solo a Kanto (Spumarine). |

## 3. Fatti verificati (22/12, `master` 064d2506; §3.1, §3.5 e §4 rimisurati il 23/12 su 07a229a1)

### 3.1 Libro e salvataggio

- `QUEST_COUNT` 27 (id 0-26); 27 + 23 = **50 id contro `QUEST_SAVE_MAX_QUESTS` 48**.
- `STATIC_ASSERT(QUEST_COUNT < 32)` in `src/data/quests.h` (maschera a 32 bit
  dell'ordine di storia): va portata a 64 bit.
- **SaveBlock3 è quasi pieno**: 112 byte su 116 (`src/save.c:135`), quindi le tre
  tabelle di `QuestLogSaveData` non possono crescere lì.
- **Posto**: `Pokedex.filler` in SaveBlock2, **12 byte già azzerati** dal passo 19
  (`src/save.c:1207`). Ne bastano 9 (3 tabelle da 3 byte) per altri 24 id: **72**. Nessun
  passo di migrazione nuovo; il campo va azzerato a mano in `ResetPokedex`
  (`src/pokedex.c:1520`), perché `NewGameInitData` non tocca SaveBlock2.
- **Stati**: 16 slot propri (`QUEST_SOURCE_OWN`) e 32 bit di sottomissione, mai usati;
  flag liberi e a zero **0x4EE-0x4FF** (18: i Superquattro hanno preso 0x4DD-0x4ED). Gli
  slot sono meno delle missioni: la fase 1 assegna subito a ognuna slot, bit o flag.
  Var libere: `vars_hns.h`, righe con `VAR_UNUSED_HNS_*` non marcate UNSAFE.

### 3.2 La danza (4)

- Sorgente: `maps/MountMoonSquare.asm` di pret/pokecrystal, `ClefairyDance`: due
  Clefairy, uno segue l'altro, sette movimenti attorno a una roccia, sorpresa, fuga.
  In Cristallo solo il lunedì notte; qui **ogni notte**.
- `MtMoon_Outside_hns` ha già otto Clefairy notturni (`FLAG_NIGHT_POKEMON`) con
  `MOVEMENT_TYPE_WALK_SEQUENCE_*`, e l'evento di Jirachi alla roccia bianca (13,11):
  la scena non deve sovrapporsi.
- Cleffa non è selvatico né regalato in nessuna mappa `_hns`.

### 3.3 Il gigante (25)

- **Notte da script**: `SetTimeOfDay` e `ScrFunc_settimeofday` (`src/overworld.c:4068`)
  forzano l'ora; `UpdateTimeOfDay` cambia tinta e flag dei Pokémon notturni; l'ora vera
  torna da sola al primo cambio di mappa (riga 1004). Dopo la lotta va comunque
  rimessa a 0. Nebbia: `WEATHER_FOG_HORIZONTAL`.
- **Il promontorio** (renderizzato): radura recintata di 4×8 caselle, x 97-100, y 12-19,
  ingresso da sud (98-99, 20). A nord c'è la scogliera, il mare è a est (x ≥ 108).
- **Scena proposta**: il nonno di Bill, a casa (85,13), racconta del canto e chiede di aspettare
  sera con lui; nero, notte, nebbia, sei all'ingresso della radura. Verso da est, la
  camera va al mare, l'ombra di Dragonite arriva in volo da destra e atterra al centro
  (98,14); lo sprite alfa (scala 1,5) ci sta.
- **Conflitti sulla stessa radura**: Suicune (99,12) ed Eusine con
  `VAR_SUICUNE_ENCOUNTERS` 6-7, Misty con `VAR_CERULEAN_CITY_STATE` 2. La missione si
  offre solo a entrambi conclusi.
- Un Dragonite alfa casuale esiste già alla Tana del Drago (roster), solo con OVERWORLD
  CATCH accesa: questo è fisso e non dipende dall'opzione.
- Allenatori di zona 57-58, Misty 61-63. `MakeMonAlpha` (`src/wild_encounter_ow.c:779`)
  va chiamata sul Pokémon di `setwildbattle`: serve uno special (anche per la 16), e lo
  sprite grande va esteso a un oggetto che non è un OWE.

### 3.4 Fucsiapoli (10)

- `setrespawn` è in `FuchsiaCity_PokemonCenter_OnTransition`: si salta finché la missione
  non è chiusa. Il volo dipende da `FLAG_VISITED_FUCHSIA_CITY`, altrove: resta.
- `DoWhiteOut` cura la squadra da solo (`HealPlayerParty`, `src/overworld.c:419`).
- **Salvataggio col punto di ritorno già a Fucsiapoli**: va spostato ad Azzurropoli, se no
  chi perde si sveglia nel Centro chiuso.
- Non accettare l'ultimo Pokémon in grado di lottare. La Chansey ceduta non torna.

### 3.5 Altri

- **5**: Blaine sparisce da Cannella dopo il primo dialogo e va al Dojo
  (`FLAG_HIDE_CINNABAR_BLAINE`): per la missione deve tornare, senza perdere la rivincita
  al Dojo. **Il suo script e i suoi flag ora servono ad altri due**: la missione di
  Lorelei (`e4questgoto E4_LORELEI` in testa a `CinnabarIsland_EventScript_Blaine`, il suo
  ramo viene prima) e la riga di Dojo Leaders, che è fatta se `FLAG_HIDE_DOJO_BLAINE` è
  spento: riaccenderlo per riportarlo a Cannella la toglierebbe dal libro.
- **Uova**: `ScriptGiveStoryEgg` (`src/script_pokemon_util.c`) c'è già: shiny e mai
  randomizzato. Va bene per lo Slugma della 5; per lo Smoochum della 9 no, sarebbe shiny:
  si usa `giveegg`, che il Randomizer cambia alla schiusa.
- **15**: tre fossili alle Rovine d'Alfa (puzzle), due al Museo; il Museo usa già lo script
  di rianimazione `RuinsOfAlph_Lab_EventScript_FossilScientist`. Non c'è un flag per
  specie: decidere come contare chi li ha già fatti rivivere (Pokédex), anche col Randomizer.
- **19**: il Gyarados rosso si riconosce da specie, luogo e livello d'incontro
  (`setwildbattleshiny SPECIES_GYARADOS, 30`, `LakeOfRage_hns`).
- **18, 21**: `MON_DATA_MET_LEVEL`; la 21 controlla un livello d'incontro sotto il 30
  (Flaaffy evolve a 30).

## 4. Spazio misurato

- **ROM 96,15 %** (CI di 9e440671, stesso albero di `master` 07a229a1; 1 292 460 byte
  liberi). Avviso al 98 %.
- **EWRAM 95,34 %**, 12 204 byte liberi: niente buffer nuovi. La CI avvisa dal 97 %.
- **Salvataggio**: §3.1.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Fondamenta**: 72 id (9 byte in SaveBlock2), maschera a 64 bit, slot propri, script comuni "consegna strumenti" e "mostra un Pokémon" (specie o tipo, livello, livello d'incontro, shiny, fiocco), special alfa per lotte da script; missione **1** come prova. **Serve il `.srm`** | **Opus 5.6** | build verde; il `.srm` carica con preferiti e "NEW" invariati e i 9 byte a zero; nuova partita dopo una vecchia: zero; missione 1 completa in emulatore; un id ≥ 48 finto tiene preferito e visto dopo salvataggio e riavvio |
| 2 | **Johto, consegne e allevamento**: 2, 3, 9, 19, 20, 21 | **Sonnet 5.6** | ognuna rifiutata col Pokémon o strumento sbagliato, poi chiusa; premio una sola volta; Gyarados rosso rifiutato; prova col Randomizer |
| 3 | **Kanto, consegne e allevamento**: 6, 7, 8, 18, 22 | **Sonnet 5.6** | come la 2; Poké Bambola della Copiona e Fan Club ancora funzionanti |
| 4 | **Lotte**: 12, 13, 16, 17 | **Opus 5.6** | ogni esito provato (cattura, vittoria, fuga, sconfitta); Tauros grande sulla mappa e alfa una volta preso; niente Manectric prima di Campione |
| 5 | **Scene**: 4, 5, 15 | **Sonnet 5.6** | danza vista per intero in emulatore, Jirachi intatto; Cleffa con squadra piena va al PC; uovo schiuso shiny; rivincita di Blaine intatta |
| 6 | **Il gigante e il Centro**: 25, 10. **Serve il `.srm`** | **Opus 5.6** | scena avviata di giorno: notte, nebbia, poi ora vera; Suicune e Misty intatti; sconfitta dopo Fucsiapoli = Azzurropoli, anche col punto di ritorno vecchio; volo a Fucsiapoli |
| 7 | **Catene**: 23, 24 | **Sonnet 5.6** | catena intera, ogni passo una volta, borsa piena provata |
| 8 | **Dialoghi**: pagina in cui l'utente scrive, poi impaginazione e traduzione | **Sonnet 5.6** | nessun `TODO(dialoghi)` rimasto, testi approvati |
| 9 | **Documenti e revisione finale**: `CHANGELOG.md`, `quest_book.md`, `save.md`, FAQ; `/code-review` medio; ROM. **Serve il `.srm`** | **Opus 5.6** | CI verde, ROM sotto il 98 %, le 23 missioni nel libro nei due temi |

Ogni fase, prima di consegnare: `make check BUILD=hns TEST_SCOPE=core`,
`tools/smoke/smoke.py --maps` e `tools/check_texts.py`, che ora sono in CI.

Modelli: stessi livelli della regola di `/new-plan`, coi nomi correnti.

### 5.1 Dialoghi da scrivere

Fino alla fase 8 gli script hanno segnaposto inglesi `TODO(dialoghi)`. L'utente può
scriverli prima, anche in italiano, nell'ordine che vuole.

**Pagina**: artifact "Dialoghi delle missioni"
(`d1533270-c14b-4648-a16a-8cf8967bf6f7`, collezione `dialoghi`, un documento per battuta:
`m<numero>-<battuta>` con `text`, `claude` = "la scrive Claude", `note`). Raccoglie anche i
nomi per il libro (20 caratteri), i premi della 15 e della 24 e gli oggetti della 23. Si legge
con `db_list`; i testi tradotti vanno riapprovati dall'utente.

Dettagli proposti nella pagina, l'utente può cambiarli con una nota: la 5 chiede 7 Acqua
Fresca, 6 Pozioni Max, 5 Funi di Fuga (cambiate dall'utente); la 7 e la 8 si aprono dopo la storia della Poké
Bambola (`VAR_FAN_CLUB_CLEFAIRY` 2 e 3); le tappe della 23; tre lettere nella 24. **Nella 25
parla il nonno di Bill**: in `Route25_BillsHouse_hns` c'è solo lui, e dice che Bill è a Johto.

**Per ogni missione**: (a) richiesta, con sì/no; (b) rifiuto; (c) promemoria se torni a mani
vuote; (d) consegna e premio; (e) frase di dopo. **In più**:

| # | Chi parla | Righe in più |
| --- | --- | --- |
| 1, 2, 3 | pigliamosche; marinaio o barista; cuoca di Azalina | — |
| 4 | ricercatore della danza | spiega la danza; prima e dopo la scena; "è giorno, torna stanotte"; Cleffa ti segue |
| 5 | Blaine | un testo per ognuno dei tre giri; l'uovo e la battuta su Magcargo |
| 6, 7, 8, 9, 20, 21 | signora delle Gare; uomo del Fan Club; Copiona; bambino di Mogania; pescatore; marinaio del Faro | Pokémon sbagliato; la 7 deve seguire quello che l'uomo dice già sulla bambola; la 21 anche "non l'hai allevato tu" |
| 10 | Joy | Centro chiuso (prima e dopo aver accettato); cessione con sì/no; "è il tuo ultimo Pokémon"; riapertura |
| 12 | monaco della Torre | "di giorno non ride"; dopo la lotta: preso, sconfitto, fuggito |
| 13 | ingegnere della Centrale | come la 12 |
| 15 | scienziato del Museo | una frase per ogni fossile; tutti e cinque |
| 16, 17 | fattore; visitatore del Parco | dopo la lotta: preso, sconfitto, fuggito; la 17 anche fra un Beedrill e l'altro |
| 18 | veterano | livello troppo basso; "non l'hai cresciuto da piccolo" |
| 19 | fotografo | non è shiny; **il Gyarados rosso non vale**; (D10) uova e regali non valgono |
| 22 | giudice delle Gare | nessun fiocco |
| 23 | sei NPC | una richiesta e uno scambio ciascuno |
| 24 | marinaio e ragazza | il testo delle lettere |
| 25 | nonno di Bill | il racconto; "aspettiamo sera"; il canto; dopo la lotta: preso, sconfitto, fuggito |

### 5.2 Fase 1, prima parte: missioni 1, 2 e 3 (23/12)

L'utente ha chiesto di chiudere le tre missioni coi dialoghi già scritti. Bastano gli id
27-29: niente salvataggio nuovo, niente `.srm`.

- **Base comune** `src/side_deliveries.c` + `data/scripts/side_deliveries.inc`; regola:
  `quest_book.md`, "Consegne". Slot propri 0-2.
- **Maschera a 64 bit** dell'ordine di storia: fatta (`QUEST_COUNT` 30).
- **1** varco (5,4), 5 Net Ball. **2** proprietario del Caffè (era il cuoco con una frase da
  marinaio, tolta), 3 Caramelle Esp. M. **3** cuoco nuovo nel Centro di Azalina (10,6),
  Pietrafoglia. Quantità dei premi scelte da Claude.
- **Verificato** in libmgba (`tools/smoke/rom.py`), per ognuna: no, sì, a mani vuote, uno in
  meno, consegna, dopo, salvataggio e Continua; borsa piena sulla 3 (1 e 2: §5.3); libro nei tre stati, tema
  chiaro. Smoke con 484 mappe e test `core` verdi. ROM 96,16 %, EWRAM 95,36 %.
- **Non provato**: tema scuro del libro, partita col Randomizer.

Traduzioni e proprietario del Caffè approvati dall'utente (23/12). Minifunghi: in vendita a
Mogania (500), ma solo da `VAR_MAHOGANY_TOWN_STATE` ≥ 14 (covo Rocket liberato).

### 5.3 Missioni 4-9 (23/12)

Id 30-35, slot propri 3-8, flag 0x4EE-0x4EF. Regola: `quest_book.md`, "Consegne".

- **4** Amy (35,13), sull'unico passaggio, solo di notte (`FLAG_NIGHT_POKEMON` spento), nella **radura** a est (x 39-41,
  y 5-9), ridisegnata dall'utente: via ciliegio e alberi, due grandi a fare da porta, attorno
  alberelli da Testata (metatile 0x005, mappa senza incontri: vuoti). Quattro Clefairy in cerchio
  coi passi di `MountMoonSquare` di Cristallo, inquadratura 2 caselle più su; fuggono negli
  alberelli. Giocatore e Amy guardano nascosti dietro ai
  due alberi, (38,10) e (42,10), poi escono a (40,9) e (41,9), dove Amy resta (`REWARD`, `DONE`);
  il Pokémon al seguito rientra; Cleffa Lv 20 (livello
  scelto da Claude). Jirachi non toccato. A squadra e PC pieni Cleffa aspetta sulla mappa.
- **5** tre giri di fila se gli oggetti ci sono già. Blaine **torna** sull'isola a ogni
  ingresso (prima spariva per sempre); al Dojo propone la missione finché non la si accetta.
- **6** signora in (6,8), Fascia Rosa. **7** e **8** dopo la bambola della Copiona
  (`VAR_FAN_CLUB_CLEFAIRY` ≥ 2 e ≥ 3): Pietralunare, Velopolvere. **9** bambino in
  `MahoganyTown_House1_hns` (9,3), uovo di Smoochum.
- **8, scena**: Ditto copia il primo Pokémon vivo della squadra non più grande di 32x32; se non
  ce n'è resta Ditto.
- **Verificato** in libmgba, per ognuna: no, sì, senza, menu chiuso, Pokémon sbagliato, consegna,
  dopo, salvataggio e Continua. Squadra e PC pieni sulla 4, la 5 e la 9; uovo di Delibird rifiutato; 8 anche con solo Ditto; 4 di giorno e di notte; 8 col
  follower, da ragazzo e da ragazza; 6 col Randomizer; libro nei due temi; negozio.
- **Secondo giro di prove** (chiesto dall'utente): borsa piena davvero (stesso strumento a
  pile da 999) sulle 1, 2, 6, 7, 8: premio tenuto e ridato; Randomizer anche su 7, 8 e 9;
  Blaine con la missione di Lorelei aperta, in ogni stato della 5 e al Dojo: prima il ghiaccio,
  poi i materiali; strumenti base pieni; Lorelei battuta e uovo, con la 5 aperta.
- **Errore trovato così**: col Randomizer dei Pokémon fissi Cleffa diventava un'altra specie
  mentre il testo diceva CLEFFA. Ora `ScriptGiveStoryMon`, mai randomizzato come le uova.
- Blaine è a Cannella solo dopo la Medaglia Terra (`ViridianCity_Gym_hns`).
- **Limite**: con ONE TYPE il Pokémon chiesto va nel PC se è di un altro tipo.
- Testi inglesi e scelte di Claude approvati dall'utente (23/12).

**Resta della fase 1** (Opus 5.6): i 9 byte per arrivare a 72 id (servono dall'id 48) col
`.srm`; special alfa per lotte da script. **Conti**: 7 slot propri e 16 flag liberi per le 14
missioni che restano.

### 5.4 Missioni 10, 12 e 13 (23/12)

Id 36-38, slot propri 9-11, flag 0x4F0. Script: `data/scripts/side_battles.inc`.

- **10** "Help Wanted". Chiuso anche per i salvataggi vecchi: `HelpWanted_FixLastHealLocation`
  in `CB2_ContinueSavedGame` sposta il ritorno da Fucsiapoli ad Azzurropoli (Aranciopoli se
  Azzurropoli non è mai stata vista). Rifiuta l'ultimo Pokémon in grado di lottare e chi tiene
  uno strumento. Il Centro riapre appena ceduta, anche se il Fortunuovo aspetta a borsa piena.
  Joy veloce, Carta Oro e sfida dei Centri: strada solita. **ONE TYPE senza Normale: Centro
  aperto e missione assente**, se no resterebbe chiuso per tutta la partita (scelta di Claude).
- **12** "Shadow on the Tower". Il Saggio del pianterreno, dopo Angelo e l'Anziano (che dà
  Flash). Di notte, a missione aperta, i monaci dell'ultimo piano non ci sono. Gengar Lv 25.
- **13** "Flickering Lights" (nome di Claude). Ingegnere vicino all'ingresso, da Campione.
  Manectric Lv 55, +1 a tutte e cinque le statistiche, Campo Elettrico per tutta la lotta.
- Preso o sconfitto chiude la missione; fuga e sconfitta la lasciano aperta.
- **Verificato** in libmgba: no, sì, prima del tempo, di giorno, cattura, vittoria, fuga,
  sconfitta, dopo, salvataggio e Continua; 10 con ritorno vecchio, sconfitta, borsa piena, due
  Chansey, unico Pokémon, uovo, strumento, Joy veloce, sfida dei Centri, ONE TYPE, Randomizer;
  12 in Nuzlocke e coi selvatici sulla mappa; 13 col Randomizer dei fissi; libro nei due temi.
- **Conti**: 4 slot propri, 15 flag e i **32 bit delle sottomissioni** (`ownSubquests`, mai
  usati) per le 11 missioni che restano.

### 5.5 Missioni 15-18 (23/12)

Id 39-42, slot propri 12-15, bit 0-4 di `ownSubquests` (fossili), flag 0x4F1-0x4F2.
Script: `data/scripts/side_battles_2.inc`; corsa: `src/run_loop.c`.

- **15** "Living Fossils" (testi tutti di Claude). Mostrati anche pochi per volta, evoluzioni
  comprese; premio **Cerotto Abilità**. Randomizer dei fissi: basta il tipo diverso da Roccia.
- **16** "The Raging Bull" (nome di Claude). Garzone nella stalla con quattro Miltank, solo a
  Miltank guarita (`VAR_ROUTE39_BARN` 5). Quelle del pascolo spariscono finché c'è il Tauros;
  latte non in vendita solo a missione **aperta**, quindi anche "A Sea of Milk" aspetta. Il
  Tauros gira nel pascolo e carica da vicino: Lv 30, alfa. Premio 3 Latte Mumu.
- **17** "The Deadly Buzz". Giro di 120 caselle, ~16 s; il "!" sulla testa è quello rosso delle
  missioni, tenuto anche da aperta. Lv 16, 17 e 19 (alfa, l'unico catturabile). Fuga = si
  ricomincia. Alla fine sta accanto al laghetto, (16,26).
- **18** "From Zero to 68". Veterano col Pidgeot; uovo = incontrato a livello 0, vale.
- Le due alfa si prendono **a ogni medaglia**: il limite delle alfa selvatiche avrebbe rifiutato
  il Tauros con tre.
- **Verificato** in libmgba: no, sì, ogni esito di lotta (vittoria, cattura, fuga alla prima e
  alla terza, sconfitta), borsa piena, salvataggio e Continua, carica da 8 posizioni, giro del
  corridore da fermo e camminando, zona Nuzlocke (libera dopo i primi due Beedrill, usata dopo
  il terzo), livelli d'incontro 10 e 11, fossili a gruppi e col Randomizer.
- **Conti**: **zero** slot propri, 13 flag, 27 bit di sottomissioni per le 7 che restano.

### 5.6 Handoff (23/12): da qui riparte la prossima sessione

**Le fasi 1-9 del §5 sono superate** da queste. Una per sessione, branch staccato da
`plan/side-quests-2`, PR con quella base.

| Fase | Cosa | Cancello |
| --- | --- | --- |
| **A** | salvataggio per 72 id e unione con la #268 (sotto). **Serve il `.srm`** | build verde; il `.srm` tiene preferiti, "NEW" e stati; nuova partita dopo una vecchia: zero; un id ≥ 48 tiene preferito e visto dopo salvataggio e riavvio; le 16 missioni nostre e le 6 della #268 nel libro, nei due temi |
| **B** | 19, 20, 21, 22 | rifiuti, premio una volta sola, borsa piena, Randomizer, ONE TYPE |
| ~~**C**~~ | non si fa (24/12): 23 eliminata, 24 in standby. Era: 23, 24 (catene) | catena intera, ogni passo una volta |
| **D** | 25 (Dragonite, §3.3) | di giorno e di notte, ogni esito, Suicune e Misty intatti |
| **E** | documenti, `/pr-review` sull'intero diff, merge in `master`. **Serve il `.srm`** | CI verde, ROM sotto il 98 % |

**La PR #268** (base `master`: *Legends & Mysteries* e cinque storie di HnS) si scontra con noi.
La #258 va sul branch del piano, quindi **le due PR si possono unire in qualunque ordine**; lo
scontro arriva col primo `git merge origin/master` qui. Provato su un worktree: conflitti in
`quests.h` (costanti e dati), `flags_hns.h`, `quest_book.md`, `save.md`, `CHANGELOG.md`,
`README.md`, `AT_A_GLANCE.md`. Testo a parte, il problema è questo:

| | `master` + #268 | noi oggi | noi dopo (proposta) |
| --- | --- | --- | --- |
| id | 27-32 | 27-42 | **33-48** (+6) |
| flag | 0x4EE-0x4F1 | 0x4EE-0x4F2 | **0x4F2-0x4F6** (liberi poi 0x4F7-0x4FF, 9) |
| slot propri, bit | nessuno | 0-15; bit 0-4 | invariati |

- Cediamo **noi**: la #268 arriva prima in `master` e può uscire in una release. Se la #268
  cambia ancora prima del merge, rileggere i suoi numeri.
- **49 id contro 48**: `STATIC_ASSERT` in `src/quest_log.c` ferma la build. L'allargamento del
  salvataggio va quindi fatto **nello stesso giro** del merge, non dopo. Con 19-25: 56 id su 72.
- La #268 ha già la maschera a 64 bit, come noi. Ordine di storia: le sue sei restano in fondo.
- Conteggi nei documenti: 28 della #268 e 40 nostri fanno **46**.
- *Bill's Grandpa* della #268 e la nostra 25 usano **lo stesso nonno di Bill**
  (`Route25_BillsHouse_hns`): la 25 si offre solo a quella conclusa.
- La #268 mette `questadded` in `ViridianForest_hns`, `AzaleaTown_KurtsHouse_hns`, `Route13_hns`,
  `FuchsiaCity_hns`, `MtSilver_PokemonCenter_hns`: nessuno script nostro.

**Salvataggio.** `Pokedex.filler` in SaveBlock2 (offset 0x6C di `Pokedex`) ha **12 byte**, azzerati dal passo 19;
9 vanno ai 24 id nuovi (`favorite`, `seen`, `seenHigh`), da azzerare anche in `ResetPokedex`.
Gli **slot propri sono finiti** e mancano sette missioni: restano 3 byte (6 slot), 27 bit di
sottomissione e 9 flag. **Da decidere nella fase A**, prima della 19, come dividerli; la 23 vuole
anche un contatore di tappe. Se `SAVE_VERSION` cresce, resta il passo 19 com'è.

**Il `.srm` dell'utente** (23/12, PLUS.19; mai nel git, va ricaricato nella sessione nuova):
`saveVersion` 18, slot 1 il più recente (contatore 185). Caricato con la ROM di `85a0372343` dà i
flag 0x4DD-0x4FF **tutti a zero** e gli id 27-42 a stato 0: la rinumerazione non gli costa niente.
Stati diversi da zero, da ritrovare uguali dopo la fase A: id 4 = 4; 2, 15, 16 = 3; 9-13, 17, 19 = 2.
Un salvataggio fatto con le ROM di prova di questo piano invece leggerebbe flag e "NEW" sbagliati.

**Dialoghi** (artifact del §5.1, letto il 23/12; rileggerlo ogni volta):

- **19**: nome "A shining memory"; richiesta, no, promemoria e "non è shiny" scritti; Gyarados rosso, uovo o
  regalo, consegna e dopo li scrive Claude. Il testo dice "non Gyarados, quello ce l'ho già".
- **20**: la scrive tutta Claude, nome compreso. **21-25**: ancora vuoti.
- Traduzione in inglese, nomi della specie e parlanti come nelle altre; le battute aggiunte da
  Claude si segnano "Added" nello script.
- Non ripubblicare la pagina mentre l'utente scrive.

**Decisioni e scelte da portarsi dietro**, oltre a D1-D12 e ai §5.2-§5.5:

- Approvati dall'utente: testi e scelte delle missioni 1-9, filmati di Joy e Chansey, Gengar e
  danza, radura nuova di Monte Luna con Amy nei due punti.
- **Scelte di Claude dette all'utente, senza risposta**: le alfa delle missioni si prendono a ogni
  medaglia; in Nuzlocke i Beedrill non catturabili non usano la zona; latte non in vendita durante
  la 16; premio della 15; 3 Latte Mumu.
- **Offerta senza risposta**: far sparire il "!" durante i dialoghi di tutte le missioni. Oggi
  sparisce solo nelle scene (`SideQuestMarks_Hide`).
- Dopo ogni scena nuova l'utente vuole un **filmato** (mp4), oltre alla ROM zippata in chat.

**Come si è provato**: script Python su `tools/smoke/rom.py` (libmgba): teletrasporto con `DoWarp`,
`QuestLog_SetState`, `ScriptGiveMon` e `AddBagItem` chiamati in RAM, uno screenshot per battuta,
fogli di contatto guardati a occhio. Erano nello scratchpad e non restano. Trappole: `AddBagItem`
va in tasche diverse (borsa piena col latte = riempire la tasca Medicine); le costanti in un `enum`
non passano da `constants()`; col Randomizer anche `ScriptGiveMon` dà un'altra specie.

### 5.7 Fase A, com'è stata fatta (23/12)

La #268 era già in `master`: unita qui, con noi che cediamo i numeri (tabella del §5.6). **I
numeri dei §5.2-§5.5 sono quelli vecchi**: id +6 (33-48), flag +4 (0x4F2-0x4F6); slot e bit uguali.

- **Salvataggio**: `struct QuestLogMoreSaveData`, i 12 byte dell'ex `filler` (SB2 +0x84): 24 id
  (9 byte) e **6 slot propri** (3 byte). Ora 72 id e 22 slot. `SAVE_VERSION` resta 19: il passo
  19 azzerava già quei byte. Solo `quest_log.c` sa dove stanno i bit.
- **Ordine di storia rifatto per intero** (chiesto dall'utente; dalla #268 le cinque storie di HnS erano
  in fondo "in attesa"). Regola: il posto in cui la missione si apre, letto dagli script; la
  spina dorsale resta l'elenco dell'utente (`story-quests.md`, D5):

(tabella del 23/12: l'ordine **finale**, con le cinque missioni arrivate dopo, è nel §5.10)

| Tratto | Missioni, in ordine |
| --- | --- |
| Johto | The Journey, Johto Pokédex, Catch'em all (Johto, Kanto), The Strongest (Johto, Kanto), Type Collector, Alpha Hunter, Shadow on the Tower, Unown Report, The TcloneR, The Famous Soup, Kurt's Balls, **Forest Creatures**, Egg Survey, The Deadly Buzz, Throw Master, The Raging Bull, A Sea of Milk, The Delivery, From Zero to 68 |
| Kanto est | Dojo Leaders, Rocket Infiltrators, Flickering Lights, A Real Clefairy, Original Copy, Hyper Training, **Bill's Grandpa**, **Alola Tour**, **Baoba's Business**, Help Wanted, Ninja School, Safari Challenge |
| Kanto ovest | Living Fossils, The Moon Dance, Friends in the Woods, A New Contestant, Red's Path, Oak's Starters, Eevee in the Sun |
| 16ª medaglia | Rebuilding Cinnabar, i quattro Superquattro, **Sinjoh Tour**, Legends & Mysteries |

- Regola `quest_stories.md` nuova (The Journey, Legends, storie di HnS): `quest_book.md` superava gli 8 KB.
- **Verificato** col `.srm` dell'utente in libmgba: stati uguali al §5.6, preferiti e "NEW" uguali
  ai bit letti dal file; i 47 titoli nell'ordine giusto nei due temi; preferiti sugli id 0, 47 e
  48 dopo salvataggio dal menu e riavvio; `NewGameInitData` dopo quella partita: tutto a zero. In CI:
  `test/quest_log.c` e `test/save.c` (byte sporchi in ogni versione). Test `core` e smoke su 484
  mappe verdi. ROM 96,27 %, EWRAM 95,37 %.
- **Non provato**: uno slot proprio ≥ 16, perché nessuna missione lo usa ancora.

**Handoff per la fase B** (missioni 19, 20, 21, 22; Opus 5.6 o Sonnet 5.6):

- **Divisione dei posti**: slot 16-19 alla B, 20 alla 24, 21 alla 25. La **23 non ha slot**: sei
  sottomissioni proprie (bit 5-10), il passo è quante sono fatte, più un flag "accettata" (0x4F7). Le tre
  lettere della 24: bit 11-13. Id 49-55. Flag liberi 0x4F7-0x4FE: **non 0x4FF**, lo accende
  Try Battle del debug.
- La prima missione con uno slot ≥ 16 prova anche salvataggio e riavvio di quello slot.
- Posto nell'ordine: 19 dopo The Deadly Buzz (Parco), 20 prima di The Delivery (Lago d'Ira), 21
  dopo A Sea of Milk (Faro), 22 dopo A New Contestant; la 23 a Borgo Foglianova, la 24 a
  Olivinopoli, la 25 dopo Bill's Grandpa.
- Dialoghi: rileggere l'artifact del §5.1. Al 23/12 mancavano 21-25.
- Conteggi nei documenti: 46 missioni secondarie (41 nostre e 5 di HnS).

### 5.8 Fase B, com'è stata fatta (23/12)

Id 49-52, slot 16-19, nessun flag. Script: `data/scripts/side_shows_2.inc`; condizioni: `CheckShownMon`
(`side_deliveries.c`). Trappole nella regola `side_deliveries.md`.

- **19** "A Shining Memory": fotografo al Parco (19,46). Testi dell'utente per richiesta, no, promemoria e "non è
  shiny", il resto di Claude. Rifiutato **ogni** Gyarados, non solo il rosso: è quello che dice il testo ("non
  Gyarados, quello ce l'ho già"), e con lo scaling il rosso non si distingue. Rifiutati anche starter shiny, premi di
  Cody, Cara e TcloneR. Col Randomizer dei fissi il rosso diventa un'altra specie e **vale**.
- **20** "Stubborn Magikarp": pescatore al Lago d'Ira (39,35). **21** "Guiding Light": il marinaio che c'era già
  al Faro, 1F, solo ad Amphy guarita (`VAR_OLIVINE_CITY_STATE` ≥ 5). **22** "Contest Star": giudice in sala
  Gare (6,2: fra due quadri, non davanti). Testi e nomi tutti di Claude, **da approvare** (21 e 22 erano vuote nella pagina).
- **22, premio**: la sciarpa della categoria in cui il fiocco è più alto (scelta di Claude).
- **Trovato e corretto**: a borsa piena `giveitem` taceva in tutte le missioni con uno strumento in premio (Help
  Wanted aveva già la sua riga). Ora dicono che la borsa è piena.
- **Verificato** in libmgba col `.srm` dell'utente: 34 casi di `CheckShownMon` (livelli 49/50 e 29/30, uova,
  regali, scambi, Randomizer, cinque fiocchi); le quattro conversazioni intere, con borsa piena, salvataggio
  e riavvio a premio in sospeso (primi slot ≥ 16), un solo premio; libro nei due temi. `core` 143 passati, smoke 484 mappe.
- **Non provato**: ONE TYPE in gioco (il fiocco di una Gara vera è provato nel §5.10).

**Decisioni dell'utente dopo la fase B (24/12)**: per la 19 lo Shiny Genome **vale** (costa 30.000, era 1000: non
va riconosciuto né rifiutato). La **23 è eliminata**: al suo posto entrerà la hack Snowveil (`new_quests.md`), fuori da
questo piano. La **24 è in standby**, senza data.

**Handoff per la fase D** (25, Dragonite alfa a Capo Celeste; Opus 5.6): §3.3 e §5.6. I testi li **scrive l'utente**:
rileggere la pagina dei dialoghi prima del codice. Posti: **id 53**, il primo libero, e **slot 20** (la divisione del
§5.7 fra 23, 24 e 25 non vale più: restano liberi slot 21, bit 5-31 e flag 0x4F7-0x4FE). Si offre solo a *Bill's
Grandpa* conclusa. Poi la fase E chiude il piano. 50 missioni secondarie nei documenti (45 nostre e 5 di HnS).

### 5.9 Fase D, com'è stata fatta (24/12)

**25** "A Shadow in the Fog": id 53, slot 20, nessun flag salvato. Script `data/scripts/fog_shadow.inc`, sprite e controlli
`src/fog_shadow.c`; trappole nella regola `side_deliveries.md`. Dialoghi dell'utente; di Claude solo la domanda breve di
quando si torna dal nonno.

- **Quando**: *Bill's Grandpa* conclusa, `VAR_SUICUNE_ENCOUNTERS` ≥ 8 e `VAR_CERULEAN_CITY_STATE` ≥ 3 (Misty e Suicune usano
  le stesse caselle). Sentire la storia accetta la missione; il secondo "no" la lascia attiva.
- **Scena tutta da script** (dubbio dell'utente: e se vola via?): il giocatore non ha mai i comandi. Notte e nebbia sempre;
  il canto è il verso di Dragonite rallentato (`CRY_MODE_DYNAMAX`), senza musica; i **due occhi bianchi** nella nebbia
  vengono dal racconto del nonno e sono i suoi: il corpo prende forma intorno a loro (appunto dell'utente), poi vola da lì.
- **Come si chiude** (domanda dell'utente): il nonno raggiunge il giocatore, dice la battuta dell'esito e si torna a casa
  sua. Solo la cattura conclude; battuto o fuggito si ritenta subito, senza limite di giorni (approvato dall'utente).
- **21, corretta**: nella fase B non erano stati riletti i dialoghi dell'utente. Ora sono i suoi, il nome è "A Mighty Flash" e
  il Pokémon esce dalla Ball prima del lampo. I due promemoria dell'utente si contraddicevano su Flaaffy: vale l'ultimo
  scritto (un Flaaffy catturato va bene, confermato), che è la regola già in uso (incontrato sotto Lv 30; allargata nel §5.10).
- **Verificato** in libmgba col `.srm`: i tre "no", le tre condizioni di apertura, presa (Lv 65, 70 con lo scaling dell'utente;
  alfa, in squadra), battuto e fuggito **due volte di fila**, sconfitta; ora, tempo e musica veri al ritorno; partenza di giorno e
  di notte; salvataggio e riavvio; Nuzlocke, ONE TYPE e Randomizer dei fissi; libro nei due temi; capo in una
  visita normale (Misty al suo posto, niente notte); 21 intera con borsa piena. `core` 143 passati, smoke 484 mappe.
- **Non provato**: con la musica in ascolto (il driver non dà audio): il silenzio è letto dai valori, non sentito.

**Handoff per la fase E** (chiusura; Opus 5.6): PR `plan/side-quests-2` → `master`, `/pr-review` sull'intero diff,
documenti (51 missioni secondarie: 46 nostre e 5 di HnS), ROM del branch provata. Liberi: slot 21, bit 5-31, flag
0x4F7-0x4FE, id da 54. **Da chiedere all'utente**: i testi di Claude di 20, 22 e i pezzi aggiunti di 19.

### 5.10 Fase E, com'è stata fatta (24/12)

- **`master` unito** (lotta automatica nel campo, #278 e #279): nessun conflitto; salvataggio, flag e `SAVE_VERSION` non si
  toccano. Nel CHANGELOG restavano due "Added" per la stessa versione: ora una.
- **Testi di Claude di 19, 20 e 22** approvati dall'utente ("tutto il resto è ok").
- **Revisione sull'intero diff**: quattro difetti, riprodotti in emulatore prima e dopo la correzione.
  - Centro di Fucsiapoli: la spiegazione della Pokérus (una volta per partita) lasciava il messaggio a schermo e i personaggi fermi.
  - Limite di squadra 1: la missione 10 non si poteva chiudere e il Centro restava chiuso per sempre. Ora è come ONE TYPE.
  - Randomizer dei selvatici: con un solo Pokémon Normale in squadra Joy se lo prendeva senza dire quale. Ora si sceglie sempre.
  - 21: con lo scaling i Flaaffy del Percorso 43 arrivano a Lv 38 (alfa e DexNav oltre) ed erano rifiutati come "catturato da
    Ampharos". Ai Percorsi 31, 32 e 43 ora vale ogni livello: lì Ampharos non c'è, nemmeno degli allenatori (TcloneR).
- **Segnali temporanei**: tutte le mappe del piano ricontrollate dopo l'albero del Percorso 25; nessun altro condiviso per errore.
- **Verificato** sulla ROM unita col `.srm` dell'utente: le 21 missioni giocate dall'offerta al premio (le lotte con la cattura),
  un solo premio, salvataggio e riavvio; 25 anche vinta, persa e in Nuzlocke; consegna col Randomizer (rinuncia e scelta).
  `core` 159 passati, smoke 484 mappe, testi 0 problemi. ROM 96,34 %, EWRAM 95,90 %.
- **22, con una Gara vera** (rango Normal, solo tasti, condizione del Pokémon al massimo): vinte SMART e TOUGH, fiocco,
  salvataggio e riavvio, foulard giusto e uno solo; arrivando secondi (COOL e BEAUTY) niente fiocco e niente premio.
- **16, Tauros che carica a scontro automatico in corso**, in ogni fase (chiamata, corsa, saltelli vinti e persi, selvatico
  sconfitto, ritorno) e girando l'angolo da solo: lotta sempre singola, scontro chiuso, Esp. e PS dati una volta e solo a
  esito deciso, foglietto dopo la lotta, follower che torna. Un selvatico rimasto sulla strada viene coperto dal Tauros: solo estetico.
- **Non provato**: l'audio della 25.

- **Ordine finale del libro** (ricontrollato su richiesta dell'utente, condizione di apertura per condizione): *The
  Delivery* ora sta prima di *Stubborn Magikarp*, perché a Mogania si passa prima che al Lago d'Ira. La tabella della FAQ
  segue lo stesso ordine.

| Tratto | Missioni, in ordine |
| --- | --- |
| Johto | The Journey, The Johto Pokédex, Catch'em all in Johto!, Catch'em all in Kanto!, The Strongest in Johto, The Strongest in Kanto, Type Collector, Alpha Hunter, Shadow on the Tower, Unown Report, The TcloneR, The Famous Soup, Kurt's Balls, Forest Creatures, Egg Survey, The Deadly Buzz, A Shining Memory, Throw Master, The Raging Bull, A Sea of Milk, A Mighty Flash, The Delivery, Stubborn Magikarp, From Zero to 68 |
| Kanto est | Dojo Leaders, Rocket Infiltrators, Flickering Lights, A Real Clefairy, Original Copy, Hyper Training, Bill's Grandpa, A Shadow in the Fog, Alola Tour, Baoba's Business, Help Wanted, Ninja School, Safari Challenge |
| Kanto ovest | Living Fossils, The Moon Dance, Friends in the Woods, A New Contestant, Contest Star, Red's Path, Oak's Starters, Eevee in the Sun |
| 16ª medaglia | Rebuilding Cinnabar, Lorelei's Watch, The Nameless Grave, The Hundredth Defeat, The First Scale, Sinjoh Tour, Legends & Mysteries |

**Liberi per chi viene dopo**: id da 54 (72 al massimo), slot 21, bit di sottomissioni 5-31, flag 0x4F7-0x4FE.

## 6. Scartato, e perché

- **11, Smeargle per il pittore**: piace all'utente, esclusa per ora.
- **14, Mimikyu** e **Rotom per la 13**: oltre la Gen 3.
- **Aerodactyl in fuga dal Museo**: sostituito dai cinque fossili (15).
- **Pichu per la 13**: già selvatico al Percorso 31 e già protagonista al Bosco Smeraldo.
- **Uova di Gen 3** (Shroomish, Feebas, Kecleon, Snorunt): D1.
- **Polvostella e Pezzo Stella per la 4**: troppo rari per l'utente.
- **Uovo di Magby per la 5**: Magby è già selvatico a Cannella.
