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

## Mourning Marowak (Lavandonia)

- `Marowak_GetStage`: scatola (`ITEM_GREEN_BOX`) in borsa, poi `FLAG_SQ_MAROWAK_STORY` (0x4F8).
  La scelta toglie la scatola e mette REWARD **prima** del premio: a borsa piena lo ridanno il
  ragazzo o Marowak, in casa.
- Fuji racconta questa storia **prima** di quella di Agatha: è una volta sola, l'altra può
  restare a metà a lungo e la bloccherebbe. Il direttore dà prima l'aggiornamento della radio.
- In lutto Marowak sta fermo in (10,2) e guarda a est, verso la torre: niente verso finché non
  vede l'osso. Il ragazzo torna al suo posto a fine scena, o chi è in (9,2) resta chiuso.
- Casa delle Anime: tutti sulla riga 9. Sulla 10 la statua copre chi sta in x 9.
