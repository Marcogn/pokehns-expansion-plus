# Piano: censimento DexNav esteso (Johto completo e Kanto dopo il Campione)

**Stato (22/12): fasi 1, 2 e 3 fatte** (§7), resta la PR di chiusura verso `master`. Branch: `plan/dexnav-census`. Chiude #223.

## 1. Cosa si fa

La missione L (Al, l'assistente di Elm a Borgo Foglianova) oggi chiede di catturare ogni Pokémon selvatico dei 18 percorsi di Johto 29-46. Il piano la trasforma in un controllo "ho preso tutto quello che c'è qui?":

1. **Johto**: ai 18 percorsi si aggiungono i percorsi 26, 27 e 47-50, i luoghi (grotte, torri, foreste, Safari) e le città con Pokémon sull'acqua.
2. **Kanto**: un **secondo censimento**, dallo stesso Al, dopo essere diventati Campione: percorsi, luoghi e città di Kanto.
3. Ogni area finita ha il suo premio, come oggi. Il quest book mostra le aree, Al chiama quando un'area è completa.

## 2. Decisioni prese (utente, 21/12)

| # | Decisione |
| --- | --- |
| D1 | **Aree**: percorsi, **luoghi raggruppati** (una voce per luogo, con tutti i piani insieme), **città con incontri sull'acqua e zone Safari** (una voce per Safari). Restano fuori Alola, Sinjoh, Isola Remota, Isola del Sud e il Parco Nazionale durante la Gara Insetti (§3). |
| D2 | **Catturabile = come il DexNav**: erba e acqua (Surf), tutte le fasce orarie. Restano fuori pesca, Spaccaroccia e incontri nascosti, come oggi (`CensusScanRoute`). |
| D3 | **Kanto**: lo dà **Al a Borgo Foglianova dopo `FLAG_IS_CHAMPION`** (impostata nella Sala d'Onore di Johto, `data/maps/PokemonLeague_HallOfFame_hns/scripts.inc`). La **scala dei premi è quella di Johto** (Caramelle Esp. per gruppi, un Tappo d'Oro ogni 6). Il **premio finale di Kanto** e il comportamento delle chiamate per Kanto li sceglie l'utente in fase 2. |
| D4 | **Divisione fra le regioni**: un'area appartiene al censimento di Johto se si raggiunge **prima** di `FLAG_IS_CHAMPION`, altrimenti a Kanto. Per questo Percorsi 26/27, Cascate Tohjo e Via Vittoria vanno a Johto, mentre Percorso 28 e Monte Argento vanno a Kanto. La fase 1 lo ricontrolla sulle mappe. |
| D5 | **Salvataggi vecchi**: i premi già ritirati dei 18 percorsi restano ritirati. Le aree nuove arrivano da finire. Chi ha già chiuso Johto (`FLAG_SQ_CENSUS_DONE`) può ritirare i premi delle aree nuove, ma **non riceve di nuovo** il premio finale. **Confermata dall'utente il 22/12.** |
| D7 | **Percorsi 49, 50 e Snowswept Cavern fuori** dai due censimenti (utente, 22/12): sono nella regione di Sinjoh (`REGION_HISUI` nei `map.json`) e ci si arriva solo dal Monte Argento. Il §1 e il §3 li contavano a Johto. |
| D6 | **Fasi condensate** (poco utilizzo): fondamenta più dati in una fase, contenuto più chiusura nell'altra. |

## 3. Fatti verificati (21/12, `master` 5ca9f74f)

**Codice di oggi** (`src/side_quests.c`, blocco "L: DexNav Census", da `:1309`):
- `sCensusMaps[CENSUS_ROUTE_COUNT]` (`:1313`) elenca una mappa per voce. `GetCensusHeader` (`:1332`) mette in cache l'header per voce: **una sola mappa per voce**, quindi vanno generalizzati per i luoghi su più piani.
- Due `STATIC_ASSERT` legano tutto a 18 voci (`:1324-1325`): 16 bit di `VAR_SQ_DEXNAV_CENSUS` più le 2 flag `FLAG_SQ_CENSUS_PRIZE_16/17`, e taglia della caramella = indice / `CENSUS_CANDY_GROUP` (4), da XS a XL. Con 50 voci **va rifatta la regola delle taglie** (per esempio indice × 5 / numero di voci).
- `GetCensusDoneMask` (`:1425`) è un **`u32`** messo in cache per frame (`gMain.vblankCounter1`): sopra 32 voci serve una bitmap. Il quest book lo chiama spesso (`quest_book.md`: "G e L costano", mai a ogni frame). Con 90 voci e più mappe per voce **il costo va misurato** (ROM strumentata o cicli in mGBA).
- Il randomizer dei selvatici blocca la missione senza MAP BASED (`Census_IsBlockedByRandomizer`, `:1364`), e per le specie usa `RandomizeWildEncounter(..., mapNum, mapGroup, ...)` (`:1359`): con più mappe per voce si passa la mappa del piano, non quella della voce.
- Costanti e stati in `include/constants/side_quests.h:208-234`. Flag in `include/constants/flags_hns.h:1212-1216` (`ACCEPTED`, `PRIZE_16/17`, `DONE`, `DUE`). `VAR_SQ_DEXNAV_CENSUS` = 0x40DA (`include/constants/vars_hns.h:120`).
- Script di Al: `data/maps/NewBarkTown_hns/scripts.inc:297-372` (`Census_GetScriptState`, `Census_PrepareClaim`, `Census_GetClaimGold`). Chiamata: `Census_ShouldCall` (`side_quests.c:1693`), da `field_control_avatar.c:914` verso `NewBarkTown_EventScript_CensusCall`.
- Quest book: `src/data/quests.h:1490-1530`. `sCensusSubquests[CENSUS_ROUTE_COUNT]` è fatto con le macro `CENSUS_ROUTE(n, candy)`, testo "Prizes collected: {STR_VAR_1}/18". `QUEST_COUNT` = 20 e `QUEST_SAVE_MAX_QUESTS` = 48 (`include/constants/quests.h:46-60`): **una missione nuova per Kanto ci sta** senza migrazione. Le sottomissioni del censimento non usano bit propri (`QUEST_OWN_SUBQUEST_COUNT` = 0).

**Aree** (script su `src/data/wild_encounters.json`, solo mappe `_HNS` con `land_mons` o `water_mons`, escluse quelle di D1): **90 voci**, di cui **18 già esistenti** e **72 nuove**.
- **Johto (circa 50)**: percorsi 26, 27, 29-50 (24); città New Bark, Cherrygrove, Violet, Ecruteak, Olivine (città e porto), Cianwood, Blackthorn (7); luoghi Sprout Tower (2), Ruins of Alph (esterno e B1F), Union Cave (3), Slowpoke Well (2), Ilex Forest, Burned Tower (2), National Park (solo `NORMAL`), Whirl Islands (6), Cliff Edge (grotta e cancello), Mt. Mortar (4), Lake of Rage, Ice Path (5), Dragon's Den, Dark Cave (2), Tohjo Falls, Tin Tower (7), Safari Zone di Johto (6 zone `SAFARI_ZONE_*_HNS`), Victory Road (3, `VICTORY_ROAD_KANTO_*_HNS`), Snowswept Cavern (regione da controllare).
- **Kanto (circa 40)**: percorsi 1-22, 24, 25, 28 (25: il 23 non ha header); città Viridian, Cerulean, Vermilion (città e porto), Celadon, Fuchsia, Cinnabar (6); luoghi Viridian Forest, Mt. Moon, Rock Tunnel (2), Diglett's Cave, Seafoam (2), Cerulean Cave (3), Rocket Hideout B1F, Safari di Fuchsia (4 zone), Mt. Silver (8 mappe).
- Pallet Town ha solo pesca e Spaccaroccia, quindi resta fuori per D2.
- Il raggruppamento definitivo e la regione di ogni voce si scrivono in fase 1 come **tabella nel piano**. La lista delle specie non si scrive mai a mano: si legge dagli header.

## 4. Spazio misurato

> **Corretto in fase 1 (§7)**: le var elencate qui sotto **non sono libere** (nomi letti in `vars.h` di Emerald, non in `vars_hns.h`) e le flag già a zero erano 42, non 44. I premi stanno in SaveBlock2. Il punto resta com'era scritto, come monito.

- **Salvataggio, premi ritirati**: servono **72 bit nuovi**. Sono già a zero nei salvataggi vecchi le flag **0x4D4-0x4FF, cioè 44** (passo 17, `save.md`), che non bastano. Le var `VAR_UNUSED_0x40E5`, `0x40F7`-`0x40FC` e `0x40FF` (8 × 16 bit, `include/constants/vars.h:252-278`) **non sono garantite a zero**: si usano solo con un **passo di migrazione** nuovo in `LoadGameSave()` che le azzera (CLAUDE.md §4). L'alternativa è l'ultimo `u32` libero di SaveBlock3 (`save.md`: 4 byte), da non consumare qui. La scelta e la misura (`nm -S pokehns.elf` su `gSaveblock1/2/3`) si fanno in fase 1.
- **Quest book**: una missione in più (20 → 21 su 48), senza migrazione.
- **ROM**: `master` 5ca9f74f, CI run 50751808797, al **96,03%** con 1.330.876 byte liberi. Tabelle e testi di 72 aree valgono qualche KB.
- **Tempo di CPU**: da misurare in fase 1 (§3, `GetCensusDoneMask`).

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Fondamenta e aree.** Prima conferma D5 con l'utente. Poi: tabella delle aree (voce → elenco di mappe, regione) generata o scritta e controllata da uno script sul JSON, e scritta nel piano. Generalizzare scansione, maschere (bitmap), cache dell'header per mappa e taglie delle caramelle. Spazio per i premi (flag 0x4D4+, var con passo di migrazione N): la mappatura **conserva i 16 bit e le 2 flag di oggi** per i 18 percorsi. Due censimenti (Johto e Kanto) nella stessa API, Kanto ancora senza script. Costo di `GetCensusDoneMask` misurato. `save.md` aggiornato. | **Opus 5.5** | Build verde. **Con il `.srm` dell'utente** (se ha premi del censimento ritirati, altrimenti un `.sav` preparato da una build di `master` con il debug): dopo il caricamento gli stessi percorsi risultano ritirati e le aree nuove risultano da fare, e le var del passo valgono 0 lette dalla RAM. Un'area di più piani diventa completa solo con le specie di tutti i piani: caso che fallisce con la sola prima mappa. Liste di 3 aree confrontate col DexNav in emulatore. Costo misurato e annotato. |
| 2 | **Contenuto e chiusura.** Script di Al per Kanto (dopo `FLAG_IS_CHAMPION`), testi, missione di Kanto nel quest book con immagine, voci di Johto aggiornate (non più "/18"), chiamate e premio finale di Kanto **scelti dall'utente** (D3), blocco del randomizer per tutte e due. `CHANGELOG.md`, `quest_book.md` §L, FAQ se serve. Poi **`/code-review` medium sull'intero diff**, ROM consegnata e PR `plan/dexnav-census` → `master`. | **Sonnet 5.5** (la revisione finale con **Opus 5.5** se c'è utilizzo, altrimenti Sonnet con `/code-review` medium) | Build e CI verdi. In emulatore, con debug (completare un'area con giveitem o catture): Al offre Kanto solo con `FLAG_IS_CHAMPION`; ritiro di un premio di Johto e di uno di Kanto; chiamata ricevuta; quest book con le due missioni e le immagini; randomizer senza MAP BASED → stato bloccato per tutte e due. **`.srm` utile ma non obbligatorio** (un salvataggio dopo il Campione accorcia la prova). |

## 6. Scartato, e perché

- **Una voce per piano**: oltre 100 voci e altrettanti bit, e un luogo si finirebbe a pezzi (D1).
- **Pesca, Spaccaroccia e incontri nascosti**: le liste non coinciderebbero più con quelle del DexNav (D2).
- **Alola, Sinjoh, Isola Remota, Isola del Sud, Gara Insetti**: sono mappe speciali o d'evento, non posti dove "prendere tutto".
- **Usare l'ultimo `u32` libero di SaveBlock3**: è l'ultimo margine del blocco (`save.md`). Ci sono var libere azzerabili con un passo.
- **Tabelle di specie scritte a mano**: divergerebbero dagli incontri. La fonte resta `gWildMonHeaders`.

## 7. Diario delle fasi

### 7.1 Fase 1, com'è stata fatta (22/12)

**Cosa c'è ora**
- **Tabella unica** `src/data/census_areas.h` (X-macro, una lista per regione): nome, taglia della caramella, id del premio, mappe. La leggono la missione (`side_quests.c`) e il quest book (`quests.h`). La controlla in CI `tools/check_census_areas.py`: ogni mappa `_HNS` con erba o acqua sta in un'area sola o fra le escluse, id unici, percorsi 29-46 con i loro id 0-17. `--table` stampa la tabella qui sotto, `--species "Union Cave"` le specie di un'area.
- **87 aree: 48 a Johto, 39 a Kanto** (136 mappe). Rispetto al §3: via 49, 50 e Snowswept Cavern (D7); **Rocket Hideout B1F va a Johto** (è sotto Mogania, si visita con la settima medaglia).
- **API con la regione** (`CENSUS_JOHTO`, `CENSUS_KANTO`): `Census_GetState`, `_IsAreaDone`, `_IsAreaCollected`, `_CountPending`, `_CountCollected`, `_GetAreaCount`. Kanto è `NOT_READY` fino a `FLAG_IS_CHAMPION`; ha già `FLAG_SQ_CENSUS_KANTO_ACCEPTED` (0x4D6) e `_DONE` (0x4D7).
- **Taglie delle caramelle scritte nella tabella**, non più da indice / 4: i 18 percorsi tengono quella che avevano, le aree nuove di Johto seguono il punto della storia, Kanto va a gruppi di 8 nell'ordine della lista (i livelli lì sono quasi tutti 43-47).
- **D5**: `DONE` ora vuol dire premio finale dato **e** tutto ritirato. Con la flag `DONE` e aree nuove da fare la missione torna `ACTIVE` / `REWARD`, mai `FINAL`.

**Salvataggio (`SAVE_VERSION` 19)**: `pokedex.censusPrizes[9]` in SaveBlock2 (+0x63 di `struct Pokedex`, dal filler di Emerald dopo i flag del TcloneR), id 18-86; i 16 bit e le 2 flag di prima restano dov'erano. Il passo azzera anche i 12 byte di filler rimasti. `gSaveblock1/2/3` non cambiano taglia (0x3E10, 0xFB4, 0x70). **Le var del §4 erano sbagliate**: 0x40E5 e 0x40FC sono del TcloneR, 0x40F7-0x40F9 del DexNav, 0x40FA-0x40FB il seme del randomizer; azzerarle avrebbe cancellato quei progressi. Libera resta solo 0x40FF.

**Costo** (cicli esatti in libmgba, 280.896 a fotogramma)

| Caso | `master` (18 percorsi) | Fase 1, Johto | Fase 1, Kanto |
| --- | --- | --- | --- |
| Prima scansione, Pokédex pieno | 1,21 | 3,16 | 2,44 |
| Dopo una cattura | 1,21 | 0,19 | - |
| Prima scansione, randomizer MAP BASED, Pokédex pieno | 16,8 | 30,9 | 12,3 |
| Dopo una cattura, idem | 16,8 | 1,3 | - |
| Riletta senza cambiamenti | 0, ma solo nello stesso fotogramma | 0,04 | 0,03 |

La cache di prima valeva un fotogramma: una scansione più lunga di così si sarebbe rifatta a ogni riga del libro. Ora vale finché non cambia ciò che la determina (flag catturati, opzioni e seme del randomizer); se il Pokédex cresce soltanto, le aree finite non si rileggono.

**Verificato** (libmgba guidata da un programma C, `docs/claude/emulator.md`)
- **Migrazione**: l'utente non ha caricato il `.srm`, quindi due `.sav` scritti dalla ROM di `master` 89639814 (v18) con il filler sporcato a `FF` (riletto `FF` dalla ROM di `master`). A, 7 premi: caricato, v19, `censusPrizes` e filler a zero, stessi 7 percorsi ritirati, aree nuove da fare. B, 18 premi e `DONE`: stessi 18 ritirati, 8 aree nuove da riscuotere, ritirate parlando con Al, poi `ACTIVE`; con tutto ritirato `DONE`, mai `FINAL`. Salvato e ricaricato: il premio nuovo resta. `ResetPokedex` azzera i premi.
- **87 aree su 87** contro una lettura indipendente di `gWildMonHeaders`: complete con tutte le specie, incomplete se ne manca una. **Le 16 aree in cui la prima mappa non basta** restano incomplete con le sole specie di quella.
- **DexNav vero** (4 orari): Union Cave 13 specie, Dark Cave 10, Percorso 47 10: uguali al censimento. Alle 12 è stata letta solo Union Cave (la prova si è fermata lì), alle 5, 19 e 23 tutte e tre.
- Quest book con 48 righe, `!` blu su Al, ritiro in serie, chiamata dopo una cattura ("Ruins of Alph!"), elenco di 2-3 nomi, "4 areas" oltre tre nomi e "3 areas" se i nomi non stanno nella riga.
- ROM al 96,05%, 1.323.820 byte liberi.

- **`.srm` vero dell'utente** (22/12, v18, dopo la Lega, censimento già chiuso): v19, 18 premi e `DONE` conservati, byte nuovi a zero, var di DexNav/TcloneR/seme invariate; Johto `REWARDS` con 43 aree complete su 48, Kanto `NEW`.
- **Aree che la storia chiude per sempre: nessuna** (domanda dell'utente). Riempimento tile per tile delle mappe della ROM (collisioni, elevazione, salti, warp, connessioni, NPC con i flag del suo salvataggio): tutte le mappe delle 87 aree si raggiungono, tranne quelle dietro ai mulinelli (MN) e a tre guardie che poi si spostano (saggio di Tin Tower, Monte Argento, Grotta Celeste). Rimessi al loro posto i 287 NPC già spariti: nessuna area persa. Rocket Hideout resta aperto (`MahoganyTown_Shop_OnLoad`, stato >= 5). Sudowoodo ricompare a ogni Lega di Kanto, ma si toglie di nuovo.
- **Tin Tower dipende dalla scelta Lugia/Ho-Oh**: con Ho-Oh si apre prima della Lega (Campana Chiara), con Lugia solo a Kanto (Ala d'Arcobaleno, vecchio di Plumbeopoli). **Resta in Johto** (deciso dall'utente, 22/12): il censimento non ha scadenza.

**Non provato**: una cattura vera in lotta (è stata chiamata `SideQuests_OnCatch` a mano, poi un passo vero).

**Handoff per la fase 2 (Sonnet 5.5)**
- **Script di Al**: gli special (`Census_GetScriptState`, `_Accept`, `_PrepareClaim`, `_GetClaimGold`, `_MarkClaimed`) lavorano su `sCensusScriptRegion`, **sempre `CENSUS_JOHTO`: nessuno la scrive ancora**. Serve uno special che la imposti **all'inizio di ogni dialogo** (è una static, resta fra un dialogo e l'altro). `Census_CanGiveFinal` e `Census_GiveFinal` sono solo di Johto (starter, `FLAG_SQ_CENSUS_DONE`).
- **Un NPC, due missioni**: decidere cosa dice Al se ha premi di tutte e due; `GetMark_Census` (`side_quest_marks.c`) legge solo Johto.
- **Chiamate e Pokégear** girano già su tutte le regioni **accettate**: la scelta dell'utente (D3) può solo toglierle a Kanto. Premio finale di Kanto: da chiedere.
- **Quest book**: per Kanto riusa `CENSUS_SUBQUEST` con `CENSUS_KANTO_AREAS`; `GetCensusProgress` e `BufferCensusText` hanno Johto fisso.
- **Testi rimasti su "route"**: `sText_CensusDone`, e in `NewBarkTown_hns/scripts.inc` Intro, Rewards, Final. FAQ (§DexNav Census: "29 to 46", tabella dei premi, "all 18 routes").
- **Caso limite da dire all'utente**: chi aveva 18 premi su 18 ma **non** il premio finale (squadra e PC pieni, o borsa piena) ora lo riceve solo dopo tutte le 48 aree.
- **Specie disattivate** (gen 9, id 906-955): `SpeciesToNationalPokedexNum` su quegli id fa scattare l'`assertf` di `SanitizeSpeciesId`. Nessuna area ne contiene.

### 7.2 Fase 2, com'è stata fatta (22/12)

**Decisioni dell'utente**: premio finale di Kanto = **Pikachu compagno** (`SPECIES_PIKACHU_STARTER`, Lv. 5, IV 31, non evolve) + 1 Tappo d'Oro; chiamate di Kanto **come Johto**. "Partner" invece del Pikachu normale è una scelta della sessione, comunicata all'utente.

**Cosa c'è ora**
- **Un solo Al**: `Census_SelectRegion` sceglie il censimento di cui ha più da dire (premio > offerta > in corso > chiuso; a pari Johto, Kanto se sono chiusi tutti e due). Finiti i premi di una regione passa nella stessa visita a quelli dell'altra. L'offerta di Kanto viene dopo quella di Johto, senza doverlo completare.
- Quest book: `QUEST_DEXNAV_KANTO` (20, "Kanto Census"), 39 sottomissioni, immagine finale il Pikachu. Nessuna migrazione (21 su 48).
- Punto esclamativo, FAQ e `CHANGELOG.md` per tutte e due.

**Verificato** (libmgba, `.srm` vero dell'utente, copia)
- Al ritira 25 premi di Johto (43/48), poi offre Kanto; Sì → missione aggiunta. 6 aree di Kanto erano già complete dal suo Pokédex.
- Con il Pokédex pieno: 5 + 33 premi in una visita (38 Tappi, 7 d'Oro compreso il finale), Pikachu al PC con la squadra piena; con un posto libero: specie 1487, Lv. 5, sei IV a 31, sprite da follower.
- Non Campione: nessuna offerta di Kanto. Punti blu/rosso/nessuno secondo lo stato. Libro con le due missioni, immagini e sottomissioni. Chiamata dopo un passo ("4 areas"). Randomizer senza MAP BASED: Al rifiuta.
- **`/code-review` medium sull'intero diff**, tre correzioni: la chiamata con due nomi lunghi usciva dal riquadro (limite 208 → 180 px: 192 utili meno "!" e freccia; "Cherrygrove City and Vermilion City", 184 px, ora è "2 areas"); dopo un premio finale Al passa all'altra regione; col randomizer senza MAP BASED il libro segna solo le aree ritirate. Riprovate in libmgba: un solo dialogo paga 30 premi di Johto, starter, 39 di Kanto e Pikachu.
- **Dopo le prove dell'utente sulla descrizione** (22/12): le missioni si chiamano **"Catch'em all in Johto!"** e **"Catch'em all in Kanto!"** (stanno nella riga con A e NEW). `Census_SelectKanto`: nello stesso dialogo, dopo il sì o il no a Johto o dopo i suoi premi, Al passa a Kanto. Premi finali confermati (il terzo starter, che sul salvataggio dell'utente è Chikorita; Pikachu). Provato in libmgba: no e no mostra le due offerte; sul suo `.srm` un dialogo dà i premi di Johto e poi offre Kanto.
- **Non provato**: cattura vera in lotta (la chiamata è stata innescata scrivendo `VAR_SQ_DEXNAV_CALL`); il ramo "borsa piena" e "PC pieno" di Kanto (codice condiviso con Johto).

### 7.3 Fase 3, com'è stata fatta (22/12): la missione K divisa in due

Chiesta dall'utente dopo la fase 2; non era nel §5.

- **Decisioni**: Cody = Johto (20 percorsi), Cara = Kanto (18), ognuno con i suoi premi, chiamate e numero; finali **Larvitar shiny** e **Dratini shiny** (Lv. 5) dopo l'ultimo percorso col suo Tappo d'Oro; nei dialoghi si citano. Tappo ogni **5** premi per Cody e ogni **3** per Cara (utente; 4 e 6 in tutto). Scelte della sessione: nomi "The Strongest in Johto" / "in Kanto".
- **Salvataggi**: nessuna migrazione; premi ritirati = stessi flag; accettazione di Cody = quella vecchia, Cara riparte da accettare. Chi aveva tutti i 38 premi riceve entrambi i Pokémon.
- **Verificato** (libmgba, `.srm` dell'utente): Cody ritira il 18° (Cody 18/20), Cara si offre; con tutti i percorsi battuti: 20/20 e 18/18, Tappi attesi, Larvitar e Dratini (shiny letto sul Larvitar, Lv. 5) al PC; chiamate di Cody e Cara, punti esclamativi, libro, i due numeri nel Pokégear.
- **`/code-review` medium**: Tappo d'Oro spostato nel premio finale (un salvataggio con tutta Johto già ritirata l'avrebbe perso; chi aveva tutti i 38 ne ha quindi uno in più), telefonata giusta con il Pokémon in attesa e a missione chiusa, dialoghi senza nome di specie (randomizer). Con premi di **Kanto** già ritirati con la missione unica i Tappi possono essere meno dei 4 + 6: quelli già pagati "ogni 5" sul totale non si ricalcolano, fino a 3 in meno (con tutti i 38 ritirati). Senza premi di Kanto ritirati non manca niente.
- **`/pr-review` sulla PR di chiusura**: numero di Al nel Pokégear anche accettando solo Kanto, telefonata di Al con finale in attesa o tutto chiuso, premi di Kanto raggiungibili anche se il finale di Johto non ha posto, Cody non rimanda da Cara a sfida di Kanto vinta. Misurato e **lasciato**: con randomizer MAP BASED e i due censimenti, la cattura di una specie nuova costa 20-40 fotogrammi (0-7 senza).
- **Non provato**: PC pieno; una lotta vera che faccia partire la chiamata; il testo delle chiamate manuali dal Pokégear.

#### Aree (`python3 tools/check_census_areas.py --table`)

| Regione | Area | Caramella | Id premio | Specie | Mappe |
| --- | --- | --- | --- | --- | --- |
| Johto | Route 26 | XL | 18 | 10 | `ROUTE26` |
| Johto | Route 27 | XL | 19 | 10 | `ROUTE27` |
| Johto | Route 29 | XS | 0 | 5 | `ROUTE29` |
| Johto | Route 30 | XS | 1 | 9 | `ROUTE30` |
| Johto | Route 31 | XS | 2 | 12 | `ROUTE31` |
| Johto | Route 32 | XS | 3 | 10 | `ROUTE32` |
| Johto | Route 33 | S | 4 | 5 | `ROUTE33` |
| Johto | Route 34 | S | 5 | 9 | `ROUTE34` |
| Johto | Route 35 | S | 6 | 8 | `ROUTE35` |
| Johto | Route 36 | S | 7 | 7 | `ROUTE36` |
| Johto | Route 37 | M | 8 | 10 | `ROUTE37` |
| Johto | Route 38 | M | 9 | 7 | `ROUTE38` |
| Johto | Route 39 | M | 10 | 8 | `ROUTE39` |
| Johto | Route 40 | M | 11 | 3 | `ROUTE40` |
| Johto | Route 41 | L | 12 | 3 | `ROUTE41` |
| Johto | Route 42 | L | 13 | 11 | `ROUTE42` |
| Johto | Route 43 | L | 14 | 9 | `ROUTE43` |
| Johto | Route 44 | L | 15 | 7 | `ROUTE44` |
| Johto | Route 45 | XL | 16 | 6 | `ROUTE45` |
| Johto | Route 46 | XL | 17 | 4 | `ROUTE46` |
| Johto | Route 47 | L | 20 | 10 | `ROUTE47` |
| Johto | Route 48 | L | 21 | 8 | `ROUTE48` |
| Johto | New Bark Town | M | 22 | 1 | `NEW_BARK_TOWN` |
| Johto | Cherrygrove City | M | 23 | 2 | `CHERRYGROVE_CITY` |
| Johto | Violet City | M | 24 | 2 | `VIOLET_CITY` |
| Johto | Ecruteak City | M | 25 | 2 | `ECRUTEAK_CITY` |
| Johto | Olivine City | M | 26 | 2 | `OLIVINE_CITY`, `OLIVINE_CITY_PORT_OUTSIDE` |
| Johto | Cianwood City | M | 27 | 2 | `CIANWOOD_CITY` |
| Johto | Blackthorn City | M | 28 | 1 | `BLACKTHORN_CITY` |
| Johto | Sprout Tower | XS | 29 | 2 | `SPROUT_TOWER_2F`, `SPROUT_TOWER_3F` |
| Johto | Ruins of Alph | XS | 30 | 4 | `RUINS_OF_ALPH_OUTSIDE`, `RUINS_OF_ALPH_B1F` |
| Johto | Union Cave | S | 31 | 13 | `UNION_CAVE_1F`, `UNION_CAVE_B1F`, `UNION_CAVE_B2F` |
| Johto | Slowpoke Well | S | 32 | 4 | `SLOWPOKE_WELL_B1F`, `SLOWPOKE_WELL_B2F` |
| Johto | Ilex Forest | S | 33 | 10 | `ILEX_FOREST` |
| Johto | National Park | S | 34 | 11 | `NATIONAL_PARK_NORMAL` |
| Johto | Burned Tower | S | 35 | 8 | `BURNED_TOWER_1F`, `BURNED_TOWER_B1F` |
| Johto | Dark Cave | M | 36 | 10 | `DARK_CAVE_SOUTH_SIDE`, `DARK_CAVE_NORTH_SIDE` |
| Johto | Lake of Rage | M | 37 | 2 | `LAKE_OF_RAGE` |
| Johto | Rocket Hideout | M | 38 | 3 | `ROCKET_HIDEOUT_B1F` |
| Johto | Mt. Mortar | L | 39 | 12 | `MT_MORTAR_1F_SOUTH`, `MT_MORTAR_1F_NORTH`, `MT_MORTAR_B1F`, `MT_MORTAR_2F` |
| Johto | Whirl Islands | L | 40 | 19 | `WHIRL_ISLANDS_1F`, `WHIRL_ISLANDS_B1F`, `WHIRL_ISLANDS_B1F_INNER`, `WHIRL_ISLANDS_B2F`, `WHIRL_ISLANDS_B3F`, `WHIRL_ISLANDS_DESCENT` |
| Johto | Cliff Cave | L | 41 | 11 | `CLIFF_EDGE_GATE`, `CLIFF_EDGE_CAVE` |
| Johto | Safari Zone | L | 42 | 59 | `SAFARI_ZONE_TOP_LEFT`, `SAFARI_ZONE_TOP_MID`, `SAFARI_ZONE_TOP_RIGHT`, `SAFARI_ZONE_LOW_LEFT`, `SAFARI_ZONE_LOW_MID`, `SAFARI_ZONE_LOW_RIGHT` |
| Johto | Ice Path | L | 43 | 6 | `ICE_PATH_1F`, `ICE_PATH_B1F`, `ICE_PATH_B2F`, `ICE_PATH_B3F`, `ICE_PATH_B4F` |
| Johto | Dragon's Den | L | 44 | 3 | `DRAGONS_DEN_CAVERN` |
| Johto | Tohjo Falls | L | 45 | 7 | `TOHJO_FALLS_CAVERN` |
| Johto | Tin Tower | XL | 46 | 11 | `TIN_TOWER_3F`, `TIN_TOWER_4F`, `TIN_TOWER_5F`, `TIN_TOWER_6F`, `TIN_TOWER_7F`, `TIN_TOWER_8F`, `TIN_TOWER_9F` |
| Johto | Victory Road | XL | 47 | 9 | `VICTORY_ROAD_KANTO_1F`, `VICTORY_ROAD_KANTO_B1F`, `VICTORY_ROAD_KANTO_B2F` |
| Kanto | Route 1 | XS | 48 | 9 | `ROUTE1` |
| Kanto | Route 2 | XS | 49 | 13 | `ROUTE2` |
| Kanto | Route 3 | XS | 50 | 10 | `ROUTE3` |
| Kanto | Route 4 | XS | 51 | 12 | `ROUTE4` |
| Kanto | Route 5 | XS | 52 | 9 | `ROUTE5` |
| Kanto | Route 6 | XS | 53 | 12 | `ROUTE6` |
| Kanto | Route 7 | XS | 54 | 11 | `ROUTE7` |
| Kanto | Route 8 | XS | 55 | 11 | `ROUTE8` |
| Kanto | Route 9 | S | 56 | 11 | `ROUTE9` |
| Kanto | Route 10 | S | 57 | 12 | `ROUTE10` |
| Kanto | Route 11 | S | 58 | 10 | `ROUTE11` |
| Kanto | Route 12 | S | 59 | 13 | `ROUTE12` |
| Kanto | Route 13 | S | 60 | 12 | `ROUTE13` |
| Kanto | Route 14 | S | 61 | 13 | `ROUTE14` |
| Kanto | Route 15 | S | 62 | 13 | `ROUTE15` |
| Kanto | Route 16 | S | 63 | 7 | `ROUTE16` |
| Kanto | Route 17 | M | 64 | 5 | `ROUTE17` |
| Kanto | Route 18 | M | 65 | 8 | `ROUTE18` |
| Kanto | Route 19 | M | 66 | 3 | `ROUTE19` |
| Kanto | Route 20 | M | 67 | 4 | `ROUTE20` |
| Kanto | Route 21 | M | 68 | 6 | `ROUTE21` |
| Kanto | Route 22 | M | 69 | 7 | `ROUTE22` |
| Kanto | Route 24 | M | 70 | 13 | `ROUTE24` |
| Kanto | Route 25 | M | 71 | 13 | `ROUTE25` |
| Kanto | Route 28 | L | 72 | 9 | `ROUTE28` |
| Kanto | Viridian City | L | 73 | 2 | `VIRIDIAN_CITY` |
| Kanto | Cerulean City | L | 74 | 2 | `CERULEAN_CITY` |
| Kanto | Vermilion City | L | 75 | 2 | `VERMILION_CITY`, `VERMILION_CITY_PORT_OUTSIDE` |
| Kanto | Celadon City | L | 76 | 2 | `CELADON_CITY` |
| Kanto | Fuchsia City | L | 77 | 1 | `FUCHSIA_CITY` |
| Kanto | Cinnabar Island | L | 78 | 12 | `CINNABAR_ISLAND` |
| Kanto | Viridian Forest | L | 79 | 10 | `VIRIDIAN_FOREST` |
| Kanto | Mt. Moon | XL | 80 | 7 | `MT_MOON_CAVE` |
| Kanto | Rock Tunnel | XL | 81 | 12 | `ROCK_TUNNEL_1F`, `ROCK_TUNNEL_B1F` |
| Kanto | Diglett's Cave | XL | 82 | 2 | `DIGLETTS_CAVE_TUNNEL` |
| Kanto | Seafoam Islands | XL | 83 | 8 | `SEAFOAM_ISLANDS_1F`, `SEAFOAM_ISLANDS_B1F` |
| Kanto | Safari Zone | XL | 84 | 28 | `FUCHSIA_CITY_SAFARI_ZONE_BEACH`, `FUCHSIA_CITY_SAFARI_ZONE_BRUSH`, `FUCHSIA_CITY_SAFARI_ZONE_CAVE`, `FUCHSIA_CITY_SAFARI_ZONE_MOUNTAIN` |
| Kanto | Cerulean Cave | XL | 85 | 19 | `CERULEAN_CAVE_1F`, `CERULEAN_CAVE_B1F`, `CERULEAN_CAVE_B2F` |
| Kanto | Mt. Silver | XL | 86 | 32 | `MT_SILVER_OUTSIDE`, `MT_SILVER_1F_WATERFALL_ROOM`, `MT_SILVER_1F_ITEM_ROOM`, `MT_SILVER_1F_MOLTRES_ROOM`, `MT_SILVER_MOUNTAIN_SIDE`, `MT_SILVER_2F`, `MT_SILVER_SNOW`, `MT_SILVER_3F` |
