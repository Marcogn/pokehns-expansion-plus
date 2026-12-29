# Missioni di Kanto (side-quests-3)

**Stato (29/12): in corso.** Fatte e approvate dall'utente (video): *Garbage
Disposal* (Azzurropoli) e *The Cat Burglars* (Celestopoli). *Mourning Marowak* (Lavandonia) fatta, in attesa del parere
sul video. Regola `kanto_quests.md`. Per Cannella e Biancavilla l'utente sta ancora scrivendo i dialoghi nella pagina
"Dialoghi di Kanto". Branch di integrazione: `plan/side-quests-3`.

**Pagina**: artifact `d7a663aa-cebe-4fa2-aef6-ef3265ee4d34`, collezione `dialoghi`, un
documento per voce: `<missione>-<battuta>`, `<missione>-nome`, `<missione>-scelta-<chiave>`,
con `text`, `claude` ("la scrive Claude"), `note`. Missioni: `grimer`, `furti`, `marowak`,
`vulcano`, `daisy`. Si legge con `db_list`. **Non ripubblicarla mentre l'utente scrive.** La
scena passo per passo di ogni missione sta lì, non qui.

## 1. Perché

Kanto ha tante missioni allo sbarco (15) e quasi nessuna fra una medaglia e l'altra;
Azzurropoli e Cannella sono le città più scoperte. Le tre aperture spostate il 29/12
(*Living Fossils*, *Ninja School*, *Contest Star*) e la Silph del TcloneR sono già fatte.

## 2. Decisioni dell'utente

- Missioni che bloccano i capipalestra: da parte. *Eevee in the Sun* resta dopo tutto Red's
  Path. Fiorlisopoli, Ebanopoli, Tunnel Ring e Pista Ciclabile: in sospeso.
- **Azzurropoli**: niente mappa nuova né canali di scolo. Il vecchio racconta, si accetta, scende
  la notte, una recluta **in divisa** getta rifiuti a intervalli; si attraversa lo stagno e si
  lotta. Grimer e Muk restano lì e basta.
- **Celestopoli**: furti in casa, covo nella Via Sotterranea "se aperta" (lo è, §3).
- **Lavandonia**: Marowak non parla; un oggetto ritrovato (scatola verde chiusa) fa raccontare
  Fuji. Nella pagina la scelta dice "Sempre a Marowak", ma i dialoghi scritti dopo hanno la domanda e
  i due finali: sceglie il giocatore (da confermare).
- **Cannella**: Pokémon Fuoco da seguire; come, è una scelta della pagina.
- **Biancavilla** (Daisy): approvata.

## 3. Fatti verificati (codice ed emulatore, 29/12)

- **Stagno di Azzurropoli** (`CeladonCity_hns`): acqua x 24-29, y 20-22; il vecchio
  (`GrimerGramps`) è in 26,19 su un prato chiuso, raggiungibile **solo in Surf**; da y 22 si
  sbarca sulla strada a y 23. La mappa ha già 29 oggetti in `map.json` (16 vivi al massimo).
- **Via Sotterranea** (`SaffronCity_Tunnel_NS_hns`, 8x41): si percorre tutta e collega i
  Percorsi 5 e 6. Un operaio davanti a ogni ingresso (`Route5_hns` 30,35; `Route6_hns` 47,15)
  la chiude finché non c'è `FLAG_RETURNED_MACHINE_PART` (`Route10_PowerPlantBackRoom_hns`).
  L'apertura della missione deve chiedere anche quel flag.
- **Fuji** è in `LavenderTown_SoulHouse_hns` (11,11) e serve già alla missione di Agatha
  (dopo la 16ª medaglia): i suoi stati E4 vengono prima. Il Marowak è in
  `LavenderTown_House1_hns`. La madre di Cubone uccisa dal Team Rocket è nei testi di Rosso
  Fuoco (`LavenderTown_House1_Frlg`); che il Marowak di HnS sia quel Cubone è un'invenzione nostra.
- **Cannella** (`CinnabarIsland_hns`, 72x44): **nel vulcano non si entra**. I due warp sono il
  Centro Pokémon e uno in mare verso Borgo Foglianova; la rientranza dietro Blu ha
  collisione. Si cammina fin sopra il cratere (42,13).
- **Blu** è a Cannella (40,21) finché `VAR_NUM_BADGES` non è 15, poi in palestra: la missione di
  Daisy deve reggere i due casi.
- **Notte forzata**: precedente in `src/fog_shadow.c` (`FogShadow_Arm` prima del warp,
  `FogShadow_IsArmed` nell'`OnTransition`, vale solo per quella visita).

## 4. Spazio misurato (dopo le prime tre)

15 id di missione liberi (57 su 72), **2 slot propri** (24-25, nella var 0x40FF: bastano per le
due missioni che restano), 24 bit di sottomissioni (8-31), 6 flag (0x4F9-0x4FE), nessuna var.
Allenatori nuovi in coda, dopo il 682. ROM al 96,37 % (avviso della CI al 98 %).

## 5. Verifiche (29/12, mGBA)

- *Garbage Disposal*: accettata, notte, lanci, Surf, lotta, premio; persa (di giorno, il vecchio
  ripropone); salvata di notte e ripresa (ancora notte, lanci attivi); uscita a piedi verso il
  Percorso 7 (torna l'ora vera, colori compresi); borsa piena (premio in attesa).
- *The Cat Burglars*: da nord dalle colonne 1, 3 e 4, da sud dalle 1 e 3; persa contro il capo e
  ripresa da nord e da sud; refurtiva lasciata lì e ritrovata; Meowth in casa alla visita dopo;
  galleria normale senza missione.
- *Mourning Marowak*: i due finali, da due posizioni accanto a Marowak; rifiuto; promemoria di ogni tappa;
  borsa piena in entrambi i finali; Fuji con la missione di Agatha a metà.
- **Trappola dello strumento**: scrivere i PS di un avversario già a 0 lo fa attaccare da
  esausto; l'animazione scrive fuori da `gSprites` e la lotta si chiude con una `Free`
  sbagliata. Non è un difetto del gioco: si scrive solo se i PS sono maggiori di 1.
