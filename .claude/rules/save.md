---
paths:
  - "src/save.c"
  - "include/save.h"
  - "include/global.h"
  - "src/new_game.c"
  - "src/oak_speech_hns.c"
  - "src/option_menu*.c"
  - "include/option_menu.h"
---

# Salvataggi: layout, polarità, migrazioni

Cronaca di ogni `SAVE_VERSION`: `docs/claude/save-history.md`.

## Mappa dei blocchi (`SAVE_VERSION 21`)

| Dove | Cosa | Versione |
| --- | --- | --- |
| SB3, `struct ChallengeSettings` | **32 byte fissi** (`ChallengeSettingsLayoutPinned` in `save.c`); campi solo in fondo | — |
| SB3 +56 | `struct SoundAndFieldOptions` (1 byte di bitfield; `sizeof` è 4 per `-mabi=apcs-gnu`) | 8 |
| SB3 +60 | `struct QuestLogSaveData`, 32 byte dalla v13 (`seenHigh` a +24 della struct) | 12, 13 |
| SB3 +92 | `stripMenuOrder[4]` (un nibble per posto, id icona + 1) | 14 |
| SB3 +96 | `struct ExtraOptions`: `arceusFormulas` bit 0, `fastWeather` bit 1 (FAST WEATHER), `normalSizePartyAlphas` bit 2, `uiTheme` bit 3-4 (COLOR, `ui-theme`), `fastTransition` bit 5 (FAST TRANSITION), `dynamicWeather` bit 6 (DYNAMIC WEATHER) + **1 bit libero già azzerato** (`sizeof` 4) | 15 |
| SB3 +100 | `unownLettersCaught` (u32, un bit per lettera, A = bit 0; `side_quests.c`) | 16 |
| SB3 +104 | `struct PokeRide` (6 byte, `sizeof` 8): cavalcatura e volo, riscritta a ogni frame in sella (`pokeride.c`); zero = a piedi | 18 |
| SB3 | 112 byte su `SAVE_BLOCK_3_CHUNK_SIZE` 116: **4 liberi** (un `u32`) | |
| SB1 +0x1142 | ruota di SELECT, nei 10 byte di scorta di `trainerRematches`: `registeredItemsMore[2]`, `lastRegisteredSlot`, `unusedRematchTail[5]` (**5 liberi già azzerati**). I primi due posti sono `registeredItem` (SB1) e `registeredItemHold` (SB3 +48) | 20 |
| borsa | la GS Ball passa agli strumenti base (`MoveBagItemFromOldPocket`, non `AddBagItem`: in Piramide scrive nell'altra borsa) | 21 |
| SB2 +0x28 | `pokedex.tclonerTrainerFlags`, 83 byte (dal vecchio `filler` del Pokédex) | 9, 10 |
| SB2 +0x7B | `pokedex.censusPrizes`, 9 byte (premi del censimento, id 18-86; 3 bit liberi) | 19 |
| SB2 +0x84 | `pokedex.questLogMore`, 12 byte: libro oltre 48 id e 16 slot (`quest_book.md`). **Il `filler` è finito** | 19 |
| flag | `FLAG_REDS_PATH_BATTLE` (ex `EXTENDED_86`), `INTRO_SEEN` e `PRIZE_*` (ex `87..95`); liberi `96..99` ma **non dimostrabilmente a zero** | 10, 11 |
| engine flag | `FLAG_FAST_HMS` (`ENGINE_FLAGS_START + 13`); liberi da `+14` | 8 |
| var / flag | missioni secondarie: `VAR_SQ_*` (0x40D8-0x40DA, 0x40DE-0x40E4) e `SIDE_QUEST_FLAGS_START` 0x498-0x4A7, azzerati dal passo 16 (`SideQuests_ClearVarsAndFlags`) | 16 |
| var / flag | missione K: flag **0x4A7-0x4FF** e `VAR_SQ_ACE_CALL` (0x40CA) azzerati dal passo 17 (`SideQuests_ClearAceTrainerState`); usati 0x4A7-0x4CE, **0x4CF (`FLAG_POKERIDE_CAPSULE_GIVEN`)** e **0x4D0-0x4D3 Rocket infiltrati** (`ROCKET_INFILTRATOR_FLAGS_START`); 0x4D4-0x4D5 `HYPER`, 0x4D6-0x4D7 censimento di Kanto, 0x4D8-0x4DC Cara, finali di K, censimenti chiusi; 0x4DD-0x4ED Superquattro (`elite_four_quests.md`); 0x4EE-0x4F1 storie di HnS nel libro (`quest_stories.md`); 0x4F2-0x4F3 giri di Cannella; 0x4F4 `FLICKERING_CAUGHT`; 0x4F5-0x4F6 Tauros; 0x4F7 TcloneR alla Silph; 0x4F8 Marowak; 0x4F9-0x4FC Hot Tracks; **0x4FD-0x4FE liberi e già a zero** (0x4FF no: lo accende Try Battle del debug) | 17 |
| var | missione N: `VAR_SQ_ALPHA_HUNT` (0x40B4, ex `VAR_SS_TIDAL_STATE`, mai scritta da Hasep) | — |
| var | `VAR_SQ_OWN_STATES` (0x40FF): slot propri 22-25 del libro, un nibble l'uno, **tutti usati**. **Var libere finite** (posto nuovo: in coda a SB1, sotto): i `VAR_UNUSED_*` di `vars.h` in HnS sono usati (TcloneR, DexNav, seme del randomizer): leggi `vars_hns.h` | — |

`soundAndFieldOptions`: `fastHms` 1 bit, `battleMusicTheme` 3 (0 = regionale),
`noNightCenterMusic` 1 (**invertito**), `levelScaling` 1, più due bit ignorati
(`unusedOverworldMonsBit`, `unusedLevelScalingBit`) che nei salvataggi di build
passate possono valere 1: **il byte è pieno** finché una migrazione non li
azzera. Una nuova opzione: il bit di `ExtraOptions.unused` (sotto).

## Posto in coda ai blocchi

Misurato il 30/12 (`nm -S` meno i 128 byte di ASLR): **SB1 112 byte liberi** (0x3D90 su 4 x 3968),
SB2 76, scatole 1568. Un campo in fondo legge zero nei salvataggi vecchi: `HandleWriteSector`
azzera il settore prima di scriverlo e la somma di zeri non cambia il checksum. **Letto nel codice,
non ancora provato con un `.sav`.** SB1 si azzera da solo in una partita nuova, SB2 no.

## Bit liberi

`ChallengeSettings` **non ha più bit liberi**: l'ultimo (byte 31, bit 7, ex
`unusedTrainerCatchBit`) è `noOverworldCatch` dalla versione 15; il passo
`< 15` lo azzera (oltre al `< 9`). Nel `.sav` dell'utente valeva 1: TRAINER
CATCH acceso, perché quel file è a **`saveVersion` 8** (scritto da PLUS.2-5).
**Leggi la versione del `.sav` prima di dedurre
da un bit**: u16 a SB1 +0, magic a SB1 +0x10E0. La prossima opzione va nell'**ultimo bit di
`ExtraOptions.unused`** (azzerato dal passo 15: si usa senza passo nuovo).
I 7 bit alti di `autoRun` non sono mai stati azzerati da una migrazione.
Un bit già usato nei salvataggi vecchi può valere 1 (per questo `< 7` azzerò il bit di
DEXNAV SOULGOLD, oggi `noOverworldCatch`); stessa cautela per `FLAG_FORCE_SHINY` (ex `FLAG_UNUSED_3`).
**Fondere due opzioni è anche il modo di recuperare bit.**

## Polarità

Un salvataggio scritto prima dell'opzione legge **zero**: zero deve essere il
comportamento di prima, anche se il nome viene brutto. **L'etichetta del valore
zero viene prima nella lista di scelte** (`sChoices_OnOff` = ON per primo,
`sChoices_OffOn` = OFF per primo). `skipNicknamePrompt` è invertito per questo;
`noWildEncounters` 0 = incontri attivi. Vale anche quando il default è ON:
`ENHANCED DEXNAV` è `basicDexNav` (1 = DexNav base), e `OVERWORLD CATCH` è
`noOverworldCatch`, tutti e due messi a `FALSE` in `new_game.c`.
`fastIntro` (FAST INTRO) è al contrario del nome: **0 = ON = salta** lo
scorrimento (`sChoices_OnOff`), 1 = OFF, default di una partita nuova. Chi lo
legge passa da `IsBattleIntroSlideSkipped()` (`battle_intro.c`) o dalla stessa
espressione (`battle_main.c`, `battle_controllers.c`): una lettura senza `!`
inverte l'opzione. Restano fuori solo le lotte in link (#216).

**A schermo** ogni riga ON/OFF mostra ON a sinistra (#159): `GetDisplayedChoices`
(in `option_menu.c` e in `challenge_menu.c`) disegna le righe `sChoices_OffOn`
scambiate. Il valore salvato, le descrizioni (indicizzate per valore) e i blocchi
del PC (confrontano valori) non cambiano; `gen_options_doc.py` fa lo stesso scambio.

## Un campo nuovo: le quattro cose

1. In **fondo** alla struct (niente si sposta).
2. Un `STATIC_ASSERT` sul suo offset in `save.c`.
3. **Un passo `saveVersion < N` in `LoadGameSave()`** (+ `SAVE_VERSION` in
   `include/save.h`): in un salvataggio vecchio quei byte sono spazzatura del
   buffer di settore. `candyJarExp` è in XOR con `encryptionKey`: uno zero
   pulito letto restituisce la **chiave stessa**, un saldo a nove cifre. La
   migrazione è anche il posto per **regalare un oggetto nuovo a chi è oltre il
   punto in cui lo si riceve** (Candy Jar: passo `< 6`).
4. Se è un'opzione scelta dal titolo: aggiungerla in `oak_speech_hns.c`
   (azzera `challengeSettings` e ricopia a mano i campi **del menu Opzioni**;
   quelli del menu Sfide ripartono dal default) **e** in `NewGameInitData`, che
   chiama `ClearSav3()` e restituisce a mano solo `challengeSettings`,
   `soundAndFieldOptions` ed `extraOptions`. Altrimenti la scelta sparisce in
   silenzio. Un campo che non è un'opzione (quest book, ordine della striscia)
   resta azzerato da `ClearSav3()`, ed è giusto così.

## Trappole

- **Gli offset nei commenti di `SaveBlock1` (`global.h`) sono di Emerald**: `trainerRematches` è a 0x10E8, non a 0x9CA. Si misurano compilando un `offsetof`.
- **`NewGameInitData` non chiama `ClearSav2()`**: azzera SB1 e SB3, di SB2 solo
  i campi azzerati a mano (Pokédex, frontier…). `ClearSav2` gira solo da
  `Sav2_ClearSetDefault` (salvataggio vuoto o corrotto). Un campo di gioco in
  SB2 si azzera a mano: TcloneR, `censusPrizes` e `questLogMore` li azzera `ResetPokedex()`.
- Il flag `FLAG_FAST_HMS` è lo specchio a runtime di `fastHms` (lo scrivono
  `Task_Save` e `NewGameInitData`); il campo serve a farlo sopravvivere a
  `ClearSav1()`.
- Alzare `TCLONER_TRAINER_FLAGS_BYTES` o le capienze `QUEST_SAVE_MAX_*` allarga
  la struct: serve un passo nuovo. Il passo 10 azzerò solo il byte 82.
- **Provare una migrazione**: porta a mano un `.sav` alla versione N-1 con i
  byte sporchi e ricalcola il checksum del settore (somma di u32 sui soli `size`
  byte di dati, `(s >> 16) + s` a 16 bit, a `0xFF6`; slot attivo = `counter`
  a `0xFFC` più alto), carica, salva, rileggi.
