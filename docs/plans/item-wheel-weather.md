# Piano: ruota degli strumenti e meteo dinamico (item-wheel-weather)

**Stato: chiuso il 24/12**, cinque fasi (§7.1-§7.5), in `master` con #295, uscito in
2.0.6.PLUS.20. Quello che non è mai stato provato è in fondo al §7.5.

Nasce dalla richiesta dell'utente del 24/12, dopo aver visto
[HnS Legends Redux](https://github.com/je19921/HnS-Legends-Redux). Quel repo (e
il padre `HuyMai0509/HnS-Legends`) contiene **solo README e immagini**: il
codice si prende dalle fonti del §3.1. Le due metà sono indipendenti: fasi 1-2
la ruota, 3-4 il meteo.

## 1. Cosa si fa

- **Ruota su SELECT**: fino a quattro strumenti registrati. Un tocco riusa
  l'ultimo; tenendo premuto si apre la ruota, si sceglie con la croce
  direzionale e si usa **rilasciando** SELECT; B annulla.
- **DYNAMIC WEATHER** (Opzioni): ogni zona di Johto e Kanto ha un clima e il
  tempo cambia con il giorno e la fascia oraria. Vale sulla mappa e in lotta,
  con gli effetti che il gioco ha già.

## 2. Decisioni prese

Dell'utente (24/12), definitive:

| # | Decisione |
| --- | --- |
| D1 | Un piano solo per le due feature. |
| D2 | La ruota **sostituisce** lo strumento su "SELECT tenuto" (`registeredItemHold`), con i comandi di Redux. |
| D3 | Meteo: solo effetti in overworld e in lotta. **Niente pozzanghere, brina, increspature o mucchi di neve.** |
| D4 | L'opzione è **spenta per tutti**, partite nuove comprese. |
| D5 | Meteo ammessi: sereno, nuvole, coperto, nebbia, pioggia, temporale; **sole forte raro e solo di giorno**; neve solo in montagna. Mai tempesta di sabbia o cenere. Le mappe di storia tengono il loro. |
| D6 | Crediti a chi l'ha fatto **per primo**, poi a chi l'ha portato avanti (§3.1). |
| D7 | (24/12) La ruota ha il look del pannello della cattura (palla in basso a sinistra, striscia di Start), coi temi chiaro, scuro e COLOR. |
| D8 | (24/12) Non si scrive agli autori (§3.1): bastano i crediti giusti. |
| D9 | (24/12) I pesi dei climi del §7.4 vanno bene così. |

Scelte tecniche proposte qui (l'utente può cambiarle):

| # | Proposta |
| --- | --- |
| T1 | Il tempo si ricalcola **al cambio di mappa** (anche a piedi, con la transizione normale), non mentre si sta fermi. Così non serve il flag di Kurrokin per sapere se comanda uno script. |
| T2 | I `map.json` **non si toccano**: il sistema entra solo dove l'header dice `WEATHER_NONE` e la zona è nella tabella dei climi. A opzione spenta il percorso è quello di oggi, e i sync da HnS non fanno conflitti. |
| T3 | Il meteo in lotta vale per selvatici **e** allenatori: è come funziona già il gioco. |

## 3. Fatti verificati

### 3.1 Fonti e crediti

| Cosa | Prima | Poi |
| --- | --- | --- |
| Ruota | **aarant** (Ariel A), branch [`key-item-wheel`](https://github.com/aarant/pokeemerald/tree/key-item-wheel) di `aarant/pokeemerald`, commit `5676593d` (25/04/2023), letto a `131b1b17` | nei commit: fix di **GruntLucas** (memoria), **Pokabbie**, **Jaizu**; **je19921** (Redux) per tieni-scegli-rilascia. Il disegno è ispirato ai giochi ORAS |
| Meteo | **jtebbe**, `WEATHER_DYNAMIC` di pokeemerald-expansion 1.16.0, [PR #9877](https://github.com/rh-hideout/pokeemerald-expansion/pull/9877) | **Kurrokin**, [Perfect Emerald](https://github.com/Kurrokin/Perfect-Emerald) (letto a `344987e6`): climi, fasce, persistenza, fronti; dichiara di partire dall'idea di expansion. **je19921** per l'adattamento a Johto e Kanto |

- "Prima" vuol dire il primo che abbiamo **trovato**. Che Redux abbia usato la
  ruota di aarant **non è dimostrato**: il suo README non cita nessuno.
- `aarant/pokeemerald` e `Perfect-Emerald` **non hanno un file di licenza**. Il
  credito non è un permesso: prima della release l'utente decide se scrivere
  agli autori (cancello della fase 5). Per il meteo si può partire dal codice
  di expansion e scrivere da noi climi e fasce, senza copiare Kurrokin.
- Cloni: `add_repo` in sola lettura, poi `git clone --depth 1`.

### 3.2 Ruota

- Tasti: `src/field_control_avatar.c:152-163`; tocco < 60 frame, tenuto = 60
  esatti (`sPlayerSelectHoldFrames`). Uso alle righe 310 e 313. La soglia va
  abbassata: un secondo per aprire un menu è troppo.
- `UseRegisteredKeyItemOnField` (`src/item_menu.c:2507`), registrazione
  `ItemMenu_Register` / `Task_LoadRegisterOptions` (da 2316), icona SELECT nella
  borsa (1250), bici Mach/Acro in `src/item.c:532-547`, partita nuova
  `src/new_game.c:288`.
- In aarant la direzione **usa subito** l'oggetto: `Task_KeyItemWheel`, stato 1
  (`src/item_menu.c` suo, da 2382) va riscritto per scegli-e-rilascia.
- Il suo disegno: riquadri = sprite (`key_item_box`), icone = quattro finestre
  BG0 con le palette 13-15 e un HBlank che ricarica la 13 a metà schermo.
  **Da noi si scontra con tre cose**: il pannello della palla usa BG0 tile 8-91
  e BG pal 13 (`catch_panel.md`: chiamare prima `CatchPanel_Hide`); le palette
  14-15 sono di testo e cornice e vanno ricaricate; `LoadSpritePalette` a
  palette finite **toglie il selvatico più vecchio, anche shiny**, quindi mai
  un'icona-sprite con la sua palette senza controllare che ce ne sia una libera.
- In grotta buia servono i gemelli `ST_OAM_OBJ_WINDOW` (aarant, stato 4).

### 3.3 Meteo

- Punto d'ingresso unico: `SetSavedWeatherFromCurrMapHeader`
  (`src/field_weather_effect.c:2529`), chiamato in `src/overworld.c:972` e
  `:1041` **prima** di `RunOnTransitionMapScript`: un `setweather` di mappa
  vince da solo. `ScrCmd_resetweather` passa dalla stessa funzione.
- La lotta legge già il meteo della mappa: `FIELD_EFFECT_OVERWORLD_WEATHER`
  (`src/battle_util.c:2997`) attiva pioggia, sole (`WEATHER_DROUGHT`) e neve
  (`B_OVERWORLD_SNOW`: neve di gen 9, non grandine). La nebbia non fa nulla
  (`B_OVERWORLD_FOG` è `GEN_3`). **Nessun codice di lotta da scrivere.**
- 125 mappe `_hns` di tipo città, paese, rotta o mare: **104 `WEATHER_NONE`**,
  21 con un meteo proprio (Olivinopoli, Rotte 17/40/41,
  Fiorlisopoli, Lago d'Ira, Monte Argento, foreste, Sinjoh, Alola), che restano.
- Fra le 104 ci sono mappe evento: entra **solo chi è nella tabella dei climi**.
- Olivinopoli e Rotta 40 (`VAR_OLIVINE_CITY_STATE` >= 5) e il Lago d'Ira in
  bassa marea fanno `setweather WEATHER_NONE` a storia finita: restano sempre
  sereni finché lo script non dice `WEATHER_DYNAMIC`, che a opzione spenta deve
  tradursi in `WEATHER_NONE`.
- Rotta 25: la missione *A Shadow in the Fog* (`data/scripts/fog_shadow.inc`)
  usa `WEATHER_FOG_HORIZONTAL` come segnale: **niente nebbia nel suo clima**.
- `GetCurrentWeather()` entra anche nelle evoluzioni (`src/pokemon.c:7006`):
  effetto voluto. Riguarda **solo Sliggoo** (pioggia o nebbia), visto in fase 5.
- `WEATHER_COUNT` è 24 ed è la misura delle tabelle di `field_weather.c` e del
  menu debug: un `WEATHER_DYNAMIC` nuovo è solo un valore da **tradurre**, mai
  salvato né passato a `SetNextWeather`.
- `gSaveBlock1Ptr->dailySeed` è di expansion più recente (noi 1.15.2): il seme si
  **deriva** da giorno (`gLocalTime.days`) e ID allenatore, come in Kurrokin.

## 4. Spazio misurato

Dal log della CI su `master` `44a30372` (24/12):

| | Usato | Libero |
| --- | --- | --- |
| ROM | 32 328 116 (96,35%) | 1 226 316 byte |
| EWRAM | 251 388 (95,90%) | 10 756 byte |

Codice, tabelle e una grafica piccola: il costo atteso è di pochi KB, **da
misurare a ogni fase**. Gli avvisi della CI sono al 98% (ROM) e 97% (EWRAM).

Salvataggio (`.claude/rules/save.md`):

- **Ruota**: due posti ci sono già (`registeredItem`, `registeredItemHold`: lo
  strumento su "tenuto" di chi gioca diventa il secondo posto, non si perde). Ne
  mancano due (4 byte) più l'indice dell'ultimo usato. Proposta: la coda di
  `trainerRematches`, 100 byte riservati contro `REMATCH_TABLE_ENTRIES` 90, cioè
  **10 byte da SB1 +0x1142** (0x10E8 + 90; qui c'era +0xA24, preso dai
  commenti di `global.h`, che sono gli offset di Emerald). `MAX_REMATCH_ENTRIES` scende a 90,
  campi nuovi al suo posto, `STATIC_ASSERT` sugli offset, passo
  `saveVersion < 20` che li azzera. Così i 4 byte liberi di SB3 restano.
- **Meteo**: un bit di `ExtraOptions.unused` (ne resta uno), già azzerato dal
  passo 15: niente migrazione. Zero = OFF = come oggi.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Ruota, dati e borsa**: campi e migrazione (§4), registrazione su quattro posti dalla borsa, icona in lista, bici, partita nuova; tocco di SELECT = ultimo usato. "Tenuto" non fa più nulla finché non c'è la fase 2 | Opus 5.5 | build e test core verdi; in emulatore un `.sav` a versione 19 con due strumenti registrati carica e li ritrova tutti e due, i posti nuovi a zero; salva e ricarica. **Serve il `.srm`** |
| 2 | **Ruota a schermo**: riquadri, icone e nome, tieni-scegli-rilascia, B, posti vuoti, strumento non più in borsa; tema scuro e COLOR | Opus 5.5 | screenshot chiaro e scuro, di giorno, di notte e in grotta buia; col pannello della palla acceso e con uno shiny in campo: dopo la chiusura pannello, testo e shiny ci sono ancora; niente ruota in sella, in lotta automatica o a Ball in volo se darebbe problemi |
| 3 | **Meteo, motore e opzione**: `WEATHER_DYNAMIC`, seme, fasce, persistenza, regola T2, voce DYNAMIC WEATHER (OFF prima; `gen_options_doc.py`), un clima di prova | Opus 5.5 | opzione OFF: stesso meteo di prima su tutte le mappe (confronto automatico, non a occhio); ON: stessa fascia = stesso tempo dopo salva e ricarica, fascia diversa = può cambiare; un `setweather` di mappa vince |
| 4 | **Meteo, climi di Johto e Kanto**: tabella zona -> clima con i pesi di D5, storia finita (§3.3), Rotta 25 | Sonnet 5.5 | simulazione fuori dal gioco di un anno: percentuale di ogni meteo per clima, sole forte raro e mai di notte, neve solo in montagna, mostrata all'utente; in emulatore uno screenshot per meteo e una lotta con pioggia, sole e neve; missione della nebbia ancora giocabile |
| 5 | **Documenti, revisione e chiusura**: CHANGELOG, FAQ, crediti di D6 nel README, regole nuove `item_wheel.md` e `dynamic_weather.md` con indice, `save.md`; `/code-review` medium; ROM consegnata | Opus 5.5 | CI verde, crediti completi, risposta dell'utente sul permesso degli autori (§3.1), ROM provata dall'utente; poi PR `plan/item-wheel-weather` -> `master` |

## 6. Scartato, e perché

- **Pozzanghere, brina, ghiaccio, increspature** (D3): scrivono metatile nei
  tileset, da gestire uno per uno. A Kurrokin l'arte delle pozzanghere ha
  rovinato 36 tileset prima della correzione (v3.0b, nella sua
  documentazione).
- **`WEATHER_DYNAMIC` di expansion così com'è**: estrae un tempo al giorno, a
  caso per ogni singola mappa e senza climi: due rotte vicine non c'entrano
  niente l'una con l'altra, e l'elenco di default ha sabbia e cenere.
- **Cambio in diretta da fermi** (T1): poco guadagno, e vuole un flag salvato e
  un controllo periodico contro script e scene.
- **Estrarre il codice dalla ROM di Redux**: inutile, le fonti sono pubbliche.
- **Megaevoluzioni**: fuori dal piano. Oggi **non ci stanno**: costavano
  1 574 944 byte (`.claude/rules/megas.md`) e ne sono liberi 1 226 316. Prima
  vanno misurati i versi dedicati (`P_MODIFIED_MEGA_CRIES`) e i dati del Parco
  Lotta, che Redux ha tolto.

## 7. Com'è andata

### 7.1 Fase 1, com'è stata fatta (24/12)

- **Dati** (`src/item.c`, da `GetRegisteredItemPtr`): quattro posti, **su, destra,
  giù, sinistra**. Su = `registeredItem` (ex "tocco"), destra =
  `registeredItemHold` (ex "tenuto", SB3), giù e sinistra =
  `registeredItemsMore`; `lastRegisteredSlot` è quello del tocco. Offset e passo
  `< 20`: `save.md`. Fuori da `item.c` si usano solo le funzioni, mai i campi.
- **Borsa** (`bag.md`): REGISTER mostra cosa c'è sulle quattro direzioni e
  aspetta una freccia (B annulla); una direzione occupata viene sostituita.
  DESELECT libera il posto. Badge `SEL` con la freccia, rosso per quello del tocco.
- **Tocco**: ultimo usato; se il suo posto è vuoto o l'oggetto non è più in borsa
  (il posto si libera), il primo che c'è. Registrare rende l'oggetto quello
  del tocco, come prima. SELECT tenuto 60 frame o più non fa nulla.
- La lista di Match Call era lunga `MAX_REMATCH_ENTRIES - 1`: a 90 sarebbe
  stata corta. Ora è contatti speciali + tabella (115).
- **Verificato** con libmgba (`tools/smoke/rom.py`) sul `.srm` dell'utente, che è a
  `saveVersion` **18** (non 19): la 19 l'ha scritta la ROM di `daf1b376`. In
  tutte e due i 10 byte sporcati a mano (checksum rifatto): caricati a zero,
  Good Rod (710) e GB Player (874) ancora ai loro posti, rivincite identiche,
  salva e ricarica con quattro posti pieni. Dalla borsa, coi tasti: tre
  registrazioni, B, sostituzione, DESELECT, tema chiaro e scuro. In campo:
  tocco, posto 1, oggetto non in borsa, nessuno, tenuto 100 frame.
- `make check` core 159 verdi (6 attesi rossi), `smoke.py --maps` verde (484 mappe).
- Spazio: ROM +1 760 byte (32 327 828, 96,34%), EWRAM invariata.

**Handoff per la fase 2 (Opus 5.5)**

- `field_control_avatar.c`: `heldSelectButton` **non c'è più**, resta
  `sPlayerSelectHoldFrames` con soglia 60 per il tocco. La ruota va aperta alla
  soglia (da abbassare) e il rilascio non deve contare come tocco.
- Alla scelta: `SetLastRegisteredItemSlot(slot)`, poi lo stesso codice d'uso di
  `UseRegisteredKeyItemOnField` (`item_menu.c`), da dividere in una funzione. Lì
  ci sono anche i controlli su Union Room, Piramide e Pike.
- Un oggetto non in borsa si vede solo con `CheckBagHasItem`: il posto resta
  scritto finché il tocco non ci passa.
- Sorgente di aarant: `git clone --depth 1 -b key-item-wheel
  https://github.com/aarant/pokeemerald` (proxy anonimo, niente da allegare). Il
  suo ordine dei posti è lo stesso. Fin qui il codice è nostro, scritto
  dopo aver letto il suo: da lui viene l'idea della direzione nella borsa.
- `src/item_use.c` riconosce l'uso dal campo con `data[3]` del task.
- Prova: serve il `.srm` (o `SetRegisteredItem` chiamata da `rom.py`).

### 7.2 Fase 2, com'è stata fatta (24/12)

- **`src/item_wheel.c`**, trappole in `.claude/rules/item_wheel.md`. Quattro
  palle a croce attorno al giocatore, anello acceso su quella scelta, nome sulla
  linguetta: stessa palette del pannello della cattura (D7).
- **Diverso da aarant**: nessuno sprite e nessun HBlank. Quattro icone in due
  palette BG, fondendo i colori più vicini (provato prima fuori dal gioco sulle
  coppie peggiori: differenza quasi invisibile). Codice e disegni nostri; da lui
  l'idea, da Redux il gesto (il suo README: "Hold Select to open the wheel,
  choose with the D-pad and let go to use it").
- **Scelte**: soglia 20 frame; si apre senza niente di scelto ("Choose an item"),
  così aprire per guardare e lasciare non usa nulla.
- **Verificato** con libmgba sul `.srm` dell'utente (v2.0.6.PLUS.19):
  - 8 combinazioni (4 COLOR x chiaro/scuro) x giorno, notte, grotta buia; dopo B
    cambia solo la palette BG 13 (confronto dei 1024 byte), controlli liberi;
  - tocco a 5, 15 e 19 frame, ruota da 20; B con SELECT ancora giù non riapre;
    posto vuoto e strumento non in borsa non si scelgono; niente registrato =
    messaggio; ricerca DexNav = niente;
  - aperta da 24 punti diversi di un passo, in bici, in sella;
  - pannello acceso, due shiny in campo, foglietto dell'Esp.: tutti ancora lì
    dopo; Ball a terra: aspetta e riprende;
  - i 32 strumenti chiave usabili dal campo, usati dalla ruota: tutti tornano al campo.
- `make check` core 159 verdi (6 attesi rossi), `smoke.py --maps` verde (484 mappe).
- Spazio: ROM +4 704 byte (32 332 532, 96,36%), EWRAM +4 byte.
- **In Surf** (Rotta 41, dopo la consegna): si apre da 24 punti di un passo, chiusa
  si nuota ancora, solo la palette 13 cambia, il pannello torna. Dalla ruota: Good
  Rod pesca, GB Player suona, bici e Ride Capsule danno il messaggio di Elm.
- **Dalla `/pr-review`**, due difetti corretti e riprovati (falliscono sulla ROM di
  prima): rilasciare SELECT a metà passo oltre i 20 frame usava l'ultimo strumento;
  aprire la ruota annullava la lotta automatica (ora non si apre, come Start).
- **Non provato**: palette OBJ tutte piene (la ruota non ne usa nessuna); hardware vero.

**Handoff per la fase 3 (Opus 5.5)**

- La ruota è finita: il meteo non la tocca. Le palette BG 13-15 non prendono la
  tinta del meteo (`sBasePaletteColorMapTypes`).
- Punto d'ingresso, trappole e bit del salvataggio: §3.3 e §4.
- Il `.srm` dell'utente al primo passo fa partire la telefonata della mamma: nelle
  prove, B finché i controlli non tornano (`wait_field(key="B")`).
- L'ora in `tools/smoke/driver.c` è fissa alle 12: per le fasce orarie va resa un
  argomento (in fase 2 lo faceva una copia usa-e-getta).
- Per la fase 5: `item_wheel.md` c'è già, mancano crediti nel README, FAQ della
  ruota e uno screenshot.

### 7.3 Fase 3, com'è stata fatta (24/12)

- **`src/dynamic_weather.c`**, trappole in `.claude/rules/dynamic_weather.md`. Codice
  nostro: da expansion l'idea del valore "lascia fare al gioco", da Kurrokin climi e
  durata; nessuna riga copiata (i loro repo non sono stati aperti in questa fase).
- **Scelte**: sei fasce da 4 ore dalle 6 (le quattro del gioco vanno da 1 a 11 ore,
  inutili per chi gioca la sera); 60% di cambio a ogni fascia, durata massima 4 fasce;
  **fronti**: zone vicine leggono lo stesso tiro su una scala dal secco al bagnato.
- Clima di prova `CLIMATE_TEMPERATE` da Borgo Foglianova a Violapoli (6 mapsec:
  Percorsi 29, 30, 31 e tre città), fronte `JOHTO_EAST`.
- **Nuvole ridisegnate** (non previsto): quelle di Emerald stanno a coordinate fisse
  del Percorso 120 e sono riflessi nell'acqua. A opzione accesa sono ombre che
  scorrono sul terreno; a opzione spenta il percorso è quello di prima.
- `tools/smoke`: comando `clock` nel driver, `Rom.clock(giorni, ore, minuti)`.
- **Verificato** con libmgba, partita nuova, contro la ROM di `7fc12fd5`:
  - OFF: meteo salvato, corrente e prossimo uguali su tutte le 560 mappe `_hns`
    (alle 12, e alle 21 di un altro giorno). La Pike Room non si carica con un teletrasporto nemmeno nella ROM di prima;
  - ON: cambiano solo le 6 mappe del clima di prova. I 7 tempi visti sul
    Percorso 29, col tempo previsto; Mart e Percorso 32 senza meteo;
  - pioggia, menu Salva, reset, Continue: ancora pioggia, e ancora dopo un cambio
    di mappa più tardi nella fascia; fermi oltre la fascia non cambia, al cambio di mappa sì;
  - `setweather` vince: Percorso 25 messo nel clima di prova in una copia della ROM,
    temporale previsto, con *A Shadow in the Fog* c'è la nebbia. `setweather
    WEATHER_DYNAMIC` da script: sereno a OFF, il tempo della zona a ON;
  - a piedi Violapoli-Percorso 32 e ritorno con pioggia, sole, nebbia, nuvole;
  - selvatico: pioggia con pioggia e temporale, sole col sole forte, niente con gli altri;
  - voce del menu coi tasti: OFF di partenza, si salva, gli altri bit non cambiano;
  - nuvole, nebbia e pioggia entrano in VRAM sulle 104 mappe senza meteo.
- `make check` core 163 verdi (4 nuovi, 6 attesi rossi), `smoke.py --maps` verde (484 mappe).
- Spazio: ROM +1 216 byte (32 333 748, 96,36%), EWRAM invariata (251 392).
- **CLOCK TYPE finto** (provato dopo la consegna): 1 minuto vero = 24 di gioco, quindi
  una fascia dura 10 minuti di gioco acceso. 72 fasce su 72 col tempo previsto;
  Salva e Continue tengono ora e pioggia, anche spostando l'orologio della cartuccia.
- **Dalla `/pr-review`**, due difetti corretti e riprovati (falliscono sulla ROM di
  prima): spegnere l'opzione lasciava il tempo già scelto fino al cambio di mappa,
  anche dopo Continue; passando all'orologio finto in una partita iniziata su
  quello vero i giorni sono negativi (-9599) e il sole forte usciva di notte.
- **Neve**: Monte Argento (`MtSilver_Snow` e le due cime) nevica già di suo, dall'header,
  e resta così con l'opzione accesa. `MtSilver_Outside`, `MtSilver_MountainSide` e
  il Percorso 28 hanno `WEATHER_NONE`: sono sereni finché la fase 4 non dà un clima.
- **Non provato**: la neve estratta da un clima (nessuno ce l'ha), hardware vero.

**Handoff per la fase 4 (Sonnet 5.5)**

- Si tocca quasi solo `gClimateWeights` e `gClimateZones` (più gli enum `Climate` e
  `WeatherFront`, massimo 16 l'uno). Ogni riga somma a 100: lo controlla `make check`.
- Il clima si dà alla **mapsec**: tutte le sue mappe all'aperto con header
  `WEATHER_NONE` lo prendono. Da tenere fuori le zone evento (Alola, Isola
  Suprema, Parco Lotta, Torre Latta...). La neve solo in montagna (D5) è una riga dei pesi.
- Il sole forte fuori dalle 10-18 diventa sereno: la sua percentuale vera su 24
  ore è un terzo del peso.
- `MAPSEC_ROUTE_25`: niente nebbia nel suo clima (§3.3), quindi un clima a parte.
- Olivinopoli, Percorso 40: `setweather WEATHER_NONE` di fine storia ->
  `WEATHER_DYNAMIC`, e la zona nella tabella. **Lago d'Ira in bassa marea**: header
  `WEATHER_NONE`, basta la tabella; `LakeOfRage_hns` ha lo script.
- Simulazione di un anno: `rom.call("GetDynamicWeatherAt", mapsec, seme, giorno,
  ora)` (migliaia di chiamate al secondo) o un test come `test/dynamic_weather.c`.
- Trovare un tempo preciso: si cerca il giorno con quella funzione (`localTimeOffset`
  sposta i giorni: il giorno del gioco è in `gLocalTime`) e si usa `rom.clock`.
- Per la fase 5: `dynamic_weather.md` c'è già. Mancano README, AT_A_GLANCE e FAQ
  (evoluzioni con la pioggia comprese); nel CHANGELOG va tolto "For now".

### 7.4 Fase 4, com'è stata fatta (24/12)

- **73 zone, 11 climi, 11 fronti** in `gClimateZones` e `gClimateWeights`
  (`src/dynamic_weather.c`); trappole in `.claude/rules/dynamic_weather.md`. I climi sono
  scelte nostre, l'utente può cambiarli.
- **Storia finita**: tre `setweather WEATHER_NONE` diventati `WEATHER_DYNAMIC`
  (Olivinopoli, Percorso 40, Lago d'Ira in bassa marea). Quello di Olivinopoli serve
  anche porto, **Fiorlisopoli** e Percorso 41, che il §3.3 non diceva.
- **Un anno simulato** con `GetDynamicWeatherAt` della ROM (365 giorni, 6 fasce, tutte le
  zone, un solo seme):

| Clima | Dove | Sole forte | Sereno | Nuvole | Coperto | Nebbia | Pioggia | Temporale | Neve |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| MILD | Pallet, Viridian, Saffron, Celadon, Percorsi 1, 6-8, 16, 22 | 2,4% | 58,3% | 15,0% | 8,0% | 2,1% | 10,7% | 3,6% | |
| TEMPERATE | Violet, Goldenrod, Parco Nazionale, Pewter, Cerulean, Safari, Percorsi 5, 24, 29-32, 34, 35, 39 | 1,3% | 48,1% | 14,1% | 10,4% | 3,5% | 16,1% | 6,4% | |
| COAST | New Bark, Cherrygrove, Olivine, Cianwood, Vermilion, Fuchsia, Cinnabar, Percorsi 11-15, 18, 26, 27, 40, 47, 48 | 1,5% | 45,0% | 17,2% | 10,4% | 5,4% | 14,6% | 5,9% | |
| SEA | Percorsi 19-21, 41 | 1,7% | 38,6% | 17,9% | 12,1% | 3,9% | 15,5% | 10,3% | |
| CAPE | Percorso 25 | 1,7% | 48,4% | 19,6% | 9,3% | 0 | 14,5% | 6,5% | |
| WOODS | Ecruteak, Percorsi 2, 36-38 | 0,6% | 40,5% | 13,2% | 11,7% | 7,8% | 20,7% | 5,4% | |
| WET | Azalea, Percorso 33 | 0,7% | 32,1% | 13,3% | 15,1% | 7,5% | 22,4% | 8,9% | |
| MISTY | Lavender, Rovine d'Alfa | 0,8% | 34,4% | 11,4% | 17,5% | 19,7% | 11,8% | 4,3% | |
| HIGHLAND | Mahogany, Lago d'Ira, Mt. Moon, Indigo, Percorsi 3, 4, 9, 10, 42, 43, 45, 46 | 1,2% | 46,1% | 16,6% | 11,6% | 7,3% | 11,5% | 5,8% | |
| MOUNTAIN | Blackthorn, Percorsi 28, 44 | 0,8% | 41,2% | 13,7% | 12,6% | 8,2% | 9,4% | 2,7% | 11,4% |
| PEAK | Monte Argento, ai piedi | 0,3% | 29,1% | 12,2% | 13,1% | 8,7% | 4,0% | 0 | 32,7% |

  Sole forte solo nelle fasce 10-14 e 14-18. Sul Percorso 29 un tempo dura in media 7,5 ore.
- **Verificato** con libmgba, partita nuova, contro la ROM di `f0e77177`:
  - 125 mappe all'aperto, in tre stati della storia (in corso, finita, Lugia
    tornato): a OFF meteo uguale a prima su tutte; a ON 93, 98 e 97 seguono il
    clima col tempo previsto, le altre tengono il loro;
  - foto di tutti gli otto tempi, neve anche di notte; con la storia finita, a OFF
    Olivinopoli, porto, Percorsi 40 e 41, Fiorlisopoli e Lago in bassa marea sono sereni;
  - lotta selvatica: pioggia (anche col temporale), sole e neve col loro messaggio;
    niente con nebbia e sereno;
  - *A Shadow in the Fog* dalla casa di Bill con temporale previsto: nebbia al capo,
    Dragonite catturato, missione completata, poi di nuovo temporale;
  - a piedi da Mogania (temporale) al Percorso 44 (neve) e ritorno.
- `make check` core 164 verdi (1 nuovo, 6 attesi rossi), `smoke.py --maps` verde (484 mappe).
- **Dalla `/pr-review`**, un difetto corretto: con la memoria degli sprite piena
  (Safari, tanti selvatici in campo) nuvole, nebbia e pioggia disegnavano tessere a caso
  e `Snow_InitAll` non finiva più (gioco bloccato). Riprodotto occupando tutte le
  tile con `AllocSpriteTiles`; ora il tempo resta senza i suoi sprite. In gioco il
  tratto libero più corto visto è di 92 tile (Percorso 18), alla nebbia ne servono 64.
- Spazio: ROM +208 byte (32 333 956, 96,36%), EWRAM invariata.
- **Non provato**: lotta con un allenatore sotto il meteo nuovo (stesso codice dei
  selvatici), hardware vero.

**Handoff per la fase 5 (Opus 5.5)**

- Le due regole (e l'indice di `CLAUDE.md`), `save.md` e CHANGELOG sono a posto. I crediti di D6 sono nel README.
  **Mancano**: quelli nei titoli di coda del gioco (pagine Plus), AT_A_GLANCE, FAQ (ruota; evoluzioni con la pioggia; perché il Percorso 17 e
  il Lago in alta marea non cambiano), uno screenshot per feature.
- Permesso degli autori e pesi: già decisi (D8, D9), niente da chiedere.
- Cambiare un peso è una riga di `gClimateWeights` (somma 100).

### 7.5 Fase 5, com'è stata fatta (24/12)

- **Documenti**: FAQ con due capitoli nuovi (*Item wheel*, *Dynamic weather*: quando
  cambia, tabella dei climi dal §7.4, lotta, posti che tengono il loro), README (voci,
  opzione, tre screenshot), AT_A_GLANCE, INDEX, CHANGELOG. Le due regole c'erano già.
- **Crediti di D6**: nel README c'erano; ora anche nei titoli di coda (`PAGE_PLUS_WHEEL`,
  `PAGE_PLUS_WEATHER`) e in AT_A_GLANCE. GruntLucas, Pokabbie e Jaizu ricontrollati sui
  commit di aarant (`5676593d`, `488df883`; di Jaizu `acf87f6d` e `fb37a8ea`).
- **Correzione al handoff della fase 4**: "evoluzioni con la pioggia" è quasi niente.
  L'unica che guarda il meteo è quella di Sliggoo, che tra i selvatici non c'è.
- **`/code-review` medium sull'intero diff**, tre difetti, tutti riprodotti sulla ROM di
  prima e corretti:
  - SELECT premuto mentre la Mach Bike accelera e lasciato a velocità massima usava
    lo strumento secondi dopo, frenando (6 combinazioni di tempi su 12; ora nessuna);
  - sole forte: ombre nere piene dopo un teletrasporto (`BLDALPHA` 0x0010), sparite
    dopo nuvole o nebbia (0x1000). Ora 0x0C08, come col sereno;
  - nuvole senza una palette OBJ libera: disegnate con quella di un altro. Ora niente nuvole.
- **Verificato** con libmgba, partita nuova: i tre casi sopra con le due ROM; titoli di coda
  dall'inizio alla fine, con le due pagine lette in foto; ruota, pioggia ad Azalina, neve a Ebanopoli.
- `make check` core 164 verdi (6 attesi rossi), `smoke.py --maps` verde (484 mappe).
- Spazio: ROM 32 334 276 byte (96,36%, +320 sulla fase 4), EWRAM invariata (251 392).
- **Non provato**: hardware vero; il rilascio di SELECT su ghiaccio e corrente (stessa
  condizione della bici); lotta con un allenatore sotto il meteo nuovo.

**Per la chiusura**: PR `plan/item-wheel-weather` -> `master` con merge commit, dopo la CI
verde e la ROM provata dall'utente. Se `test-suite` entra prima in `master`, va unito qui.

**Dopo il merge di `test-suite` in `master` (24/12, sera).** Unito `master` nel
branch del piano (conflitto solo in `docs/plans/README.md`) e aggiunti i test
che ora sono obbligatori: `test/item_wheel.c`, `test/dynamic_weather.c`,
`test/save.c` (passo 20). Ognuna delle 16 righe di gioco provate, tolta da
sola, fa cadere il suo test. SELECT lasciato sul ghiaccio, mai provato in
emulatore, ha adesso il suo test. Fuori dal runner: disegno della ruota e dei
meteo, script delle mappe, lotta sotto il meteo.

**Provato in emulatore dopo l'unione** (partita nuova, ROM di `504d59d3`):
- lotta con un allenatore (Allen, Percorso 44) con ognuno degli otto tempi: pioggia,
  temporale, sole forte e neve entrano in lotta, gli altri quattro no; vinta la lotta
  il tempo in campo è lo stesso, persa ci si sveglia al chiuso, senza meteo;
- SELECT toccato mentre si scivola a Via Gelata 1F, in 7 punti della scivolata: ignorato.
  Da fermo sulla stessa casella lo strumento si apre.

**Resta non provato**: hardware vero; SELECT lasciato su una corrente d'acqua (stesso
controllo del ghiaccio, `MetatileBehavior_IsForcedMovementTile`).
