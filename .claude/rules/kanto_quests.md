---
paths:
  - "src/kanto_quests.c"
  - "include/kanto_quests.h"
  - "data/scripts/kanto_quests.inc"
  - "test/kanto_quests.c"
  - "data/maps/CeladonCity_hns/**"
  - "data/maps/CeruleanCity_House*_hns/**"
  - "data/maps/Route5_hns/**"
  - "data/maps/SaffronCity_Tunnel_NS_hns/**"
  - "data/maps/LavenderTown_House1_hns/**"
  - "data/maps/LavenderTown_SoulHouse_hns/**"
  - "data/maps/LavenderTown_RadioStation_hns/**"
  - "data/maps/CinnabarIsland_hns/**"
  - "data/maps/CinnabarIsland_PokemonCenter_hns/**"
  - "data/maps/PalletTown_House2_hns/**"
  - "data/maps/ViridianCity_Gym_hns/**"
---

# Missioni di Kanto (`side-quests-3`)

Testi dell'utente (italiano) tradotti; quelli segnati `Added` negli script no. Stato e aperture
in `side_deliveries.c`, segni in `side_quest_marks.c`, libro in `quests.h`.

## Garbage Disposal (Azzurropoli)

- La notte sta nel flag della recluta: `FLAG_TEMP_6` spento **e** missione ACTIVE
  (`Garbage_IsNight`). `OnTransition` lo accende sempre, la scena lo spegne. `Garbage_ResumeNight`
  (OnResume) rimette ora e lanci dopo una lotta, un menu o Continua: né task né ora forzata si salvano.
- Il giocatore arriva sul prato con un warp armato (`KantoQuest_ArmScene`, usato una volta, comune alle missioni).
- `VAR_TEMP_1-6` e `FLAG_TEMP_2-5` sono degli infiltrati; di notte quello di Azzurropoli è nascosto.
- **`LoadMapFromCameraTransition` ora azzera l'ora forzata**, come il warp, e azzera `gTimeBlend`:
  altrimenti l'ora è vera ma i colori restano notturni.
- I lanci si fermano con i comandi bloccati e non cadono accanto al giocatore. Tabelle piene =
  niente sacco, mai un assert.

## The Cat Burglars (Celestopoli)

- Nessuno stato in più: i tre testimoni sono sottomissioni, i due ladri il flag "battuto".
  `CatBurglars_GetStage` è l'unico lettore; il libro lo legge con `getProgress`, che per una
  missione propria dà solo il passo, da attiva.
- Galleria: si cammina su **x 1-4** (la 5 è muro). Il complice sta dal lato da cui si entra
  (y del giocatore nell'`OnTransition`) e si mette davanti a lui; a ladro battuto aspetta in (4,19).
- `FLAG_TEMP_1` ladri, `2` Meowth, `3` refurtiva: tre flag perché spariscono in momenti diversi.
- Refurtiva in x 1, Meowth in x 2: scambiati, il sacco (32x32) gli copre il muso. Quando i ladri
  fuggono guarda **a destra** (`face_right`): `face_away_player` lo girava verso il muro.
- Il Meowth compare in casa dalla visita dopo il premio.
- Percorso 5: chi esce dalla porta (30,34) arriva sulla casella di Meowth: per quella visita non c'è.

## Mourning Marowak (Lavandonia)

- `Marowak_GetStage`: scatola (`ITEM_GREEN_BOX`) in borsa, poi `FLAG_SQ_MAROWAK_STORY` (0x4F8).
  La scelta toglie la scatola e mette REWARD **prima** del premio: a borsa piena lo ridanno il
  ragazzo o Marowak, in casa.
- Fuji racconta questa storia **prima** di quella di Agatha: è una volta sola, l'altra può
  restare a metà a lungo e la bloccherebbe. Il direttore dà prima l'aggiornamento della radio.
- In lutto Marowak sta fermo in (10,2) e guarda a est, verso la torre: niente verso finché non
  vede l'osso. Il ragazzo torna al suo posto a fine scena, o chi è in (9,2) resta chiuso.
- Casa delle Anime: tutti sulla riga 9. Sulla 10 la statua copre chi sta in x 9.

## Hot Tracks (Cannella)

- Tappe: `HotTracks_GetStage`, tre flag (0x4F9-0x4FB). Il valore va in `VAR_TEMP_7` ed è quello
  dei trigger: scala (y 24), erba (y 20), bordo (y 15), uovo (x 41). Il sentiero per la cima è
  **uno solo**, da est; non serve controllare che le tappe siano in ordine.
- In cima non ci sono testi (decisione dell'utente): solo faccine e versi. `FLAG_TEMP_6` lo
  Slugma seguito, `7` uovo e i tre già lì.
- **Magmar non si cattura** (decisione dell'utente, 30/12: è il guardiano dell'uovo):
  `FLAG_NO_WILD_CATCHING` dopo `setwildbattle`, come *The Deadly Buzz*.
- L'uovo (`SLUGMA_EGG_HNS`) ha tre stati, uno per direzione: giù intero, su crepato, sinistra
  nato. **Mai `faceplayer`**. Fotogrammi in verticale nel `.png`, o i tile si mescolano.
- Uovo sulla riga davanti (13): chi sta una casella sotto lo copre.
- **`removeobject` accende il flag dell'oggetto**: un `addobject` dopo lo mostra, ma fuori dallo
  schermo sparisce per sempre se il flag non si spegne (`HotTracks_EventScript_SlugmaIsThere`).
- 0x4FC = Magmar già incontrato, solo per la battuta "Don't give up!". Fuga: il giocatore
  arretra a x 42, così il trigger scatta di nuovo.

## Blue Tea (Biancavilla)

- Nessun flag: ACTIVE = `ITEM_TEA` in borsa, consegnato = REWARD. `ITEM_TEA` è quello di Rosso
  Fuoco, in HnS non usato altrove: cambia solo la descrizione.
- Blu è a Cannella o in palestra (`FLAG_HIDE_CINNABAR_BLUE`): stessa scena, due testi diversi.
  Niente lotta (decisione dell'utente): in palestra dice "I wasn't in the mood at CINNABAR".
- Dopo il tè non si ripresenta più ("Who are you?"): `BlueKnowsYou`, prima e dopo le 15 medaglie.
- Daisy: con Blu in palestra pulisce già un Pokémon al giorno; la missione rifiutata o a metà
  non deve toglierglielo. Finita, non guarda più il flag del giorno.
- **Mai `fadeoutbgm` seguito da `fadedefaultbgm`**: il primo mette in pausa, il secondo aspetta che la
  musica si fermi e il cambio mappa dopo resta nero per sempre. Dopo una scena con musica, provare
  sempre a uscire dalla mappa.
