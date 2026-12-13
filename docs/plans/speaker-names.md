# Piano: targhette del nome ovunque

**Stato (13/12): scritto, nessuna fase fatta. Branch: `plan/speaker-names`.
Va fatto dopo la fase 2 di [`ui-theme.md`](ui-theme.md) (la targhetta prende
i colori del tema) o in parallelo, se si accetta che la targhetta resti del
colore di oggi fino a quella fase.**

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

## 6. Scartato, e perché

- **`setspeaker` scritto a mano su tutte le 10.848 righe**: troppo lavoro e
  ogni mappa nuova lo dimenticherebbe; l'aggancio automatico copre i
  passanti, la mano solo i personaggi con nome.
- **Classe + nome per gli allenatori**: scelta D3.
