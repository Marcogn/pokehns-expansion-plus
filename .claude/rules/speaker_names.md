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

Piano: `docs/plans/speaker-names.md`. Questa regola la completa la fase 5.

## Chi decide il nome di una riga (`SpeakerName_ResolveForMessage`)

Per ogni messaggio di campo (`ExpandStringAndStartDrawFieldMessage`), in ordine:
1. `speakeroff` attivo → nessuna targhetta;
2. `gSpeakerName` (nome della box: `setspeaker`, intro di un allenatore);
3. `sScriptSpeaker`, il parlante **della conversazione**.

- **`gSpeakerName` muore con la box**: `DestroyNamebox` lo azzera a ogni
  `closemessage`/`release`. Per questo esiste `sScriptSpeaker`, che dura fino
  alla fine dello script (`ScriptContext_RunScript` → `SpeakerName_ResetForScript`)
  ed è azzerato all'inizio di ogni script (`ScriptContext_SetupScript`).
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

## Tabella dei ruoli (generata)

`src/data/speaker_roles.h` non si edita: si cambia `ROLES`/`NO_PLATE` in
`tools/gen_speaker_roles.py` e si rilancia (CI: `--check`). Un aspetto nuovo
usato da un NPC con script fa fallire lo script finché non è classificato;
un ruolo oltre 64 px (FONT_SMALL) idem. Personaggi con nome ma aspetto
generico (Earl, Tuscany) mostrano il ruolo finché non hanno `setspeaker`.

## Righe di sistema: `speakeroff` / `speakeron`

Bool, non contatore. Già in `EventScript_ObtainedItem`, `Std_ReceivedItem`,
`Std_RegisteredInMatchCall`, `asknickname`, `Common_EventScript_ShowBagIsFull`
(qui senza `speakeron`: lo script finisce subito). Un "PLAYER received X" o
"Registered ELM" scritto **dentro uno script di mappa** prende il nome del
parlante: va chiuso fra `speakeroff`/`speakeron` (fatto per
`NewBarkTown_Lab_Text_RegisteredElm`, review di #203).

## Trappole

- Molti testi HnS hanno il nome **nel testo** ("TUSCANY: …", "ELM: …"): con
  la targhetta va tolto il prefisso (fasi 3-4).
- `pokenavcall` usa `TrySpawnAndShowNamebox(gSpeakerName)`, non il
  risolutore: il fallback sulla conversazione non vale nelle chiamate.
