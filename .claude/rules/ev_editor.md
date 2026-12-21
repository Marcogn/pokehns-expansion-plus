---
paths:
  - "src/ui_stat_editor.c"
  - "include/ui_stat_editor.h"
  - "data/maps/SaffronCity_hns/scripts.inc"
---

# Editor di IV ed EV (piano `ev-editor`)

Piano, decisioni (D1-D10) e verifiche: `docs/plans/ev-editor.md`. Sorgente:
Team Aqua's Hideout (`sandbox`, `969279d`) + salto di 10 di Legacy Enhanced
(`e967f8b`); crediti in testa a `src/ui_stat_editor.c`.

## Come si apre

- `special OpenStatEditor` + `waitstate`: `VAR_0x8004` = slot (da
  `ChoosePartyMon`), `VAR_0x8005` = bit `STAT_EDITOR_LOCK_IVS` (1 = `TRUE`,
  modo **solo EV**, D6) e `STAT_EDITOR_LOCK_EVS` (2, modo **solo IV**)
  (`include/ui_stat_editor.h`). Colonna bloccata = grigia, cursore escluso.
  Dissolvenza, schermata, ritorno con `CB2_ReturnToField` +
  `FieldCB_ContinueScriptHandleMusic` (come il ricorda mosse).
- Uno slot vuoto o un **Uovo** non si rifiuta: si passa al primo Pokémon
  modificabile. Il rifiuto con messaggio è compito dello script.
- **Il Tizio** (`SaffronCity_EventScript_HyperRoute`, `data/maps/SaffronCity_hns/scripts.inc`):
  `Hyper_GetState` (`src/side_quests.c`) → `HYPER_STATE_*`; `ChoosePartyMon` →
  `Hyper_TryUnlockIvs` → `Hyper_PrepareEditor` (VAR_RESULT `HYPER_EDITOR_*`;
  scrive `VAR_0x8005`) → `OpenStatEditor` + `waitstate`. Flag
  `FLAG_SQ_HYPER_PAID` 0x4D4 e `_IV_UNLOCKED` 0x4D5 (`flags_hns.h`).
- Da debug: `Party → Edit Pokemon → Stat Editor / Stat Editor (EVs) /
  Hyper Train All` (`data/scripts/debug.inc`, stesso percorso del Tizio).

## Fatti

- **Nessuna grafica**: solo BG0, colore di fondo (pal 0 entry 0), finestre
  con la cornice del giocatore (pal 14, tile 485), testo pal 15 =
  `std_menu.pal` + `ApplyUiThemeTextPalette`; entry 10-15 della pal 15 sono
  dello schermo (10 cella, 11 valore in modifica, 12 IV bloccati, 13-15
  barre). Con DEFAULT i ruoli vengono da `sDefaultRoles`, ricavati da
  `std_menu.pal`, cornice TYPE 1 e `sDarkTextColors`.
- Righe nell'ordine della summary, valori indicizzati per `STAT_*`
  (`sRowToStat`): `MON_DATA_HP_EV + stat` segue l'ordine HP, ATK, DEF,
  **SPEED**, SPATK, SPDEF, non quello mostrato.
- Tetti: `GetCellMax` = 31 per un IV; per un EV `min(MAX_PER_STAT_EVS,
  MAX_TOTAL_EVS - altri cinque)`.

## Trappole

- **PLAYER EVs = NO** (`tx_Challenges_NoEVs` e `FLAG_DEFEATED_RED` spento)
  blocca gli EV anche nell'editor (D10), come lotte (`pokemon.c:8052`) e
  vitamine (`party_menu.c:3228`). Con IV e EV entrambi bloccati il Tizio
  rifiuta (`Hyper_CanEditAnything` prima della scelta, `HYPER_EDITOR_LOCKED`
  dopo); con l'opzione IV attiva non vende nemmeno lo sblocco (stato PAY, niente
  "!"). Nel ramo tardivo il rifiuto è "non è Lv 100" (testo `WhoLateNoEvs`).
  Una nuova sfida che tocca IV o EV va controllata anche qui.
- Il modo solo EV scrive "IVs: PLAYER IVs" anche nel ramo tardivo (opzione
  Normale, IV ancora chiusi finché non si mostra un Lv 100): etichetta
  imprecisa, non corretta.
- Il punto esclamativo sul Tizio si aggiorna solo al cambio mappa
  (`side_quest_marks.c`): dopo aver accettato o pagato resta fino all'uscita.
- **Hyper Training = flag, non IV**: `CalculateMonStats` usa 31 se il flag è
  acceso. L'editor mostra l'IV effettivo (31, in blu) e, quando lo cambia,
  spegne il flag di quella statistica (D7).
- **PS**: `CalculateMonStats` conserva i PS persi solo se il massimo sale.
  `SetCellValue` li conserva sempre, ma **con minimo 1**: il sorgente
  arrivava a 0 e mandava KO un Pokémon in piedi. Un esausto resta a 0.
- I numeri si stampano su celle già riempite: colori con fondo
  `TEXT_COLOR_TRANSPARENT`, mai `FillWindowPixelBuffer` dopo la cella.
