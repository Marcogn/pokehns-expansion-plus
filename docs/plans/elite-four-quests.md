# Piano: missioni dei vecchi Superquattro

**Stato (11/12): piano scritto, nessuna fase fatta. **In coda**: l'utente
vuole prima [`story-quests.md`](story-quests.md), poi
[`open-issues-1.md`](open-issues-1.md), poi questo. Branch:
`plan/elite-four-quests` (lo crea la prima `/next-phase` se manca).**

Missioni nuove, non un port. Prima di toccare il codice leggere
`.claude/rules/quest_book.md`, la ricetta `/add-quest` e
`docs/plans/side-quests.md` §2 (D1, regola dei dialoghi).

## 1. Cosa si fa

Quattro missioni piccole, una per **Lorelei, Bruno, Agatha e Lance** (la
Lega di Kanto di Rosso/Blu), per onorarli. Si aprono dopo le 16 medaglie e
finiscono ognuna, separatamente, con una lotta contro di loro con la
squadra classica potenziata. Nel quest book vanno in fondo all'ordine di
storia (`story-quests.md`, D4-D5).

## 2. Decisioni prese

Risposte dell'utente (10-11/12).

| # | Decisione |
| --- | --- |
| D1 | **Aperte dopo le 16 medaglie**: soglia = `FLAG_BADGE16_GET` (Blue, stessa soglia della chiamata di Oak per il Monte Argento). |
| D2 | **Squadre "classiche potenziate"**: le specie della loro squadra di Rosso/Blu/FRLG (riferimento nel repo: `src/data/trainers_frlg.party`), con mosse, strumenti, nature e livelli da post-game. |
| D3 | **Non troppo grosse**: 2-3 passi ciascuna, l'ultimo è la lotta. |
| D4 | Testi e dialoghi: **regola D1 di `side-quests.md`** (la sessione propone in inglese, l'utente approva o riscrive). |

**Da decidere con l'utente nella fase 1** (prima del codice): luogo e
piccola trama di ognuno, premi, se Bruno e Lance (ancora in carica nella
Lega di HnS) si presentano come "rivincita con la squadra della vecchia
Lega". Proposta di partenza in §3.2.

## 3. Fatti verificati

### 3.1 Superquattro: cosa c'è già (11/12)

- Sprite in campo nella ROM: `OBJ_EVENT_GFX_LORELEI`, `OBJ_EVENT_GFX_AGATHA`
  (grafica FRLG, `include/constants/event_objects.h:328-330`, puntatori in
  `object_event_graphics_info_pointers.h:875-877`), `OBJ_EVENT_GFX_BRUNO_HNS`,
  `OBJ_EVENT_GFX_LANCE_HNS`. **Da guardare** se lo stile FRLG di Lorelei e
  Agatha stona accanto agli sprite HnS (render, CLAUDE.md §2).
- Ritratti in lotta: `TRAINER_PIC_FRONT_ELITE_FOUR_LORELEI_FRLG`,
  `..._AGATHA_FRLG` (`include/constants/trainers.h:154-156`, grafica in
  ROM); Bruno e Lance hanno i loro di HnS.
- Allenatori: `TRAINERS_COUNT_HNS` 676, `MAX_TRAINERS_COUNT_HNS` 864
  (`opponents_hns.h:708-709`): **4 id nuovi da 676** senza toccare il
  salvataggio. Da verificare che i flag "allenatore battuto" di quegli id
  siano a zero in un `.sav` vecchio (come fatto per i Rocket, 661+).
- Flag liberi e già a zero: **0x4D4-0x4FF** (44, `save.md`, passo 17).
- Bruno (`TRAINER_BRUNO_*_HNS`) e Lance (`TRAINER_LANCE_*_HNS`) sono
  ancora nella Lega di HnS, con rivincite `*_POSTOBC_HNS`.
- Mappe: HnS **non** ha le Isole Sevii (casa di Lorelei a Four Island in
  FRLG): niente mappe nuove, si usano mappe di Kanto/Johto esistenti.

### 3.2 Lore e proposta di partenza (da approvare in fase 1)

Fonte: Bulbapedia, [Agatha](https://bulbapedia.bulbagarden.net/wiki/Agatha)
e [History of the Pokémon world](https://bulbapedia.bulbagarden.net/wiki/History_of_the_Pok%C3%A9mon_world)
(letta il 11/12): dopo Rosso/Blu Lorelei torna a casa a Four Island e
Agatha lascia la Lega senza spiegazioni in gioco; l'unico indizio è una
vecchia foto **in casa di Kurt** con Agatha, Oak e Kurt giovani (da
verificare se la casa di Kurt in HnS la mostra). Bruno resta nella Lega,
Lance ne diventa il Campione.

| Chi | Luogo proposto | Trama corta (2-3 passi) |
| --- | --- | --- |
| Lorelei (Ghiaccio) | Isole Spumarine | in visita a Kanto; chiede di vedere qualcosa legato al ghiaccio dell'isola, poi la lotta |
| Bruno (Lotta) | Galleria Roccia o Dojo di Zafferanopoli | si allena "come ai tempi della vecchia Lega"; prova di forza, poi la lotta |
| Agatha (Spettro) | Lavandonia | aggancio dalla foto di Kurt; ricordi di Oak, poi la lotta |
| Lance (Drago) | Tana del Drago o Lago d'Ira | rivincita con la squadra di quando era nei Superquattro |
## 4. Spazio misurato

- **ROM**: 95,46 % al 11/12 (CI di `master` 5aaefb67, 1 523 052 byte
  liberi; ~852 KB alla soglia del 98 %). Quattro squadre e i testi: decine
  di KB al massimo; nessuno sprite nuovo previsto. **Da rimisurare** a
  inizio piano: prima arrivano gli altri due.
- **Salvataggio**: flag dalla riserva 0x4D4-0x4FF (stima 3-4 per missione)
  e i flag "battuto" dei 4 id nuovi (già nella tabella dei 864). Da
  ricontrollare che la riserva sia ancora libera dopo gli altri piani.

## 5. Fasi

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | **Progetto con l'utente** (niente codice): luogo, trama, premi, dialoghi (D4) e squadre (D2) di tutti e quattro; render degli sprite FRLG di Lorelei e Agatha accanto a uno HnS | **Sonnet 5.5** | §2 aggiornato con le scelte; dialoghi e squadre scritti nel piano; immagine dello sprite guardata |
| 2 | **Fondamenta + Lorelei e Agatha**: id allenatori 676-677, squadre, flag dalla riserva, `QUEST_E4_*` nel libro e nell'ordine di storia, script e NPC nelle mappe, punti esclamativi (`side_quest_marks.c`) | **Sonnet 5.5** | build verde; in emulatore con 16 medaglie (debug): missione bloccata prima, aperta dopo, lotta vinta → completata, premio una volta; un `.sav` vecchio legge i flag nuovi a zero |
| 3 | **Bruno e Lance** | **Sonnet 5.5** | come la 2 per i due nuovi; nessuna interferenza con le lotte della Lega di HnS (Bruno e Lance in Lega invariati) |
| 4 | **Documenti e revisione finale**: `CHANGELOG.md`, `quest_book.md`, FAQ; `/code-review` medio sull'intero diff; ROM consegnata | **Opus 5.5** | CI verde, ROM sotto il 98 %; le quattro missioni nel libro in tutti e due i temi col `.srm` dell'utente. **Serve il `.srm`** |

## 6. Scartato, e perché

- **Mappe nuove per Lorelei** (Four Island, Isole Sevii): spazio e lavoro
  sproporzionati per una missione piccola.
- **Nella stessa fase della storia**: separato su richiesta dell'utente
  (11/12), si fa dopo storia e issue.
