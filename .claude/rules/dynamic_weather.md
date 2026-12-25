---
paths:
  - "src/dynamic_weather.c"
  - "include/dynamic_weather.h"
  - "test/dynamic_weather.c"
  - "src/field_weather_effect.c"
  - "src/field_weather.c"
  - "include/constants/weather.h"
---

# Meteo dinamico (piano `item-wheel-weather`, fasi 3-4)

Opzione DYNAMIC WEATHER (OVERWORLD, OFF prima): `extraOptions.dynamicWeather`,
`IsDynamicWeatherEnabled()`.

- **Un solo ingresso**: `SetSavedWeatherFromCurrMapHeader`, e solo se l'header dice
  `WEATHER_NONE`. Gira prima di `RunOnTransitionMapScript`: un `setweather` di
  mappa vince. Il tempo cambia **solo al cambio di mappa**; Continue tiene
  quello salvato.
- **`WEATHER_DYNAMIC` non è un meteo**: vale `WEATHER_COUNT`, quindi è fuori da ogni
  tabella. Lo traduce `TranslateWeatherNum`; mai in `SetNextWeather` né nel
  salvataggio. Da script: `setweather WEATHER_DYNAMIC` = clima della zona, o
  `WEATHER_NONE` a opzione spenta, senza clima o al chiuso.
- **Niente da salvare**: `GetDynamicWeatherAt(mapsec, id allenatore, giorno, ora)` è
  una funzione pura (la usano i test e la simulazione dei climi).
- **`gSaveBlock1Ptr->weather` ha il bit 7** (`SAVED_WEATHER_IS_DYNAMIC`) se il tempo l'ha
  scelto l'opzione: spegnerla lo toglie (`ClearSavedDynamicWeather`) senza toccare
  quello di una mappa o di uno script. Leggere **sempre** con `GetSavedWeather()`.
- **`gLocalTime.days` può essere molto negativo** (CLOCK TYPE cambiato a partita
  iniziata): la fascia del giorno viene solo dalle ore, mai da `giorni * 24`.
- **Fasce**: sei da 4 ore dalle 6. La 1 e la 2 (10-18) sono tutto il `TIME_DAY`:
  il sole forte esce solo lì, altrove diventa sereno. Due `STATIC_ASSERT` lo
  legano a `rtc.h`. 22-2 è una fascia sola: prima delle 6 conta il giorno prima.
- **Durata**: ogni fascia ha il 60% di tirare di nuovo, altrimenti vale il tiro della
  precedente, fino a 3 indietro. Il tiro non dipende dalla durata, quindi i pesi
  di un clima sono le percentuali vere (tranne il sole forte, vedi sopra).
- **Fronte**: le zone con lo stesso `front` leggono lo stesso tiro 0-99, su una scala
  dal secco al bagnato (`enum DynamicWeatherKind`). L'ordine dell'enum **è** la
  scala: due climi diversi dello stesso fronte restano coerenti.
- **Undici climi, undici fronti** (massimo 15 e 16: due nibble). Un fronte tiene
  zone vicine: fra due fronti i cieli non c'entrano niente. Fuori dalla tabella,
  apposta: isole evento, Alola, Sinjoh, Parco Lotta, Torre Latta, Trainer Hill.
- **Percorso 25 senza nebbia** (`CLIMATE_CAPE`): lì vuol dire *A Shadow in the Fog*.
  **Neve solo** in `CLIMATE_MOUNTAIN` e `CLIMATE_PEAK` (Percorsi 28 e 44, Ebanopoli,
  Monte Argento). Tutte e due le cose le controlla `make check`.
- **Mappe con meteo di storia**: `OlivineCity_MapScript_ClearWeather` serve anche porto,
  Fiorlisopoli e Percorso 41; Percorso 40 e Lago d'Ira in bassa marea hanno il loro.
  A storia finita dicono `WEATHER_DYNAMIC`. Percorso 41 con Lugia tornato e Lago
  d'Ira in alta marea restano in temporale; Percorso 17 sempre in pioggia (header).
- **VRAM degli sprite piena**: uno sprite creato senza il suo foglio mostra tessere di
  altri. Nuvole, nebbia e pioggia passano da `CreateWeatherSprite` (o dallo stesso
  controllo) e restano senza sprite; `rainSprites[i]` può essere `NULL`. La neve
  abbassa il suo obiettivo, o `Snow_InitAll` gira per sempre. Le nuvole hanno anche una
  palette loro (`PALTAG_WEATHER_2`): senza, si disegnano coi colori di un altro.
- **Ogni meteo imposta il blend delle ombre** (`Weather_SetBlendCoeffs(8,
  BASE_SHADOW_INTENSITY)` nel suo `InitVars`), o resta quello di prima: a
  `Drought_InitVars` mancava (ombre nere piene dopo un teletrasporto, sparite dopo la nebbia).
- **Un temporale ci mette ~10 s a finire** (`Thunderstorm_Finish`, come in Emerald): al
  cambio di mappa a piedi `GetCurrentWeather()` è ancora quello vecchio,
  `GetSavedWeather()` è già il nuovo.
- **Zone per mapsec** (`gClimateZones`), non per mappa: tetti, porti e Safari prendono
  quella della città. `IsMapTypeOutdoors` tiene fuori case e grotte.
- **Bitfield e `-mabi=apcs-gnu`**: senza `PACKED` una struct di due nibble occupa 4
  byte (`STATIC_ASSERT` nell'header).
- **Le nuvole di Emerald** stanno a coordinate fisse del Percorso 120 e sono un
  riflesso nell'acqua (priorità 3: su prato e strade si vedono a pezzi). A opzione
  accesa sono **ombre**: priorità 2, palette nera, blend delle ombre dei
  personaggi, e rientrano dall'altro lato (`sIsShadow`). A opzione spenta il
  percorso è quello di prima.
- `GetCurrentWeather()` entra in lotta (`battle_util.c`, pioggia, sole, neve) e nelle
  evoluzioni (`pokemon.c`, solo Sliggoo; Castform che segue cambia forma): voluto.
- **Nebbia e palette degli sprite** (#299): `UpdateSpritePaletteWithWeather(slot, TRUE)`
  la schiarisce verso il bianco: solo per effetti, **mai per Pokémon, persone o
  riflessi** (`FALSE`). Conta solo ciò che si carica **a nebbia già su**. `TIME_MORNING`
  è 0 e la notte è l'ultima: niente formule su `gTimeOfDay` (`GetFogSpriteCoeff`).
- Prove: `rom.clock(giorni, ore, minuti)` in `tools/smoke/rom.py` sposta l'orologio.
