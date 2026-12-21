# Piano: censimento DexNav esteso (Johto completo e Kanto dopo il Campione)

**Stato (21/12): da iniziare.** Nessuna fase fatta. Branch: `plan/dexnav-census` (da creare dalla prima `/next-phase` se manca, CLAUDE.md §10). Chiude #223.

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
| D5 | **Salvataggi vecchi**: i premi già ritirati dei 18 percorsi restano ritirati. Le aree nuove arrivano da finire. Chi ha già chiuso Johto (`FLAG_SQ_CENSUS_DONE`) può ritirare i premi delle aree nuove, ma **non riceve di nuovo** il premio finale. *(Ricavata da #223, criteri di accettazione: da confermare con l'utente all'inizio della fase 1.)* |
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
