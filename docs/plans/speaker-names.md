# Piano: targhette del nome ovunque

**Stato (18/12): fasi 1-2 fatte (aggancio automatico, allenatori,
`speakeroff`; tabella dei ruoli generata); prossima la 3 (personaggi di
Johto, Sonnet 5.5). Branch:
`plan/speaker-names`. `ui-theme` è chiuso: la targhetta prende già i colori
del tema.**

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
| 6 | **Chiusura**: `/pr-review` sull'intero diff `plan/speaker-names` → `master`, giro in emulatore col salvataggio dell'utente in 3 città e 2 percorsi, ROM consegnata, merge con merge commit | **Opus 5.5** | CI verde; nessuna targhetta sbagliata o vuota nel giro. **Serve il `.srm`** |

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

## 6. Scartato, e perché

- **`setspeaker` scritto a mano su tutte le 10.848 righe**: troppo lavoro e
  ogni mappa nuova lo dimenticherebbe; l'aggancio automatico copre i
  passanti, la mano solo i personaggi con nome.
- **Classe + nome per gli allenatori**: scelta D3.
