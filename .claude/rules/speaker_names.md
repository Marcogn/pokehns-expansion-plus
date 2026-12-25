---
paths:
  - "src/field_name_box.c"
  - "include/field_name_box.h"
  - "src/data/speaker_roles.h"
  - "src/data/speaker_names.h"
  - "include/constants/speaker_names.h"
  - "include/config/name_box.h"
  - "src/field_message_box.c"
---

# Targhette del nome (piano `speaker-names`)

Piano: `docs/plans/speaker-names.md`.

## Chi decide il nome di una riga (`SpeakerName_ResolveForMessage`)

Per ogni messaggio di campo (`ExpandStringAndStartDrawFieldMessage`), in ordine:
1. `speakeroff` attivo → nessuna targhetta;
2. `gSpeakerName` (nome della box: `setspeaker`, intro di un allenatore);
3. `sScriptSpeaker`, il parlante **della conversazione**.

- **`gSpeakerName` muore con la box**: `DestroyNamebox` lo azzera a ogni
  `closemessage`/`release`. Per questo esiste `sScriptSpeaker`, che dura fino
  alla fine dello script (`ScriptContext_RunScript` → `SpeakerName_ResetForScript`)
  ed è azzerato all'inizio di ogni script (`ScriptContext_SetupScript`) e in
  `ScriptContext_Init`: uno script chiuso da un `warp` non arriva alla fine e i
  trigger a terreno non passano da `SetupScript`.
- **`setspeaker` scrive tutti e due**: basta una volta in cima allo script,
  vale anche dopo un `closemessage`. `setspeaker SP_NAME_NONE` toglie il nome
  per il resto dello script.
- **Ruolo automatico**: solo parlando con un oggetto
  (`TryStartInteractionScript`, `field_control_avatar.c`), **dopo**
  `ScriptContext_SetupScript` (che azzera). Aspetto → ruolo in
  `src/data/speaker_roles.h`; un aspetto assente = nessuna targhetta (Ball,
  alberi, Pokémon). Cartelli, trigger di coordinate e scene: nessun ruolo.
- **Allenatori (D3, solo il nome)**: intro da `GetIntroSpeechOfApproachingTrainer`
  (`OW_NAME_BOX_NPC_TRAINER` TRUE); dopo la lotta `SetScriptSpeakerToTrainer`
  (`battle_setup.c`) da `trainerbattle` parlato, `gotobeatenscript` (A o B).
  **Solo se lo script parla con un oggetto** (`sScriptTalksToObject`: oggetto
  parlato o `EventScript_StartTrainerApproach`): una lotta dentro una scena
  (il rivale) non dà il nome al resto della scena.
- La **sconfitta** si legge in lotta (box della lotta, non di campo): lì
  nessuna targhetta, per scelta (D4). **Le righe in overworld dopo la lotta
  devono averla**: dopo una lotta partita da una scena serve `setspeaker`.

## Personaggi con nome

- **Per aspetto**: `NAMES` in `tools/gen_speaker_roles.py` → `sSpeakerNamedLooks`
  (generata), cercata **prima** dei ruoli in `SpeakerName_SetFromObjectEvent`.
  Solo aspetti che significano sempre una persona. **Non** ci stanno:
  `KURT_HNS`/`RED_NORMAL_HNS` (segnaposto degli inservienti della Union Room),
  `KIMONO_HNS` (8 nomi: ruolo "KIMONO GIRL", i nomi con `setspeaker` negli
  script di Zuki, Sayo…), `JANINE_HNS` (anche lo studente ninja), `ARCHER_HNS`
  (segnaposto dei gorghi). Kurt: `setspeaker SP_NAME_KURT` in cima agli script.
- **Costanti**: `SP_NAME_*` in `include/constants/speaker_names.h`, stringhe in
  `src/data/speaker_names.h`, **e** `NAME_*` in `charmap.txt` (stesso ordine).
  Il rivale è `{RIVAL}`, "???" (`SP_NAME_UNKNOWN`)
  finché non vede la sua TRAINER CARD (Cherrygrove, Rovine di New Bark).
- **Scene** (trigger, `map_script_2`, lotte-scena): nessun parlante da solo,
  `setspeaker` in cima o prima della riga. **Il parlante dura fino a fine
  script**: se un altro parla dopo, un `setspeaker` nuovo (o
  `SP_NAME_NONE`); le righe di sistema ("obtained", "handed over") fra
  `speakeroff`/`speakeron`.
- **Prefissi "NAME: " nel testo**: solo dove il testo va in lotta (`trainerbattle`
  intro/sconfitta: nessuna targhetta lì) o in `pokenavcall`.

- **Kanto (fase 4)**: chi ha `setspeaker` è elencato in
  `docs/claude/speaker-names-history.md`. `setspeaker` accetta anche una
  **stringa locale** per un comprimario. "received X BADGE" delle palestre
  fra `speakeroff`/`speakeron`; un testo con etichetta `::` non è visto
  dallo script di conversione.

- **Allenatori generici in uno script proprio** (NPC con `trainerbattle`
  dentro uno script personale, non `EventScript_StartTrainerApproach`):
  l'aspetto darebbe il ruolo prima della lotta. `setspeakertrainer TRAINER_X`
  (`SetSpeakerTrainer`, `field_name_box.c`) in cima mette il nome della
  tabella allenatori (Kevin a Route 25, Tully, Grunt della Radio Tower).
- **Etichetta di un comprimario**: `<Prefisso>_Text_<Nome>Name: .string
  "NAME$"` nello stesso file; il **nome è globale**: due mappe con la stessa
  etichetta non linkano (tenerne una, l'altra la usa).
- **Costante nuova**: `SP_NAME_*` (enum), stringa in `speaker_names.h`,
  `NAME_*` in `charmap.txt`, **stesso ordine**, `SP_NAME_COUNT` in coda;
  conviene solo per chi parla in più mappe.
- **Frontiera**: le presentazioni degli avversari (`msgbox gStringVar4`) e
  l'annunciatore del Dome hanno `setspeaker SP_NAME_NONE` davanti, perché il
  parlante della sala (Tucker, Greta…) durerebbe fino a fine script.
  Il nome del Brain sta **anche sull'etichetta** `…Silver_hns`/`…Gold_hns`:
  ci si arriva saltando l'intro (discorso già sentito, serie), review di #208.

## Tabella dei ruoli (generata)

`src/data/speaker_roles.h` non si edita: si cambia `ROLES`/`NO_PLATE` in
`tools/gen_speaker_roles.py` e si rilancia (CI: `--check`). Un aspetto nuovo
usato da un NPC con script fa fallire lo script finché non è classificato;
un ruolo oltre 64 px (FONT_SMALL) idem. Personaggi con nome ma aspetto
generico (Earl, Tuscany) mostrano il ruolo finché non hanno `setspeaker`.
Lo script controlla anche che ogni nome di `speaker_names.h` stia in 64 px.

## Colore (#213, `open-issues-2` fasi 11-12)

- **Il nome non usa più le entry 1/2 del testo** (lo scuro le inverte: nome
  quasi nero con ombra bianca). `SetPlateColors` (`field_name_box.c`) sceglie
  corpo e lettera, `DrawNamebox` li scrive sulla pal 15: **lettera entry 10**
  (libera in campo), **ombra 13** (bordo), **corpo 15**. In `DrawNamebox`, non
  in `TrySpawnNamebox`: `Task_DrawFieldMessage` carica la box **dopo** lo spawn.
- Corpo: colore della classe, se no `ACCENT` del tema, se no il blu del file.
  Lettera: la chiara del tema o il bordo scuro, quella col contrasto WCAG più
  alto; con la scura niente ombra (ombra = 15).
- **Classe dalla stringa**: `GetSpeakerTrainer` riconosce un nome che punta
  dentro `gTrainers`/`gBattlePartners` (`trainerName` è un array nella
  struct), quindi il colore segue chiunque metta il nome (intro, dopo la
  lotta, `setspeakertrainer`). Tabella `src/data/speaker_plate_colors.h`,
  scelta dall'utente (contrasto ≥ 4,5). **Classi di storia senza voce**
  apposta: prima della lotta parlano come `SP_NAME_*` (tema), una voce le
  farebbe cambiare colore a metà dialogo. Pokégear (pal 14) invariato.

## Righe di sistema: `speakeroff` / `speakeron`

Bool, non contatore. Già in `EventScript_ObtainedItem`, `Std_ReceivedItem`,
`Std_RegisteredInMatchCall`, `asknickname`, `Common_EventScript_ShowBagIsFull`
(qui senza `speakeron`: lo script finisce subito). Un "PLAYER received X" o
"Registered ELM" scritto **dentro uno script di mappa** prende il nome del
parlante: va chiuso fra `speakeroff`/`speakeron` (fatto per
`NewBarkTown_Lab_Text_RegisteredElm`, review di #203). Comuni (fase 6):
`Common_EventScript_RecieveMon*`/`ReceiveMonPC` ("received X!" e fanfara;
`speakeron` **prima** di `asknickname`), `Common_EventScript_TransferredToPC`,
premi e punti della Frontiera, simboli, "registered".
- **Trappola del bool**: un `speakeron` dentro un blocco `speakeroff` (per
  esempio uno script comune chiamato in mezzo) lo riapre per le righe dopo.
  Prima di avvolgere una riga controlla che non ci sia già un blocco attorno
  (`obtain_item.inc`).

## Trappole

- **Residui noti** (nessuna targhetta, come prima): Kimono nei trigger di
  Ilex, Violet, Sotterraneo, Cancello della Via Vittoria, Route 49 e New
  Sinjoh (quale delle otto non è scritto); Bridget e la moglie di Chuck
  (trigger senza costante); cartelli.
- Molti testi HnS hanno il nome **nel testo** ("TUSCANY: …", "ELM: …"): con
  la targhetta va tolto il prefisso (fasi 3-4).
- `pokenavcall` usa `TrySpawnAndShowNamebox(gSpeakerName)`, non il
  risolutore: il fallback sulla conversazione non vale nelle chiamate.
