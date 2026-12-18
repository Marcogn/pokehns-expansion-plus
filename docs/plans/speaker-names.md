# Piano: targhette del nome ovunque

**Stato (18/12): chiuso. Fasi 1-6 fatte (la 6, verifica, prima della 5,
documenti, su richiesta dell'utente, in una sessione). Regola:
`.claude/rules/speaker_names.md`. Branch: `plan/speaker-names`, verso
`master` con la PR di chiusura.**

## 1. Cosa si fa

Ogni riga di dialogo detta da qualcuno mostra la targhetta col nome sopra la
box: i personaggi col loro nome (ELM, SILVER, FALKNER…), gli allenatori col
loro nome, i passanti col ruolo (FISHERMAN, LASS, OLD MAN…). Niente
targhetta su cartelli, oggetti, messaggi di sistema e righe del giocatore
che non parla.

## 2. Decisioni prese (utente, 13/12)

| # | Decisione |
| --- | --- |
| D1 | Targhette **ovunque**: personaggi, allenatori, NPC generici. Piano separato dal tema. |
| D2 | **NPC generici: il ruolo** (es. FISHERMAN), ricavato dall'aspetto dell'NPC. |
| D3 | **Allenatori: solo il nome** (es. JOEY), non classe + nome. |
| D4 | (18/12) **In lotta niente targhetta** (la sconfitta resta nella box della lotta); **le righe in overworld dopo la lotta devono averla**, anche quelle delle lotte dentro una scena. |

## 3. Fatti verificati

### 3.1 Il meccanismo c'è già (expansion)

- Macro **`setspeaker <testo o SP_NAME_*>`** (`asm/macros/event.inc:2875`,
  `SetSpeaker` in `src/field_name_box.c:178`): il nome vale per il **messaggio
  successivo**.
- Codice di controllo **`{SPEAKER SP_NAME_*}`** dentro una stringa
  (`charmap.txt:465`, `FC 19`; `src/text.c:1528-1534`): mostra la targhetta
  dalla tabella `gSpeakerNamesTable` (`src/data/speaker_names.h`), che oggi
  ha solo `SP_NAME_MOM` e `SP_NAME_PLAYER`
  (`include/constants/speaker_names.h`).
- La targhetta nasce in `ExpandStringAndStartDrawFieldMessage` →
  `TrySpawnNamebox` (`src/field_message_box.c:132`) e muore con la box:
  `HideFieldMessageBox` → `DestroyNamebox` (`:148`), che rimette
  `gSpeakerName = NULL` (`field_name_box.c:101-111`). **Da provare in
  emulatore**: se su più `msgbox` di fila senza chiudere la box il nome resta.
- Allenatori: `OW_NAME_BOX_NPC_TRAINER` (`include/config/name_box.h`, oggi
  **FALSE**) mette `gSpeakerName = GetTrainerNameFromId(...)` solo per il
  **messaggio di sfida** (`src/battle_setup.c:2178-2193`): solo il nome,
  già come D3. Sconfitta e dialogo dopo la lotta non sono coperti.
- Larghezza: `OW_NAME_BOX_DEFAULT_WIDTH 8` tile (64 px), larghezza dinamica
  accesa. Ruoli lunghi (COOLTRAINER, SUPER NERD) vanno misurati.
- `OW_FLAG_SUPPRESS_NAME_BOX` è 0: non c'è un flag per spegnerle.

### 3.2 Quanto contenuto (13/12)

- Uso attuale: `setspeaker` in **12** script di mappa (es. ELM a Violet City
  e Mahogany, STEVEN alle Rovine di Sinjoh).
- Righe con `msgbox`/`message` negli script di mappa: **10.848**. Scriverle
  a mano non è realistico: il grosso deve venire da un aggancio automatico.
- Mappe `_hns`: 560; oggetti con uno script: **4.508**, di cui **420**
  allenatori; aspetti (`graphics_id`) distinti: **516**, compresi oggetti che
  non parlano (lampade, Ball a terra, rocce, alberi: i quattro più frequenti)
  e Pokémon.

## 4. Spazio

Testo: un ruolo ~10 byte × qualche centinaio di aspetti di persona, più i
nomi dei personaggi: pochi KB. ROM al 95,47 % (`ui-theme.md` §4). Nessun
byte di salvataggio.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Aggancio automatico**: quando uno script parte parlando con un oggetto e nessuno ha chiamato `setspeaker`, la targhetta prende il ruolo dalla tabella aspetto → ruolo; persistenza del nome su più messaggi della stessa conversazione (prima misurarla); esclusione di cartelli, oggetti e messaggi di sistema; `OW_NAME_BOX_NPC_TRAINER` TRUE ed esteso a sconfitta e dialogo dopo la lotta. Tabella con pochi ruoli di prova | **Opus 5.5** | `make hns` verde; in mGBA: un passante mostra il ruolo su tutte le righe della conversazione; ELM (con `setspeaker`) mostra ELM e non il ruolo del suo aspetto; un cartello e una Ball a terra senza targhetta; un allenatore mostra il nome in sfida, sconfitta e dopo. Non serve il `.srm` |
| 2 | **Tabella dei ruoli**: elenco degli aspetti di persona usati dagli NPC con script (script che legge i `map.json`), un ruolo in inglese per ciascuno, misura della larghezza in pixel | **Sonnet 5.5** | `make hns` verde; nessun aspetto di persona senza ruolo (lo script lo controlla); il ruolo più largo sta nella targhetta (screenshot) |
| 3 | **Personaggi di Johto**: `setspeaker` (o `SP_NAME_*` per chi torna spesso) su professori, rivale, capipalestra, Superquattro, Kimono, Rocket con nome, comprimari delle missioni | **Sonnet 5.5** | `make hns` verde; elenco dei personaggi e delle mappe toccate nel piano; screenshot di 5 personaggi; un dialogo lungo (più box) col nome fisso |
| 4 | **Personaggi di Kanto e post-game** (Red's Path, Rocket infiltrati, Bellocchio, missioni) | **Sonnet 5.5** | come la fase 3 |
| 5 | **Documenti**: regola nuova `.claude/rules/speaker_names.md` (come si dà un nome, l'aggancio automatico, le eccezioni), skill `add-quest` aggiornata (le missioni nuove danno il nome), CHANGELOG | **Haiku 5.5** | testo ricontrollato sul codice; CI verde |
| 6 | **Chiusura** (le prove arretrate sono al §5.4): `/pr-review` sull'intero diff `plan/speaker-names` → `master`, giro in emulatore col salvataggio dell'utente in 3 città e 2 percorsi, ROM consegnata, merge con merge commit | **Opus 5.5** | CI verde; nessuna targhetta sbagliata o vuota nel giro. **Serve il `.srm`** |

### 5.1 Fase 1, com'è stata fatta (14/12)

- **Parlante della conversazione** (`sScriptSpeaker`, `src/field_name_box.c`):
  dura per tutto lo script, sopravvive a `closemessage`; azzerato all'inizio
  (`ScriptContext_SetupScript`) e alla fine (`ScriptContext_RunScript`) di ogni
  script. Ordine per riga in `SpeakerName_ResolveForMessage`: `speakeroff` →
  `gSpeakerName` → parlante della conversazione. Dettagli e trappole:
  `.claude/rules/speaker_names.md` (regola nuova; la fase 5 la completa).
- **Persistenza misurata prima di scrivere** (lettura del codice, poi
  emulatore): `gSpeakerName` resta su più `msgbox` di fila (la box non si
  chiude), ma `DestroyNamebox` lo azzera a ogni `closemessage`/`release`.
  Per questo il parlante sta in una variabile a parte.
- **Ruolo dall'aspetto**: `SpeakerName_SetFromObjectEvent` da
  `TryStartInteractionScript` (solo oggetti parlati, dopo il setup dello
  script). Tabella `src/data/speaker_roles.h`, lista `{graphicsId, ruolo}`,
  6 ruoli di prova: FISHERMAN, LASS, YOUNGSTER, OLD MAN, SCIENTIST (M),
  BUG CATCHER (tutti `_HNS`).
- **`setspeaker` vale per il resto dello script** (scrive anche il parlante
  della conversazione) e vince sul ruolo. ELM nel suo laboratorio ha ora
  `setspeaker NewBarkTown_Text_ElmName` ("PROF.ELM") in cima allo script.
- **Allenatori (D3)**: `OW_NAME_BOX_NPC_TRAINER` TRUE (intro);
  `SetScriptSpeakerToTrainer` (`battle_setup.c`) in `ScrCmd_trainerbattle` e
  in `BattleSetup_GetTrainerPostBattleScript` (A o B), **solo se lo script
  parla con un oggetto** (oggetto parlato o `EventScript_StartTrainerApproach`,
  che chiama `ScriptSpeakerTrainerApproach`): un `trainerbattle` dentro una
  scena non dà il nome del rivale a chi parla dopo.
- **Righe di sistema**: macro `speakeroff`/`speakeron` (`asm/macros/event.inc`),
  messe in `EventScript_ObtainedItem`, `Std_ReceivedItem`,
  `Std_RegisteredInMatchCall` e `asknickname`.
- **Verificato in mGBA** (nuova partita, Cheat start del debug, teletrasporti):
  - LASS (Percorso 29): "LASS" su entrambe le pagine.
  - Tuscany (aspetto FAT MAN, non in tabella): nessuna targhetta. Con
    l'aspetto cambiato in RAM in LASS (`gObjectEvents[9]+4` = 425): "LASS"
    prima, e dopo `closemessage` + scelta del giorno; "put away the SILK
    SCARF" senza targhetta (`speakeroff`); di nuovo "LASS" sulla riga dopo.
  - Cartello del Percorso 29 (due pagine) e Ball a terra (Tin Tower 4F,
    Escape Rope): nessuna targhetta.
  - DON (vista, BUG CATCHER in tabella): "DON" in sfida e parlandoci dopo la
    lotta, mai "BUG CATCHER". MIKEY (parlato da dietro): "MIKEY" in sfida e
    dopo. JOEY (vista, `FLAG_HIDE_ROUTE_30_NPCS` tolto in RAM): "JOEY" in
    sfida, su tutto lo script di continuazione, "Registered YOUNGSTER JOEY in
    the POKéGEAR" senza targhetta, "JOEY" riparlandoci.
  - ELM: "PROF.ELM" su tutte le righe; con l'aspetto cambiato in RAM in
    SCIENTIST (che ha un ruolo) resta "PROF.ELM".
  - La scena d'ingresso del laboratorio (trigger di coordinate): nessuna
    targhetta, come previsto (i personaggi delle scene sono la fase 3).
- **Cancello: passato.** La "sconfitta" dell'allenatore si legge **in
  lotta** (box della lotta), dove la targhetta di campo non esiste: l'utente
  ha deciso di lasciarla così (D4, 18/12); le righe in overworld dopo la
  lotta hanno il nome.
- Il caso che fallisce senza la modifica: prima della fase nessun oggetto
  parlato dava un nome (solo le 12 `pokenavcall` con `setspeaker`); Tuscany
  con l'aspetto originale mostra che senza ruolo non c'è targhetta.

**Handoff per la fase 2 (Sonnet 5.5)**

- La tabella è una lista lineare (`sSpeakerRoles`) cercata una volta per
  interazione: va bene anche con qualche centinaio di righe. Generarla da
  script (dai `map.json`: aspetti di oggetti con script e `trainer_type`
  NONE; gli allenatori prendono il nome, non il ruolo).
- Escludere gli aspetti dei personaggi con nome (ELM_HNS, SILVER_HNS, …: li
  copre `setspeaker` nelle fasi 3-4) e quelli non di persona (POKE_BALL,
  CUTTABLE_TREE, BERRY_TREE, `OBJ_EVENT_GFX_MON_BASE+…`).
- Larghezza: `OW_NAME_BOX_DEFAULT_WIDTH` 8 tile (64 px) con `FONT_SMALL`;
  "BUG CATCHER" sta, i ruoli più lunghi vanno misurati.
- Per provare un ruolo senza camminare: scrivere in RAM il `graphicsId`
  dell'oggetto (`gObjectEvents` + 36·slot + 4) e parlargli; la logica usa
  quel campo.

**Punti aperti per le fasi 3-4**

- Testi col nome nel testo ("TUSCANY: …", "ELM: …", "OAK: …"): con la
  targhetta il prefisso va tolto.
- Righe di sistema **dentro script di mappa** ("PLAYER received CYNDAQUIL",
  "Registered …"): prendono il nome del parlante, vanno chiuse fra
  `speakeroff`/`speakeron`. Fatto nella review di #203 per
  `NewBarkTown_Lab_Text_RegisteredElm` (si vedeva "PROF.ELM") e per
  `Common_EventScript_ShowBagIsFull`.
- Le scene (trigger di coordinate, `map_script_2`) non hanno parlante: lì
  serve `setspeaker`.
- **D4, lotte dentro una scena**: dopo un `trainerbattle` partito da un
  trigger il nome non passa da solo (`sScriptTalksToObject` falso, per non
  darlo a chi parla dopo). Le righe dopo la lotta vanno coperte a mano con
  `setspeaker`: il rivale (7 incontri × 3 starter: Cherrygrove, Azalea, Torre
  Bruciata, Sotterranei di Goldenrod, Mt. Moon, Altopiano Blu…), Eusine a
  Cianwood (`CianwoodCity_EventScript_SuicuneTrigger`), i Rocket delle statue
  del Covo (`RocketHideout_B1F_Trigger_StatueGrunt*`). Capipalestra,
  Superquattro e rivincite partono parlando con l'allenatore: hanno già il nome.

### 5.2 Fase 2, com'è stata fatta (18/12)

- **`tools/gen_speaker_roles.py`** legge i `map.json` delle 544 mappe dei
  gruppi `*_Hns`, prende gli oggetti con script e senza allenatore (254
  aspetti distinti) e genera `src/data/speaker_roles.h`. Ruoli (`ROLES`, 63
  aspetti → 45 ruoli) e aspetti senza targhetta (`NO_PLATE`: personaggi con
  nome, scenari, oggetti, Pokémon) sono scritti a mano nello script, che
  **fallisce** se un aspetto non è in nessuno dei due (`--check` in
  `build.yml`). Pokémon (`MON_BASE+`, `SPECIES(`) e `VAR_n` saltati per
  prefisso.
- **Larghezza**: lo script somma i glifi di `gFontSmallLatinGlyphWidths`
  (`src/fonts.c`) e fallisce oltre 64 px. Il più largo è RECEPTIONIST, 56 px
  (poi COOLTRAINER 53, BUG CATCHER 52).
- **Scelte**: FAT_MAN/BALDING_MAN/MAN → MAN; Gen 2 per gli altri nomi
  (CLERK, GAMER, ATTENDANT anche per il fattorino dei cancelli).
  ARCHER_HNS escluso: è un personaggio, ma anche il segnaposto dei gorghi.
- **Verificato in mGBA** (nuova partita, Cheat start, `sWarpDestination` via
  GDB a Violet City): Earl (SUPER_NERD) → "SUPER NERD"; con l'aspetto
  cambiato in RAM in LINK_RECEPTIONIST (`gObjectEvents[2]+4` = 426) →
  "RECEPTIONIST", testo ~57 px dentro la targhetta da 64 senza tagli; con
  POKE_BALL (239) nessuna targhetta. `make hns` verde.

**Handoff per la fase 3 (Sonnet 5.5)**

- Personaggi con nome ma aspetto generico oggi mostrano il **ruolo** finché
  non hanno `setspeaker`: Earl ("SUPER NERD"), Tuscany ("MAN"), e simili.
  Cercarli nei `map.json` (script con nome proprio) oltre agli aspetti in
  `NO_PLATE` marcati "named".
- Per provare un dialogo: in mGBA, `break *<DoWarp&~1>`, debug → Utilities →
  Warp, poi scrivere `sWarpDestination` (vedi `emulator.md`). **Il giocatore
  deve stare a terra**: parlando dall'acqua (Surf) l'altezza non coincide e
  l'NPC non risponde. In `gdbw` aspettare il "SIGINT" nel log prima di
  scrivere.
- Container nuovo: `apt-get update`, poi `gcc-arm-none-eabi
  binutils-arm-none-eabi libnewlib-arm-none-eabi libpng-dev`; `faketime` non
  c'è.

### 5.3 Fase 3, com'è stata fatta (18/12)

- **Scelta**: invece di un `setspeaker` a mano in ~85 script, una tabella
  **aspetto → nome** (`NAMES` nel generatore, `sSpeakerNamedLooks`): parlando con
  l'oggetto il nome arriva da solo. `setspeaker` resta per scene, Kurt, Kimono
  e dove cambia il parlante. Dettagli e trappole: `.claude/rules/speaker_names.md`.
- **Nomi in tabella** (`SP_NAME_*`): PROF.ELM, PROF.OAK, rivale (`{RIVAL}`), "???",
  capipalestra di Johto, Superquattro e Campione (Will, Koga, Bruno, Karen,
  Lance), Eusine, Kurt, Bill, Ariana, Proton, Petrel, Archer (non agganciato),
  8 Kimono (Zuki, Naoko, Miki, Sayo, Kuni, Shizuko, Youko, Miharu); MOM per aspetto.
- **Prefissi tolti** dove la riga passa da `msgbox`/`message`, con `setspeaker`
  prima (script di conversione usa-e-getta, poi rivisto a mano riga per riga:
  righe di sistema in `speakeroff`, Mary, Murkrow e Amphy senza nome). Mappe:
  Lab e casa di New Bark, Violet, Goldenrod, Mahogany, Blackthorn, Route 30/25/
  14/42, Azalea (casa di Kurt, rivale), Cherrygrove, Ecruteak (rivale, Teatro),
  Olivine (Faro, Porto, rivale), Cianwood, Burned Tower, Lago di Rage, Drago's
  Den, Rocket Hideout B2F/B3F, Lega, Torre di Latta, Isole Whirl, New Sinjoh
  (Kimono), Sprout Tower, Underground, Mt. Moon, Victory Road, Vermilion, casa
  di Bill, Radio Tower, Pallet (Oak).
- **Verificato in mGBA** (nuova partita, warp di debug): casa di Kurt → "KURT"
  (script con `setspeaker`); Stanza di Will → "WILL" su tre box di fila (per
  aspetto, senza `setspeaker`); scena d'ingresso del Lab (trigger) → "PROF.ELM"
  su tre box, senza "ELM:" nel testo. `make hns` verde,
  `gen_speaker_roles.py --check` verde.
- **Secondo giro (18/12, stessa data)**: Mom, rivale e Kimono. Mom: scena
  d'ingresso (`VAR_NEWBARK_TOWN_STATE` = 1, warp alle scale) → "MOM" su tutte
  le righe, **senza** targhetta su "obtained the POKéGEAR" e "switched shoes";
  parlandole al tavolo "MOM" senza "MOM:". Rivale (Cherrygrove, state 3): "???"
  nelle righe prima e subito dopo la lotta, "SILVER" (= `{RIVAL}` col nome di
  default) da "Give it back!". Kimono: Shizuko nel rifugio di New Sinjoh →
  "SHIZUKO", senza "SHIZUKO:". Cancello: 6 personaggi fotografati.
  Per arrivarci: ROM usa-e-getta con `Debug_EventScript_Script_1..3` che
  fanno `setvar` + `warp MAP, x, y` accanto all'NPC (debug.inc ripristinato,
  non committato).
- **Ancora non visti**: le altre scene del rivale (Azalea, Ecruteak, Olivine,
  Sprout Tower, Burned Tower, Underground, Mt. Moon, Victory Road), Zuki al
  Teatro (non ho trovato come salire sul palco), i Kimono della Tin Tower.

**Residui della fase 3 (da chiudere in 4 o in una fase 3b)**

- Non provati in emulatore: le scene del rivale tranne Cherrygrove (Azalea,
  Ecruteak, Olivine, Sprout, Burned Tower, Underground, Mt. Moon, Victory Road),
  Zuki e i Kimono della Tin Tower.
- Scene di Eusine, Lance e Whitney senza prefisso nel testo (Cianwood
  `SuicuneTrigger`, Torre di Latta, Route 25/42, Vermilion) hanno il nome solo
  se partono da un oggetto o hanno avuto `setspeaker` dalla conversione.
- Parlanti diversi dentro uno stesso script (Rocket B2F: Ariana/Lance; Lega:
  Oak/Mary/Lance) sistemati dove visti, **non** controllati su tutti i rami.
- Testi con prefisso fuori da `msgbox` (Gym di Johto in `trainerbattle`) restano
  col prefisso, voluto. `ReceivedItem` ecc. dentro script di personaggi con nome
  non rivisti uno per uno.

**Handoff per la fase 4 (Sonnet 5.5)**

- Il meccanismo c'è: Kanto = aggiungere aspetti a `NAMES` (Brock, Misty, Surge,
  Erika, Sabrina, Blaine, Blue, Giovanni, Steven, Scott, Red, Janine con
  l'eccezione dello studente ninja) e costanti `SP_NAME_*` (+ `charmap.txt`),
  togliere i prefissi con la stessa logica (solo righe da `msgbox`/`message`,
  mai quelle in `trainerbattle`/`pokenavcall`) e rivedere i rami a mano.
- Rilancia il controllo "msgbox senza setspeaker dopo un setspeaker nello stesso
  script": è il difetto tipico (parlante vecchio su una riga di un altro).
- Route22 (rivale con `{RIVAL}:` nel testo) e `PalletTown_Lab` (Oak, già fatto)
  restano da riguardare: Route22 non è stato toccato.
- Warp di debug: `Utilities → Warp to map warp`; il warp 1 della Stanza di Will
  mette dentro la parete: usare il warp 0. Una lotta con l'allenatore parte se
  si preme A di troppo: aprire il menu con R+START solo a dialogo chiuso.

### 5.5 Fase 4, com'è stata fatta (18/12)

- **Per aspetto** (`NAMES`): Brock, Misty, Surge ("LT.SURGE"), Erika, Sabrina,
  Blaine, Blue, Giovanni, Steven, Scott, Samson (`ALOLA_OAK_HNS`), Kurt nel
  Pozzo (`KURT_LYING_DOWN_HNS`). **`setspeaker`** dove l'aspetto è condiviso o
  lo script è una scena: Janine (Cancello di Indigo, Palestra di Fuchsia), Red
  (Mt. Silver), Daisy (aspetto GIRL_1, vince sul ruolo), Mr. Fuji (SAGE_ELDER),
  Mary (Torre Radio 4F, Stanza del Campione: prima `SP_NAME_NONE` + prefisso),
  Scott (Verdanturf/Fallarbor, Cancello della Frontiera), Bellocchio
  (`LavenderTown_EventScript_Looker*`, `RocketInfiltrator_EventScript_Beaten`),
  Giovanni (Route 22, Cascate Tohjo), rivale (Route 22), Steven (laboratorio e
  rovine di Sinjoh, Stanza di Arceus), Copycat, Samson/Aide (scena PokeRide a
  Biancavilla; `SP_NAME_AIDE`). Nuove costanti: `SP_NAME_BROCK…COPYCAT`, `AIDE`,
  `RED` (charmap in coda, stesso ordine).
- **Prefissi tolti** con script usa-e-getta: solo testi riferiti **solo** da
  `msgbox`/`message` (88+16 righe in 33 file). Tenuti: `trainerbattle_*`,
  `pokenavcall`, `ingame_trade` (scambio di Brock) e `Gift` di Samson
  ("AIDE:" a metà testo: un solo nome per box). Testi con etichetta `::` non
  vengono visti dallo script (ne restano fuori Route 39/47, Tin Tower: non
  Kanto).
- **Righe di sistema**: la riga "received X BADGE" di **tutte** le palestre
  (Johto incluse, residuo della fase 3) sta fra `speakeroff`/`speakeron`; così
  "obtained N Battle Points" nella casa di Scott.
- **Non fatto**: staff della Battle Frontier con nome nel testo (Spenser,
  Tucker, Noland, Greta, Lucy, Anabel, Brandon: ~25 righe), non in elenco dal
  piano; gli otto "MC/JUDGE" del Concorso; Looker nei 5 `Claim` delle reclute
  (testi di reclute, non di Looker). Ruoli delle reclute non toccati.
- **Verificato in mGBA** (nuova partita, ROM usa-e-getta con
  `Debug_EventScript_Script_1..3` che fanno `warp`; debug.inc ripristinato):
  Brock (palestra di Pewter, per aspetto) → "BROCK" su due box, senza
  "BROCK:", in lotta nessuna targhetta (D4); Daisy (casa di Pallet) → "DAISY"
  e non "GIRL"; Janine (Cancello di Indigo, `setspeaker`) → "JANINE". `make
  hns` verde, `gen_speaker_roles.py --check` verde.
- **Non visto** (aggiunto al §5.4): scene di Route 22 e Cascate Tohjo, laboratorio
  di Sinjoh, Looker (Lavandonia e dopo ogni recluta), Mary, Scott, Samson/Aide,
  Red, Copycat, badge senza targhetta in una palestra.

**Handoff per la fase 5 (Haiku 5.5)**

- Regola `.claude/rules/speaker_names.md`: già scritta in gran parte; la fase 5
  la rivede sul codice e aggiunge (a) la tabella `NAMES` ora anche per Kanto,
  (b) `speakeroff` per i badge, (c) come si aggiunge una costante (enum +
  `speaker_names.h` + `charmap.txt` nello stesso ordine; `NAME_COUNT` in coda).
- Skill `add-quest`: far dare il nome ai personaggi delle missioni con
  `setspeaker SP_NAME_*` (o testo come `SinjohRuins_Lab_Text_LinguistName`).
- Un `setspeaker` con una **stringa di etichetta** funziona (Linguist,
  pokenavcall di Steven): non serve una costante per un comprimario.

### 5.6 Fasi 6 e 5, com'è stata fatta (18/12)

Unite in una sessione (decisione dell'utente): prima la verifica, poi i
documenti.

- **Audit statico**: uno script (simulatore degli script di campo, fuori dal
  repo) percorre i 4.282 punti d'ingresso (oggetti, trigger, `map_script_2`,
  cartelli) con `call`/`return` veri e scrive la targhetta di ogni
  `msgbox`/`message`. Ha trovato quello che le fasi 3-4 non avevano visto:
  righe di sistema col nome del parlante, ruolo più prefisso "NAME:",
  parlante sbagliato dopo `trainerbattle` in una scena (Teatro, Radio 5F),
  allenatori generici col ruolo prima della lotta. Ogni modifica è stata
  confrontata col simulatore prima/dopo (diff riga per riga).
- **Codice**: `setspeakertrainer` (nuovo, `SetSpeakerTrainer` in
  `field_name_box.c`); `speakeroff` negli script comuni dei Pokémon ricevuti
  e del PC, nei premi/punti/simboli della Frontiera, nelle registrazioni;
  nomi a Teatro, Radio Tower, gemelle e coppie, fratelli dei giorni,
  Concorso Coleotteri, Frontiera, Kimono, Clair/Anziano, Steven, Samson,
  Eusine, Janine; `SP_NAME_NONE` sulle presentazioni degli avversari della
  Frontiera e sull'annunciatore del Dome. Dettagli nella regola.
- **Visto in mGBA, ROM vera, salvataggio dell'utente** (6 medaglie): Goldenrod
  (Boy "BOY", Buena "BUENA" senza prefisso, Bill "BILL"), Ecruteak (Gramps
  "OLD MAN"), Violet (Camper "CAMPER"); Route 32 (Frieda di venerdì),
  Route 36 (Arthur), Route 37 (Ann), Route 42 (Tully), Route 25 (Kevin col
  nome prima della lotta, righe degli strumenti senza targhetta), allenatore
  a vista BRENT prima e dopo la lotta. Nessuna targhetta sbagliata o vuota.
- **Visto con ROM strumentata** (`debug.inc` usa-e-getta, ripristinato):
  regalo di Bill con box piena ("received EEVEE", "transferred to BOX" senza
  targhetta, "BILL" dopo); scena dei Rocket al Teatro (ROCKET / KIMONO GIRL
  senza prefissi); sfida delle Kimono (ZUKI su ogni riga, NAOKO dopo la
  prima lotta, vinta con HP=1 via GDB).
- **Solo statico** (simulatore, non in emulatore): Frontiera e Dome,
  Direttore della Radio 5F, Mom, gli altri fratelli dei giorni, le scene di
  Clair/Steven/Samson/Eusine aggiunte alla fine. Le voci del §5.4 non
  elencate qui restano non viste in emulatore; il simulatore le copre tutte.
- **Documenti**: regola aggiornata (comandi nuovi, script comuni, trappola
  del bool, etichette globali, costanti, Frontiera, residui), skill
  `add-quest` (nominare i parlanti, controllo della targhetta), CHANGELOG.

**Residui** (nessuna targhetta, come prima del piano): Kimono nei trigger di
Ilex, Violet, Sotterraneo, Cancello della Via Vittoria, Route 49 e New Sinjoh
(il testo non dice quale delle otto); Bridget nella palestra di Whitney e la
moglie di Chuck (trigger). Si sistemano con un `setspeaker` quando qualcuno
saprà chi sono.

### 5.4 Prove non fatte, da fare alla chiusura (fase 6)

Tutto ciò che le fasi 1-3 **non** hanno visto in emulatore (elenco tenuto qui:
chi chiude non deve riscoprirlo). Ogni voce si prova col salvataggio
dell'utente o con warp di debug + `setvar` (vedi la fase 3, §5.3).

- **Rivale** (`setspeaker SP_NAME_RIVAL`/`UNKNOWN`): Azalea (due trigger),
  Ecruteak (con "THUD!!" senza targhetta), Olivine, Sprout Tower 3F (sinistra
  e destra), Burned Tower, Goldenrod Underground (alto e basso), Mt. Moon,
  Rocket Hideout B3F, Victory Road; **Rovine di New Bark** ("???" prima della
  TRAINER CARD) e **Indigo Plateau**. Visto solo Cherrygrove.
- **Rivale con nome scelto dal giocatore**: la targhetta mostra `{RIVAL}`, mai
  provata con un nome diverso da SILVER; con 7 lettere larghe il generatore dà
  ≤ 64 px (calcolo, non screenshot).
- **Kimono**: Zuki al Teatro di Ecruteak (non ho trovato come salire sul
  palco), Torre di Latta (tetto, giorno e notte), Isole Whirl, Youko e
  Miharu a New Sinjoh, Kimono di Violet, Ilex, Ice Path, Route 49 (ruolo
  "KIMONO GIRL"). Visto solo Shizuko.
- **Capipalestra e Superquattro**: solo Will fotografato. Da vedere: Falkner,
  Bugsy, Whitney, Morty, Chuck, Jasmine, Pryce, Clair (intro, dopo la
  lotta, rivincita), Koga, Bruno, Karen, Lance (Campione) e la scena di Mary
  nella Stanza del Campione.
- **Eusine, Lance, Ariana, Proton, Petrel**: le scene (Cianwood
  `SuicuneTrigger`, Route 25/42, Vermilion, Rocket Hideout B2F/B3F, Radio Tower
  4F/5F) non viste; in B2F controllare che dopo Ariana le righe di Lance
  abbiano "LANCE" e non "ARIANA".
- **Bill, Oak, Jasmine al Faro**: righe di sistema fra `speakeroff`/`speakeron`
  (Faro "handed the SECRET POTION", Porto "upgraded… NATIONAL MODE", casa di
  Mr. Pokémon "received POKéDEX") non viste.
- **Elm**: tutte le altre scene del Lab (furto, `TriggerReturnPlayer`, Togepi,
  Johto dex) e le città dove chiama (Violet, Goldenrod, Mahogany, Blackthorn,
  Route 30); in Lab la scena del poliziotto ("OFFICER" poi "PROF.ELM").
- **Kurt**: provato solo l'inizio del dialogo; le righe "obtained BALLs" (senza
  targhetta) e il pozzo (Slowpoke Well) non viste.
- **Mom**: provate la scena d'ingresso e il dialogo al tavolo; non visti il
  risparmio (deposito/prelievo, `Text_DepositSuccess` ecc.) e i due rami
  "Mom_Regular"/"PokecenterChallenge".
- **Fase 1, residui**: nessuna targhetta sulle righe di sistema dentro gli
  script dei personaggi con nome; larghezza della targhetta con "PROF.ELM" e
  "{RIVAL}" a 7 lettere in schermata.
- **Regressioni** (nessun personaggio con nome ha cambiato testo dove la
  targhetta non c'è): lotte con prefisso tenuto (intro/sconfitta di Falkner,
  Chuck, Proton) e `pokenavcall` di Oak/Elm: verificare che il testo in lotta
  abbia ancora il nome.
- **Fasi 4-5** (quando fatte): tutto quanto sopra per Kanto/post-game e per le
  missioni nuove; skill `add-quest` che dà il nome.
- **Giro finale col `.srm`**: 3 città e 2 percorsi, cercando targhette
  sbagliate (nome di un altro, ruolo su un personaggio con nome) o vuote.

## 6. Scartato, e perché

- **`setspeaker` scritto a mano su tutte le 10.848 righe**: troppo lavoro e
  ogni mappa nuova lo dimenticherebbe; l'aggancio automatico copre i
  passanti, la mano solo i personaggi con nome.
- **Classe + nome per gli allenatori**: scelta D3.
