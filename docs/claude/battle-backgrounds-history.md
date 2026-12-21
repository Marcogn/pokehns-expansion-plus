# Sfondi di lotta Plus: diario delle verifiche

Spostato da `.claude/rules/battle_backgrounds.md` (la regola tiene solo trappole
e fatti).

## Prima consegna (18/12, emulatore)

ROM strumentata con un `volatile u8` che forza l'ambiente, scritto via GDB, e
Borsa aperta e chiusa per ricaricare lo sfondo: tutti gli ambienti coperti
più BUILDING e CAVE_WATER (restano HnS). Ore con `faketime` + savestate
(12:00, 18:30, 02:00). Pixel a schermo contro il PNG originale (a 5 bit): 0
differenze nelle zone senza sprite, di giorno e di notte. ROM 95,49% → 95,81%.
Con pedane e montagna grigia (stesso metodo, posizione scritta via GDB su
percorso 9): pedane sotto gli sprite, tutte le ore; ROM 95,89%.
Armonizzazione (stesso giorno): ricontrollati in lotta di giorno sabbia,
mare, lago, montagna, sentiero, grotta e di notte spiaggia, lago, montagna;
max 402 tile (PATH NIGHT); ROM 95,89%.
Grotte ricolorate (stesso giorno): CAVE_WATER (25), VOLCANO_CAVE (33),
SNOW_CAVE (34) forzate in lotta; ROM 95,94%. Un savestate di una ROM
precedente crasha (PC 0x4) dopo una ricompilazione: nuova partita.
Palestra (stesso giorno): LEADER forzato; BUILDING e BLUE_BUILDING con la
posizione scritta via GDB sulla palestra di Violapoli (gruppo 3, mappa 5) →
palestra, e a casa → HnS. ROM 95,95%.
Lega (stesso giorno): WILL/KOGA/BRUNO/KAREN (27-30), CHAMPION (19),
FRONTIER (10) forzati in lotta; ROM 96,00%.

## Specchio dopo il Pokédex e palette 4 (open-issues-2 fase 3, 20/12)

ROM strumentata (`gDbgEnv` in `GetBattleEnvironmentOverride`, `gDbgCmd` letto
da `BattleMainCB2`: mosse del giocatore, cancella visto/catturato della specie
avversaria), `.sav` dell'utente sul Percorso 43 di notte, EASY CATCH acceso.
- **#222 riprodotto** sulla ROM senza correzione: dopo la pagina del Pokédex
  `gBattle_BG3_X` = 0x100 e la scena è specchiata (2817 px su 2880 diversi
  nelle prime 12 righe rispetto a prima della pagina). Con la correzione 0 px
  in montagna, palestra, Superquattro (Karen); erba di notte 31 px (lo
  Skarmory centrato). Squadra piena → menu squadra → B: `gBattle_BG3_X` era
  0xFF (255) e la scena specchiata, ora 0. BATTLE TERRAIN OLD: resta 256,
  sfondo senza pedane come prima. Evoluzione da Caramella Rara sul percorso:
  scena Plus prima specchiata, ora dritta.
- **#219 riprodotto**: Forza Lunare sulla montagna di notte, 1040 px accesi
  nella fascia 150×40 in alto durante il nero; con la correzione 0 (poi solo
  la luna). Nero e bianco uniformi con Forza Lunare, Lucelunare, Scarica,
  Giudizio in grotta, palestra, Karen, erba di notte e HnS OLD.
- Sfondo a riposo identico al pixel fra le due ROM (stessa scena).

## Lampo della Ball (21/12)

Segnalazione dell'utente: lanciando una Ball sull'acqua, nel lampo bianco la
scena restava visibile a blocchi. Causa: `LaunchBallFadeMonTask` riceveva il
`14` letterale (pal 1-3), sfuggito al fix di #219; le tile Plus sulla pal 4
restavano accese.

ROM usa-e-getta: intro saltata, Blissey Lv 100 e 99 Poké Ball, una lotta
selvatica (Magikarp Lv 5) avviata da sola a ogni ritorno in campo, ambiente
e ora da una lista di 32 scene (`GetBattleEnvironmentOverride`,
`GetBattleTerrainTimeOfDay`, montagna grigia forzata) che avanza a ogni
`DrawMainBattleBackground`, cattura sempre fallita (probabilità 1). Lancio
con R, raffica di 90 `import`; misura: pixel della scena (y < 112, fuori da
healthbox, Blissey e icona R) identici al fotogramma prima del lancio e non
bianchi, nel fotogramma più bianco.

- Senza fix, mare di notte: **1634** px accesi al picco del lancio, **624**
  alla mandata in campo (Magikarp escluso).
- Con fix: **0** in tutte le 33 lotte (mare, lago, sott'acqua, erba,
  spiaggia, montagna marrone e grigia, sentiero, sei grotte, palestra,
  Superquattro, Lance, Torre Lotta, neve; giorno, tramonto, notte), compreso
  il secondo lampo quando il Pokémon si libera; 0 alla mandata in campo sul
  mare di notte e sul lago.
