# Piano: cattura nell'overworld (stile Leggende Pokémon: Arceus)

**Stato (07/12): fasi 1-11 fatte (su `master`), fasi 12, 12b e 13 fatte (sul branch del piano); prossima: fase 14 (Sonnet 5.5). Branch: `plan/overworld-catch`** (fasi 12-14 si uniscono lì, poi una PR finale verso `master`: CLAUDE.md §10). Il diario completo delle fasi fatte (misure, prove, revisioni) è in [`docs/claude/overworld-catch-history.md`](../claude/overworld-catch-history.md): qui restano decisioni, formule, fasi e l'handoff.

Si appoggia agli OWE già in gioco: leggere prima
[`.claude/rules/overworld_encounters.md`](../../.claude/rules/overworld_encounters.md)
e, per i fatti del port, [`overworld-encounters.md`](overworld-encounters.md).

## 1. Cosa si fa

- **Lancio della Ball nell'overworld**: con **R** il giocatore lancia una Ball
  (o il suo Pokémon, che fa partire la lotta) dritta davanti a sé; se sulla linea c'è un Pokémon selvatico visibile (OWE)
  si tenta la cattura senza entrare in lotta, con un'animazione vera (volo,
  Pokémon risucchiato, scosse, esito).
- **Toccare o farsi toccare** resta com'è: lotta classica.
- **Passo lento** (al posto del gattonare): **B tenuto + direzione**, ovunque,
  anche durante la ricerca DexNav (che oggi usa A tenuto).
- **Percezione migliore**: i Pokémon sentono il giocatore in base a quanto
  rumore fa (corsa, camminata, passo lento), lo vedono in un cono, non lo
  vedono attraverso gli ostacoli né quando è nell'erba alta.
- **Meno Pokémon visibili** e ricambio più lento.
- **Ball speciali meno care.** Niente crafting.
- **Pokémon alfa** (seconda parte, fasi 8-11): più grandi sulla mappa, sempre
  aggressivi, più forti all'inizio della lotta come i totem. Se sono troppo
  forti per le medaglie che hai **non si possono catturare**: si possono
  battere, ma conviene fuggire. Catturati restano alfa per sempre, con
  abilità nascosta, una mossa che la specie non ha salendo di livello e un
  segno nel riassunto.
- **Ricorda mosse a pagamento** per le mosse uovo e tutor, come in Soulgold
  (fase 7): così la mossa di un alfa resta speciale.

## 2. Decisioni prese

Risposte dell'utente (14/11):

| # | Decisione |
| --- | --- |
| D1 | **Comandi** (utente, 16/11; sostituisce la prima proposta "L lancia, A lento"): **R** lancia la Ball o il Pokémon scelto; **L premuto e rilasciato** passa da Ball a Pokémon e viceversa; **L tenuto + ←/→** scorre le Ball o i Pokémon disponibili (il giocatore non si muove mentre L è tenuto); **B tenuto** = passo lento. SELECT resta allo strumento registrato (premuto) e al secondo (tenuto 1 s). R in bici alterna ancora Mach e Acro. La scorciatoia R della ricerca DexNav **sparisce**; il DexNav si apre dal menu Start (icona DexNav, `src/strip_start_menu.c:192`). Mock del 16/11 approvati: modalità Ball e modalità Pokémon con L tenuto. |
| D17 | **Lancio del Pokémon**: in modalità Pokémon, R manda il Pokémon scelto contro il selvatico davanti e parte la lotta con **quel Pokémon in campo per primo** (solo per quella lotta). Scelta solo fra Pokémon non esausti e non uova. Nessun bonus di sorpresa nella prima versione. Senza bersaglio non succede niente. |
| D18 | **Pannello** (Ball o Pokémon scelto, quantità o livello, modalità) **in basso a sinistra** (utente, 16/11; nei mock era a destra): compare **mentre L è tenuto e per ~2 s** dopo un cambio o un lancio, poi sparisce; si nasconde quando si apre un messaggio o un menu. Segue il tema scuro senza codice in più se usa la cornice della palette 14 e il testo della 15, come il banner degli strumenti (`dark_ui.md`): da verificare in emulatore, fase 5. |
| D2 | **Probabilità**: formula normale della lotta a PS pieni, **×2 se il Pokémon non ha notato il giocatore**. Se la cattura fallisce il Pokémon si allerta: fugge o attacca secondo l'indole. |
| D3 | **Densità**: tetti **4 / 2 / 2** (erba / acqua / grotta), **Safari 3**; ricambio a tetto pieno da 240 a **480 frame**. |
| D4 | **Prezzi**: Poké/Great/Ultra restano 10/15/30. Net, Nest, Dive, Dusk, Timer, Repeat da 1000 e Luxury da **3000** (non 1000: `I_PRICE >= GEN_8`) a **100**; Heal da 300 a **50**. |

Scelte di progetto prese qui, **con un default**: l'utente può cambiarle prima
della fase che le realizza.

| # | Scelta | Default | Fase |
| --- | --- | --- | --- |
| P1 | Quale Ball parte | l'ultima lanciata (`gLastThrownBall`) se è in borsa, altrimenti la prima della tasca Ball; **L tenuto + ←/→** la cambia (D1) | 3, 5 |
| P22 | Andature e rumore (fase 2) | AUTORUN acceso (default delle partite nuove dal 16/11; prima era spento: v. §5.2): direzione sola = **corsa**, sentita a 5 caselle in ogni direzione; B tenuto = **lenta** (`PlayerWalkSlow`, il passo del DexNav), non sentita: conta solo la vista; bici = 5. La **camminata normale** (sentita a 2) esiste solo con AUTORUN spento (P20) | 2 |
| P23 | Forma del cono (fase 2) | oggi è un rettangolo 4×3 uguale per tutti (`CanAwareOWESeePlayer`, `src/wild_encounter_ow.c:2021`). Diventa un cono: larghezza 1 casella a distanza 1, 3 a distanza 2-3, 5 da 4 in poi, fino alla `viewDistance` del comportamento; la vista si ferma contro le caselle che bloccano il passaggio fra il Pokémon e il giocatore | 2 |
| P20 | AUTORUN spento | B tenuto resta la **corsa**, come oggi: senza corsa automatica il passo lento non c'è e la camminata normale si sente a 2 caselle | 2 |
| P21 | BUTTON MODE `L=A` | L vale A (`src/main.c:300`): niente cambio di modalità né scorrimento; R lancia comunque la Ball o il Pokémon già scelto | 3 |
| P2 | Gittata | 5 caselle in linea retta; si ferma al primo ostacolo o dislivello (D16: niente consumo) | 3 |
| P3 | Nuzlocke / One Type / Species Clause | le stesse regole della lotta: dove la cattura sarebbe bloccata la Ball non parte (messaggio); una cattura riuscita segna la zona. **Un lancio fallito non la segna** (utente, 17/11): col lancio conta solo la prima cattura riuscita, diversamente dalla lotta, dove qualunque esito consuma l'incontro. Scelta voluta, non un buco | 3 |
| P4 | Leggendari erranti e sciami | il lancio fallisce sempre e parte la lotta (i loro dati vivono fuori dall'oggetto) | 3 |
| P5 | Zona Safari, Gara Pigliamosche, Azienda Lotta | lancio **spento** nella prima versione | 3 |
| P6 | Esperienza alla cattura | nessuna (in lotta `B_EXP_CATCH` la dà: qui non c'è chi ha partecipato) | 3 |
| P7 | BUTTON MODE `L=A` | sostituita da P21 (il lancio ora è su R) | — |
| P8 | Squadra piena | va al PC come in lotta; box pieni: la Ball rimbalza. In raffica la squadra si può riempire a metà: il controllo è **all'impatto**, non al lancio, e così Nuzlocke e Species Clause (la prima cattura segna la zona, la seconda Ball rimbalza anche se era già in aria) | 3 |

Il ×2 di D2 è una scelta di bilanciamento **nostra**: non è un valore preso da
Leggende Arceus.

Seconda parte, risposte dell'utente (14/11, dopo la prima stesura):

| # | Decisione |
| --- | --- |
| D5 | **Mega fuori** dal gioco per ora: il limite di ROM non è un vincolo per questo piano. |
| D6 | **DexNav resta** (utente, 18/11, fase 6): cerca una specie, catene, nascosti, abilità e mosse; il lancio non lo sostituisce. |
| D7 | **Alfa troppo forte**: non catturabile (né in lotta né con il lancio), ma **si può battere e si può fuggire**. È tarato perché fuggire convenga. |
| D8 | **Alfa all'inizio della lotta**: aumento delle statistiche come i totem. |
| D9 | **Alfa catturato**: resta alfa per sempre (bit nel Pokémon salvato), **abilità nascosta garantita**, **una mossa speciale**, **segno nel riassunto**, **follower più grande**, missioni nel quest book. |
| D10 | **Ricorda mosse**: mosse uovo e tutor solo dopo aver pagato (o con eventi), preso da Soulgold. |
| D11 | Alfa e ricorda mosse **nello stesso piano**, in fasi dopo la cattura. |
| D12 | **Fino a 2 alfa per mappa**, e più frequenti di 1 su 50: con i tetti abbassati (D3) sarebbero troppo rari. |
| D13 | **Missione a livelli**: cattura **1 / 5 / 10 / 30** alfa, con premi crescenti. |
| D15 | **Raffica**: fino a **3 Ball in aria**, intervallo minimo ~½ s fra due lanci, il giocatore resta libero di muoversi. Esito **deciso all'impatto** (Pokémon creato e consegnato subito); le scosse sono solo animazione. Banner **in coda**, uno dopo l'altro; soprannomi chiesti **alla fine** della raffica. Se un Pokémon uscito ti carica e parte la lotta, le catture già decise restano. |
| D16 | **Consumo**: la Ball si consuma solo se colpisce un Pokémon; a vuoto (5 caselle e cade) o contro NPC/muro/cartello torna in borsa. Verso il follower non parte. |
| D14 | **Banner di cattura**: il riquadro in alto degli strumenti ottenuti, con l'icona del Pokémon al posto dell'icona dello strumento, "You caught XXX♂!" e sotto "It was added to your party." o "It was sent to the PC.", con una **fanfara breve**. Prototipo approvato in emulatore il 14/11 (§3). |

Terza parte, risposte dell'utente (18-20/11, dal documento
[Riordino Impostazioni e Sfide](https://claude.ai/artifact/7mFewnXGQH3VQCdSL1afTK),
che tiene la destinazione di ogni voce; le fasi lo rileggono, non lo copiano):

| # | Decisione |
| --- | --- |
| D19 | **Menu riordinati**: Impostazioni in 4 schede (GENERALE, MAPPA, LOTTA, SUONO: la MAIN di oggi ha 20 voci su 20), Sfide in 5 (MODALITÀ con dentro FEATURES, RANDOMIZER, NUZLOCKE, DIFFICOLTÀ, SFIDE). EASY CATCH e LEVEL SCALING vanno in Sfide · DIFFICOLTÀ; CLOCK TYPE e ALT SHINY in Impostazioni · GENERALE; il resto voce per voce nel documento. Spostare una voce non tocca il salvataggio. |
| D20 | **OVERWORLD CATCH** (Impostazioni · MAPPA, ON/OFF, default ON). Spenta: tetti 6/3/3 e ricambio a 240 frame, niente passo lento né udito e cono (B corre), R avvia la ricerca DexNav, L senza pannello; **i prezzi restano**. Gli alfa (fasi 12-14) esistono solo col lancio acceso. |
| D21 | **ARCEUS FORMULAS** (Impostazioni · LOTTA, OFF/ON, default OFF): **una voce sola** per le statistiche di Leggende Arceus (ogni Pokémon, ricalcolate al cambio) e la sua formula di cattura **solo nell'overworld** (in lotta resta quella di oggi); viaggiano insieme (utente, 20/11). Con loro la **formula del danno** di Arceus, se no le prime lotte durano 3-4 volte di più. Livelli d'impegno **derivati** da IV ed EV (niente dati nuovi nel Pokémon); le sfide su IV/EV restano e agiscono tramite i livelli. Il 20/11: **un tasso di cattura unico, 135, per tutte le specie** (la differenza la fanno la Ball del tipo, il livello e il comportamento); **leggendari e misteriosi tengono il loro tasso del gioco**; i **roamer restano come oggi** (R avvia la lotta, dove provano a fuggire), **rango del giocatore = 8 medaglie di Johto + Campione di Johto (0-9)**, colpo alle spalle come in Arceus (colpito da dietro). Ball: Poké/Great/Ultra coi valori di Arceus, le altre col loro effetto × 0,75 (il ×4 per tipo delle Ball di Kurt prende il posto dei tassi per specie); stadi delle statistiche del gioco (§3, documento [Formule di Arceus: scelte](https://claude.ai/artifact/3AR9iBxCBwF5N6RMHweHot), chiuso). Il 21/11: stadi, abilità e strumenti agiscono sul **danno finale** (come AtkMod/DefMod di Arceus), Adattabilità 1,5. |
| D22 | **Salvataggio**: 2 bit, con il passo `saveVersion < 15` che li azzera. **`unusedTrainerCatchBit` non è libero**: vale 1 nel `.sav` dell'utente (slot 0 e 1, letto il 20/11); nessun codice di oggi lo scrive. (Fase 8: quel `.sav` è a `saveVersion` 8, scritto da PLUS.2-5, e il bit a 1 è TRAINER CATCH acceso; il passo 9 non ci era mai passato.) Il secondo bit in coda a SaveBlock3 (20 byte liberi; `autoRun` ha 7 bit a zero nello stesso `.sav`, alternativa). OVERWORLD CATCH salvata invertita (0 = accesa). |

Quarta parte, roster degli alfa (utente, 05/12, prima della fase 12):

| # | Decisione |
| --- | --- |
| D23 | **Roster per mappa** (05-06/12): ogni mappa ha un roster di **0-3 specie** scelte insieme, e **al massimo un alfa** presente (sostituisce "fino a 2" di D12 e il "qualsiasi specie" di P9). Regole scelte dall'utente: **(1)** il tiro di P9 resta su ogni Pokémon generato e, se riesce, **la specie viene presa dal roster** (non serve che sia quella generata); **(2)** il roster **può avere specie fuori tabella** (evoluzioni: Tyranitar, Rhyperior, Gengar…); **(3)** l'alfa **rispetta l'orario** della tabella; **(4)** **un alfa per piano**: ogni mappa conta da sola. Le scelte, rifinite con l'utente per la varietà (199 specie in 127 famiglie, nessuna oltre 5 mappe), sono congelate in [`alpha-roster/roster.json`](alpha-roster/roster.json): **123 mappe, 107 con un alfa**, 17 specie fuori tabella. **La fase 12 legge quel file**, non la pagina ([Roster degli alfa](https://claude.ai/artifact/XstwiYjQqVnynkhwHGhZ83)); se l'utente cambia la pagina, si riesporta con `export_roster.py` ([README](alpha-roster/README.md)). |

Default della seconda parte, cambiabili prima della fase:

| # | Scelta | Default | Fase |
| --- | --- | --- | --- |
| P9 | Quanti alfa | **1 su 20** Pokémon generati, **al massimo 1 per mappa e solo dal roster** (D23, era 2 per D12); **può essere shiny** (utente, 06/12, come in Leggende Arceus; prima: mai shiny e alfa insieme); niente alfa in Safari, Gara, Azienda Lotta, acqua (lo sprite da nuoto non scala). Conto: a tetto pieno nasce un Pokémon ogni 480 frame (8 s, D3), cioè 7,5 al minuto: con 1 su 20 un alfa ogni ~2,7 minuti d'erba, con 1 su 50 ogni ~6,7. La fase 12 lo misura in frame e lo ritocca | 12 |
| P22 | Quale specie del roster | (confermati P22-P24 dall'utente, 06/12) a caso con **lo stesso peso**, fra quelle del roster **disponibili all'ora corrente** (D23-3); nessuna disponibile = niente alfa a quel tiro, senza ritirare. Una specie fuori tabella non ha orario: è sempre disponibile | 12 |
| P23 | Livello di una specie fuori tabella | come le altre: livello tirato dalla tabella della mappa + 10 (P10) | 12 |
| P24 | Dopo l'alfa | battuto, catturato o fuggito dalla lotta: **niente altro alfa su quella mappa finché non la lasci** ("al massimo uno" vale per la visita, non solo per l'istante) | 12 |
| P17 | Premi della missione (D13) | 1 alfa: 10 Ultra Ball; 5: **da scegliere** (l'Ability Patch si compra già a Violet, `src/shop.c:1000`: non è un premio); 10: Shiny Charm (funziona, `src/pokemon.c:3249`, e nelle mappe di HnS non si ottiene altrove); 30: Master Ball. Si ritirano da un NPC, come lo scienziato di TcloneR (chi e dove: fase 14) | 14 |
| P10 | Livello | quello tirato dalla tabella (già scalato) **+ 10**, senza il tetto `B_WILD_SCALING_MAX_ABOVE_TABLE` | 12 |
| P11 | "Troppo forte" | (utente, 06/12; prima: livello sopra il tetto) un alfa si cattura se il suo livello è ≤ `GetLevelScalingCap()` + K, con K per medaglie (contate come per la vista, P12): **0-3 → 0, 4-6 → 8, 7-8 → 12; da Campione di Johto (`FLAG_IS_CHAMPION`) sempre**. Il tetto è quello delle medaglie anche con LEVEL CAP spento (`src/caps.c`). Idea: all'inizio si fugge (cattura respinta, lotta troppo dura), poi gli alfa diventano appetibili ma restano sfide; Kanto, dopo la Lega, è la regione dove raccoglierli. K ≥ 8 da metà gioco perché con LEVEL SCALING acceso l'alfa esce a circa tetto + 6..8 | 13 |
| P12 | Comportamento | sempre aggressivo, non sparisce finché sei sulla mappa (come gli shiny). **Vista, udito e raggio della caccia insieme, per medaglie** (utente, 06/12: all'inizio si fugge facilmente): 0-3 medaglie 2 caselle, 4-6 4, 7 o più 7 (contate tutte e 16) | 12 |
| P25 | Alfa in acqua | (utente, 06/12; prima P9 li escludeva) **sì, con un roster d'acqua separato** di 0-3 specie per mappa, scelte fra surf, **pesca** (le 13 specie solo da pesca hanno tutte uno sprite da nuoto; Magikarp non ne ha, ma è già nelle tabelle surf) e fuori tabella; **un alfa d'acqua e uno di terra contano separati** (uno per tipo per visita). Livello dal surf + 10, comportamento come a terra. Lo sprite da nuoto va ingrandito anche lui | 12b |
| P13 | Aumento in lotta | +1 a Attacco, Difesa, Att. Sp., Dif. Sp., Velocità, col messaggio dei totem | 13 |
| P14 | Mossa speciale | una mossa uovo della specie a caso, altrimenti una mossa tutor, altrimenti nessuna; sostituisce l'ultima | 13 |
| P15 | Lancio su un alfa troppo forte | la Ball rimbalza **e non si consuma**, con un messaggio; l'alfa ti nota | 13 |
| P18 | Dopo il banner | soprannome chiesto come in lotta (rispetta `skipNicknamePrompt` e il soprannome obbligatorio della Nuzlocke); **niente** pagina del Pokédex | 3 |
| P19 | Fanfara | `MUS_HG_OBTAIN_EGG` (`FANFARE_HG_OBTAIN_EGG`, 131 frame, ~2 s, "hai ricevuto un Pokémon"); il banner si chiude con A o B solo a fanfara finita | 3 |
| P16 | Ricorda mosse MT | restano **sempre** disponibili (D10 parla solo di uovo e tutor; in SG le MT sono spente) | 7 |

## 3. Formule di Arceus (fonti e scelte)

Fonti: Bulbapedia, sezioni "Pokémon Legends: Arceus" di
[Stat](https://bulbapedia.bulbagarden.net/wiki/Stat),
[Catch rate](https://bulbapedia.bulbagarden.net/wiki/Catch_rate) e
[Damage](https://bulbapedia.bulbagarden.net/wiki/Damage) (screenshot
dell'utente del 20/11: da qui rispondono 403), controllate su
[PKHeX](https://github.com/kwsch/PKHeX) (`PA8.cs`, `IGanbaru.cs`), che replica
il codice del gioco. Implementazione e trappole: `.claude/rules/arceus.md`.
Misure e dati scartati: `docs/claude/overworld-catch-history.md`.

**Statistiche**: PS = ⌊(L/100 + 1) × B + L⌋ + ELB; altra = ⌊⌊(L/50 + 1) ×
B / 1,5⌋ × N⌋ + ELB; ELB = round((√B × m + L) / 2,5); m per impegno 0-10: 0,
2, 3, 4, 7, 8, 9, 14, 15, 16, 25. Impegno = base dagli IV (≥ 20 → 1, ≥ 26 →
2, 31 → 3) + `EV × 7 / 252`, massimo 10 (utente, 21/11). Controllo: base
120, Lv 100, impegno 10 → PS 490, altra 390.

**Cattura** (solo col lancio): a = (0,75 × tasso) + 30 × (rango + (3·PSmax −
2·PS)/(3·PSmax) × stato × Ball × comportamento × alle spalle); rango =
rango_giocatore − rango_Pokémon + 1, fra −5 e 0; rango_Pokémon = ⌊(L − 1)/10
+ 1⌋, **+4 se alfa** (fase 13), max 10. P(cattura) = a/255; a < 0
impossibile. Scelte del 20/11: tasso unico **135** (leggendari e misteriosi
col loro), rango del giocatore = medaglie di Johto + Campione (0-9),
comportamento 2 (non notato) o 1, colpo alle spalle ×1,75; Ball: Poké/Great/
Ultra 0,75/1,5/2,25, le altre col loro effetto × 0,75, Master/Beast/Safari/
Sport invariate. Roamer invariati (R avvia la lotta).

**Danno**: base = ((100 + A + 15 × L) × P / (D + 50)) / 5 con A e D
**grezzi**, e il numeratore × finale/grezzo dell'Attacco × grezzo/finale
della Difesa prima delle divisioni (stadi ±6 del gioco, abilità, strumenti,
bonus medaglia: pesano come nella classica, come AtkMod/DefMod di Arceus;
deciso il 21/11). Senza modificatori è la formula troncata a ogni passo.
STAB 1,25 (Adattabilità 1,5, utente 21/11), doppia debolezza ×2,5, doppia
resistenza ×0,4; brutto colpo, meteo, scottatura del gioco.

**Inizio gioco** (utente, 21/11): le pozioni curano come in Arceus (Pozione
60, Superpozione 100, Iperpozione 150; Serebii e Bulbapedia), perché i PS
sono più che raddoppiati; il danno dei Pokémon **selvatici** è ×0,6 / 0,75 /
0,9 con 0 / 1 / 2 medaglie di Johto, pieno dalla terza (allenatori e
giocatore mai).

## 4. Spazio

ROM 95,26% dopo la fase 12 (errore CI al 99,5%); SaveBlock3 96 B su 116;
VRAM sprite nel caso peggiore 622 tile e 10 palette su 1024 e 16 (fase 4).

## 5. Fasi

Una fase per sessione (`/next-phase overworld-catch`).

| # | Fase | Modello | Cancello per passare oltre |
| --- | --- | --- | --- |
| 1 | Densità e prezzi (D3, D4) | Sonnet 5.5 | fatto (§5.1) |
| 2 | Passo lento e percezione | Opus 5.5 | fatto (§5.2) |
| 3 | Nucleo della cattura e banner | Fable 5.2 | fatto (§5.3) |
| 4 | Animazione del lancio | Fable 5.2 | fatto su Opus (§5.4) |
| 5 | Pannello e documentazione | Sonnet 5.5 | fatto (§5.5) |
| 6 | Revisione della prima parte | Opus 5.5 | fatto (§5.6) |
| 7 | Ricorda mosse a pagamento (D10) | Sonnet 5.5 | fatto (§5.7) |
| 8 | Menu e salvataggio 15 (D19, D22) | Opus 5.5 | fatto (§5.8) |
| 9 | Interruttore OVERWORLD CATCH e Ball nei Mart (D20) | Opus 5.5 | fatto (§5.9) |
| 10 | ARCEUS FORMULAS: statistiche e cattura (D21) | Opus 5.5 | fatto (§5.10) |
| 11 | ARCEUS FORMULAS: danno e bilanciamento (D21) | Opus 5.5 | fatto (§5.11) |
| 12 | **Alfa sulla mappa** (fatto, §5.12): generatore `tools/alpha_roster.py` da `alpha-roster/roster.json` a una tabella per `MAP_*_HNS` (come `tools/owe_temperaments.py`), bit `alpha` nell'oggetto, tiro P9 con specie dal roster (D23, P22-P24), livello P10, comportamento P12, **prototipo dello sprite più grande** (se non regge: un'aura o un'icona sopra la testa, e lo si scrive) | **Opus 5.5** | build verde; con il debug che forza l'alfa: compare uno per mappa e **solo di una specie del roster** (anche fuori tabella: Tyranitar al Monte Argento 3F), nessuno sulla Via Gelata B4F, ti insegue, non sparisce, dopo la lotta non ne nasce un altro finché resti sulla mappa; sprite guardato su erba, in grotta, accanto ad altri OWE; tile e matrici affini misurate; un salvataggio vecchio carica senza alfa fantasma. `.srm` non necessario |
| 13 | **Alfa in lotta e catturato** (fatto, §5.13): aumento P13, blocco della cattura in lotta e col lancio (D7, P11, P15), bit nel Pokémon salvato con `MON_DATA_IS_ALPHA`, abilità nascosta e mossa P14 alla nascita | **Opus 5.5** | build verde; un alfa sopra il tetto respinge la Ball in lotta e nell'overworld (Ball non consumata), si batte e si fugge; uno sotto il tetto si cattura e **in squadra, dopo salvataggio e ricarica e passaggio nel PC, è ancora alfa** con abilità e mossa giuste; un Pokémon del salvataggio vecchio legge non-alfa e il checksum regge. **Serve il `.srm`** |
| 14 | **Alfa visibile e missione**: segno nel riassunto (tutti e due i temi), follower più grande se la fase 12 l'ha reso possibile, **missione a livelli 1/5/10/30** sul modello di TcloneR (contatore, premi P17, NPC che li consegna, sottomissioni nel quest book, `/add-quest`) | **Sonnet 5.5** | screenshot del riassunto chiaro e scuro con indici contati sui `.4bpp`; follower guardato; con il contatore portato a 0, 1, 5, 10, 30 via debug: stato e "NEW" giusti nel libro, ogni premio ritirato una sola volta; le due var nuove a zero nel `.srm` dell'utente prima della modifica. **Serve il `.srm`** |
| 15 | **Revisione finale e documentazione**: `/code-review` medio sul diff delle fasi 7-14, CHANGELOG (con l'avviso del ricorda mosse), regole, report SG (la fase 7 è un port), ROM consegnata | **Opus 5.5** | build e CI verdi, punti aperti chiusi o motivati. **Serve il `.srm`** |

### 5.1 Fase 1, com'è stata fatta (16/11)

- Tetti 4/2/2, Safari 3, ricambio 480 frame, prezzi delle Ball. Misurato in
  frame su Route 29.

### 5.2 Fase 2, com'è stata fatta (16/11)

- Passo lento su B (anche nella ricerca DexNav), udito per andatura, cono di
  vista con ostacoli ed erba alta, `IsOWEAwareOfPlayer()`.

### 5.3 Fase 3, com'è stata fatta (17/11)

- Lancio con R/L (D1), Pokémon lanciato (D17), esito all'impatto e raffica
  (D15), formula condivisa con la lotta, blocchi P3-P8, banner con fanfara.

### 5.4 Fase 4, com'è stata fatta (17/11)

- Animazione: posa, arco, risucchio, scosse, fino a 3 Ball insieme.

### 5.5 Fase 5, com'è stata fatta (17/11)

- Pannello in basso a sinistra (solo testo), regola `overworld_catch.md`,
  CHANGELOG, README.

### 5.6 Fase 6, com'è stata fatta (18/11)

- `/code-review` delle fasi 1-5: 7 correzioni. DexNav resta (D6).

### 5.7 Fase 7, com'è stata fatta (20/11)

- Ricorda mosse uovo/tutor a pagamento: Egg Move Master a Blackthorn,
  Tutor Move Master a Olivine (House3, confermato dall'utente il 21/11).

### 5.8 Fase 8, com'è stata fatta (20/11)

- Opzioni in 4 schede, Sfide in 5, OVERWORLD CATCH e ARCEUS FORMULAS,
  `SAVE_VERSION` 15 provato col `.sav` dell'utente.

### 5.9 Fase 9, com'è stata fatta (20/11)

- OVERWORLD CATCH spenta = gioco di prima salvo i prezzi; Ball speciali nei
  Mart per medaglie.

### 5.10 Fase 10, com'è stata fatta (21/11)

- Statistiche di Arceus (36 su 36 uguali al riferimento PKHeX), squadra e PC
  ricalcolati al cambio, cattura di Arceus col lancio.

### 5.11 Fase 11, com'è stata fatta (21/11)

- **Danno di Arceus** con stadi, abilità e strumenti applicati al danno
  finale (§3): così +2 stadi raddoppiano il danno come nella classica (prima
  davano +15%). Adattabilità 1,5. Verificato in mGBA con una ROM
  strumentata contro un riferimento scritto da Bulbapedia: doppia
  resistenza, doppia debolezza, neutro, Att. Sp. +2, Dif. Sp. +2, bonus
  medaglia, opzione spenta; allenatore scalato con BST EQUALIZER e sfide
  IV/EV fino alla fine della lotta. ROM 95,13%.
- **Colpi per KO** (IV 15, EV 0, natura neutra, danno minimo-massimo; nessun
  modificatore):

| Fase | Attaccante → difensore | Mossa | Classica: PS, danno, colpi | Arceus: PS, danno, colpi |
| --- | --- | --- | --- | --- |
| inizio | Cyndaquil Lv 6 → Pidgey Lv 4 | Ember 40 STAB | 17, 7-10, **2-3** | 47, 25-30, **2** |
| inizio | Pidgey Lv 4 → Cyndaquil Lv 6 | Tackle 40 | 21, 2-3, **7-11** | 49, 15-18, **3-4** |
| inizio | Chikorita Lv 8 → Rattata Lv 6 | Tackle 40 | 20, 5-7, **3-4** | 39, 22-26, **2** |
| inizio | Rattata Lv 6 → Chikorita Lv 8 | Tackle 40 STAB | 26, 4-6, **5-7** | 59, 19-22, **3-4** |
| inizio | Totodile Lv 10 → Pidgeotto Lv 9 | Water Gun 40 STAB | 31, 7-9, **4-5** | 81, 25-30, **3-4** |
| inizio | Pidgeotto Lv 9 → Totodile Lv 10 | Gust 40 STAB | 31, 6-7, **5-6** | 69, 25-30, **3** |
| metà | Quilava Lv 22 → Miltank Lv 20 | Flame Wheel 60 STAB | 71, 12-15, **5-6** | 142, 40-47, **4** |
| metà | Miltank Lv 20 → Quilava Lv 22 | Stomp 65 STAB | 60, 21-25, **3** | 101, 56-67, **2** |
| metà | Croconaw Lv 28 → Haunter Lv 27 | Bite 60 ×2 | 65, 44-54, **2** | 95, 114-136, **1** |
| metà | Bayleef Lv 30 → Graveler Lv 28 | Razor Leaf 55 STAB ×4 | 73, 52-64, **2** | 109, 100-117, **1-2** |
| metà | Skarmory Lv 36 → Typhlosion Lv 38 | Steel Wing 70 STAB ×0,5 | 112, 15-18, **7-8** | 160, 35-41, **4-5** |

  Le lotte si accorciano dalle due parti; all'inizio pesano soprattutto i
  colpi subiti (la Difesa conta poco, `D + 50`, il livello molto, `15 × L`).
- **Inizio gioco** (§3, utente 21/11): pozioni di Arceus e selvatici ridotti
  fino alla terza medaglia. Con la riduzione Pidgey → Cyndaquil va da 3-4 a
  5-6 colpi, Rattata → Chikorita da 3-4 a 5-6; una Pozione su Cyndaquil Lv 6
  (49 PS) lo cura di nuovo tutto (prima 20). Verificato in mGBA:
  descrizioni 60/100/150 in borsa, Pozione +60 fuori e dentro la lotta (+20 a
  opzione spenta), colpo selvatico con 0 medaglie ×0,6 (Fury Attack 11 → 7 →
  6), allenatore con 0 medaglie e giocatore ×1.

**Handoff per la fase 12 (Opus 5.5)**
- Roster: `docs/plans/alpha-roster/roster.json` (D23). Id delle mappe senza
  `MAP_` e `_HNS`; specie senza `SPECIES_`; lista vuota = nessun alfa; una
  mappa con incontri a terra che **non** è nel file (Safari, Gara) = nessun
  alfa. Il generatore deve fallire su una specie o una mappa sconosciuta.
- **VRAM**: con `OW_GFX_COMPRESS` ogni oggetto tiene il suo foglio intero, e
  una specie fuori tabella è un foglio che sulla mappa non c'era (CLAUDE.md
  §6). Misurare le tile libere almeno su Monte Argento 3F (Tyranitar),
  Via della Vittoria B2F (Rhyperior) e Torre Latta 9F (Gengar), con lo sprite
  ingrandito; se non c'è posto l'alfa non nasce, non si blocca nulla.
- Gli sprite overworld delle 17 specie fuori tabella esistono
  (`OVERWORLD(` nelle loro voci di `gen_N_families.h`, controllato il 06/12).
- La fase 12 non tocca le formule. Con l'opzione accesa un alfa (+10
  livelli, P10) picchia forte (`15 × L` nel danno): da ricordare per P13
  nella fase 13.
- Banco di prova del danno: struct in EWRAM scritta da
  `DoMoveDamageCalcVars` quando `ctx->randomFactor` (potenza, A e D grezzi e
  finali, base, tiro, danno); il client RAM e il riferimento Python vanno
  riscritti a ogni container (`docs/claude/emulator.md`).
- Confermato dall'utente (21/11): nella ricerca DexNav B resta il passo lento
  anche a cattura spenta; il Mart di Cherrygrove vende le Ball solo dopo il
  rifornimento della storia; Tutor Move Master in House3 di Olivine. Nessuna
  domanda aperta fuori dagli alfa: punto di release 2.0.6.PLUS.12.

### 5.12 Fase 12, com'è stata fatta (06/12)

- **Roster**: `tools/alpha_roster.py` → `src/data/pokemon/owe_alpha_roster.h`
  (107 mappe con alfa, 16 vuote); fallisce su mappa o specie sconosciuta
  (provato con `PIDGEYY` e `ROUTE999`).
- **Oggetto**: bit `alpha` al posto di `padding` (`global.fieldmap.h`),
  `IsOWEAlpha()`. **Tiro** `TryMakeOWEAlpha` dopo `SetSpeciesInfoForOWE`:
  P9 (1 su 20, uno per volta e uno per visita, P24), P22 (orario della
  tabella, fuori tabella sempre), P10 (+10), P12 (caccia, vista e raggio 7,
  non sparisce). Debug: `Flags & Vars → Toggle Force Alpha` (EWRAM).
- **Sprite 1,5×**: matrice OAM propria in doppia dimensione, sottosprite
  spenti, alzato di un quarto, specchio a est nella matrice; applicato in
  `OverworldBasic` prima di `BuildOamBuffer`. **Regge**: niente aura né
  icona. Trucchi e trappole: `.claude/rules/alpha.md`.
- **Bug trovato in emulatore**: `UpdateOWESwimSprites` rimetteva
  `affineMode` a OFF a ogni frame per ogni OWE a terra; l'alfa prendeva una
  matrice nuova a ogni frame e in pochi secondi le 32 erano finite. Ora
  annulla solo l'ERASE del nuoto.
- **Verificato in mGBA** (ROM di prova con teletrasporto e congelamento in
  RAM, poi tolti; diario in `docs/claude/overworld-catch-history.md`):
  - Percorso 29 di giorno: alfa Pidgey, Hoppip, Rattata (Lv 12-13 su
    tabella 2-3), grandi accanto agli OWE normali, nell'erba alta; mi sente
    correre, mi insegue e parte la lotta (Hoppip Lv 12). Dopo la fuga, con
    Force Alpha acceso, una decina di spawn e **nessun alfa**; stesso esito
    dopo un teletrasporto sulla stessa mappa; uscito (New Bark) e rientrato,
    un alfa nuovo.
  - Di notte (`faketime` 23:00) sul Percorso 29: **6 alfa su 6 Rattata**
    (Pidgey e Hoppip sono solo di giorno; per caso sarebbe 0,14%).
  - Monte Argento 3F: **Tyranitar Lv 75** (fuori tabella) e Crobat; Via
    della Vittoria B2F: **Rhyperior Lv 53** accanto a un Rhydon; Torre Latta
    9F: **Gengar Lv 54** accanto a un Misdreavus. Via Gelata B4F: 6 spawn
    con Force Alpha, nessun alfa.
  - Tile sprite libere con l'alfa fuori tabella in scena: Monte Argento 3F
    666, Via della Vittoria B2F 661, Torre Latta 9F 586 (su 1024). Matrici:
    `0b111` (0-1 riflessi, 2 l'alfa) per tutta la sessione.
  - Specchio: l'alfa girato a sud, nord, ovest, est mostra la faccia giusta.
  - **Salvataggio vecchio**: salvato con la ROM di `master` sul Percorso 29
    con 2 OWE, caricato con quella nuova: `alpha` 0, sprite normali, 2
    matrici. Salvato con un alfa in scena e ricaricato: ancora alfa, grande,
    `noDespawn`.
- ROM 95,26% (+0,13 punti dalla fase 11).
- **Ritocchi chiesti dall'utente dopo la PR (06/12)**:
  - vista, udito e raggio della caccia per medaglie (P12): tre comportamenti
    `sOWEAlphaBehaviors`, scelti da `GetOWEAlphaBehavior()` contando i 16
    flag `FLAG_BADGE*_GET`. Verificato con una ROM strumentata sul Percorso
    29: un alfa vero, distanza letta da `OWE_GetViewDistance` e
    `OWE_GetViewActiveDistance` con 0, 3, 4, 6, 7, 8, 16 medaglie →
    2, 2, 4, 4, 7, 7, 7 (tutte e due);
  - alfa in acqua (P25): pagina del roster con la scheda **Acqua**
    (`extract_maps.py` legge surf e tre canne: 90 mappe con un surf vero, 83
    possibili, 7 del Safari escluse; 16 mappe hanno la tabella surf tutta
    `NONE` e non contano). In attesa delle scelte dell'utente: il codice
    arriva con l'esportazione (fase 12b, sotto).

**Fase 12b: alfa in acqua, com'è stata fatta (06/12)**
- Scelte dell'utente esportate (`roster.json`, chiave `water`: 83 mappe,
  tutte con un alfa; terra invariata). `tools/alpha_roster.py` genera
  `sOWEAlphaRoster` e `sOWEAlphaRosterWater`.
- `TryMakeOWEAlpha`: terra o acqua dal Surf del giocatore e dal tile;
  roster per tipo; orario (P22) dalle tabelle del surf **e della pesca**
  (`GetTimeOfDayForEncounters` con `WILD_AREA_WATER` e `WILD_AREA_FISHING`);
  "uno per volta" e "uno per visita" separati (`IsAnyOWEAlpha(water)` dal
  tile dell'alfa, possibile perché gli OWE non passano fra terra e acqua,
  `WE_OWE_RESTRICT_METATILE`; `sOWEAlphaVisitMap[2]`).
- Sprite: in acqua cresce lo **sprite da nuoto** (`GetOWESwimSprite`,
  `ScaleAlphaSprite` comune ai due casi); la sua matrice si libera in
  `DestroyOWESwimSprite`, e `SpriteCB_OWESwim` libera quella dell'oggetto
  prima di metterlo in ERASE. Magikarp (senza sprite da nuoto) cresce con
  lo sprite normale.
- **Bug trovato in emulatore**: `ShouldSpawnWaterOWE()` è una maschera di
  flag (Surf = 8), non 0/1: usata come indice usciva da
  `sOWEAlphaVisitMap[2]` e il confronto del tipo falliva, così sul Percorso
  40 nascevano due alfa d'acqua. Ora `? TRUE : FALSE`.
- **Verificato in mGBA** (ROM di prova, poi tolta; Force Alpha):
  - Percorso 40: un solo alfa d'acqua (Tentacruel Lv 34, Kingler Lv 33),
    sprite da nuoto in doppia dimensione con matrice 2, visibilmente più
    grande dei Tentacool normali; `gOamMatrixAllocBitmap` `0b111` stabile
    per 20 s.
  - Cherrygrove, orari della pesca: di notte 6 alfa su 6 Kingler o Staryu
    (Staryu solo di notte), a mezzogiorno (`faketime`) 6 su 6 Kingler o
    Corsola (Corsola solo di giorno).
  - Lago d'Ira: Gyarados (sprite da nuoto) e Magikarp (sprite normale,
    ingrandito, `affine3`).
  - Percorso 32: alfa d'acqua (Tentacruel) e poi, sceso a riva, alfa di
    terra (Ekans) **insieme**, matrici 2 e 3, flag di visita tutti e due
    alzati; dopo 30 s bitmap `0b1111`; teletrasporto a New Bark: bitmap
    `0b11` e flag a 0.
- ROM 95,26% (la tabella d'acqua è piccola).
- **Alfa shiny** (utente, 06/12): tolta l'esclusione in `TryMakeOWEAlpha`.
  Con Force Shiny e Force Alpha: Rattata e Hoppip alfa shiny sul Percorso 29
  (verdi e grandi), in lotta Hoppip shiny Lv 13 con la stella; Kingler alfa
  shiny che nuota sul Percorso 40 (sprite da nuoto shiny, matrice 2).
- Da sapere: con un alfa di terra rimasto a riva, in acqua c'è un posto in
  meno (il tetto 2 conta tutti gli OWE generati e l'alfa non sparisce), come
  già per gli shiny. Il mio controllo dei tile (`metatile_attributes.bin`)
  non trova acqua da Surf in Percorso 1, Percorso 9, Grotta Celeste B1F e
  stanza di Moltres del Monte Argento, che hanno una tabella surf: lì
  l'alfa d'acqua non nascerebbe; non verificato in gioco.

**Handoff per la fase 13 (Opus 5.5)**
- **L'alfa in lotta oggi è un selvatico qualunque**: `CreateMonFromOWE`
  (`wild_encounter_ow.c`) non sa nulla del bit. La fase 13 legge
  `IsOWEAlpha(owe)` lì (unico punto per lotta e lancio) per il bit nel
  Pokémon, l'abilità nascosta e la mossa P14; l'aumento P13 va messo prima
  della lotta in `StartWildBattleWithOWE`.
- **Lancio su un alfa**: oggi si cattura come gli altri. Il blocco P15 va
  in `ResolveImpact` (`overworld_catch.c`); se la Ball rimbalza l'oggetto
  resta (ha già `noDespawn`).
- **Fine dell'incontro**: `DespawnOWEOnBattleStart` fa `ClearObjectEvent`
  (bit tolto); la cattura col lancio passa da `RemoveCaughtOWE`. Il P24 è
  già garantito dal flag della visita, alzato allo spawn: niente da fare lì.
- Una **ricerca DexNav** toglie anche l'alfa (`InitDexNavSearch` despawna
  tutti gli OWE) e per P24 non ne torna un altro finché non si cambia
  mappa: da dire all'utente o da escludere se lo considera un buco.
- Con ARCEUS FORMULAS il rango dell'alfa è +4 (§3): la cattura col lancio
  legge il livello dall'oggetto, già +10.
- Visti in lotta: Crobat Lv 72-74 e Tyranitar Lv 75 al Monte Argento, con un
  Typhlosion Lv 100 si fugge; senza P13 non sono ancora "troppo forti".
- **P11 con il level scaling acceso** (letto in `GetWildScaledLevel`,
  `level_scaling.c:281`, da discutere con l'utente prima di scrivere il
  blocco): il selvatico esce a min(riferimento della squadra, tetto) − 2 −
  (0..2), mai sotto la tabella né oltre tabella + 15; l'alfa ha +10, quindi
  circa tetto + 6..8 quando la squadra è al tetto: **sopra il tetto quasi
  sempre**, catturabile solo con la squadra ~7 livelli sotto il tetto o
  dove il margine tabella + 15 tiene basso il livello. A scaling spento,
  con 0 medaglie (tetto 11) il Percorso 29 (tabella 2-3) dà alfa 12-13:
  anche lì non catturabili prima della prima medaglia.
  **Deciso con l'utente (06/12): nuova P11**, tetto + K per medaglie e
  tutti catturabili da Campione di Johto (la tabella delle decisioni). Esempi
  calcolati: Percorso 29 a 0 medaglie (alfa 12-13, limite 11) respinge la
  Ball; con 3 medaglie (limite 25) si cattura; Monte Argento con 8 medaglie
  (limite 56 + 12 = 68, alfa visti Lv 72-75) respinge, da Campione no.
  Un'idea di "livello allenatore" con skill (Pokémon ROWE) è stata messa da
  parte: le medaglie fanno già da progressione; eventualmente un piano a sé.

### 5.13 Fase 13, com'è stata fatta (07/12)

- **Bit nel Pokémon**: `BoxPokemon.isAlpha` (ex `unused_13`, intestazione in
  chiaro: il checksum non cambia), `MON_DATA_IS_ALPHA` prima del separatore
  dei campi cifrati. Nel `.sav` dell'utente (saveVersion 8, slot 79 e 80)
  i **128** Pokémon (6 in squadra, 122 nel PC) hanno il bit a 0 e il checksum
  valido. Niente `SAVE_VERSION` nuovo: il campo esisteva già, a zero.
- `MakeMonAlpha` da `CreateMonFromOWE` (lotta e lancio): bit, abilità
  nascosta, mossa P14 dalle liste del ricorda mosse senza flag
  (`GetBoxMonEggMoves`/`GetBoxMonTutorMoves`, estratte da
  `move_relearner.c`). **Scelta mia su P14**: con uno slot libero la mossa va
  lì invece di sostituire l'ultima (nessuna mossa persa); da cambiare se
  l'utente preferisce. Shedinja non eredita il bit.
- P13 con la coda dei totem (`gQueuedStatBoosts[1]`); P11 in
  `IsAlphaCatchable`; blocco in lotta `BALL_THROW_UNABLE_ALPHA`, nel lancio
  in `ResolveImpact` con foglietto "{SPECIE} shrugged off the Ball! / This
  alpha is too strong to catch." (font piccolo: 156 px su 184 col nome più
  largo del roster). Rango di Arceus +4. Dettagli: `.claude/rules/alpha.md`.
- **Verificato in mGBA** sul `.sav` dell'utente (Percorso 43, roster
  Skarmory/Girafarig/Flaaffy), ROM di prova con trucchi in RAM (medaglie,
  congelamento, alfa davanti al giocatore, tabella di P11), poi tolti:
  - P11 letto in gioco: 0 medaglie → max catturabile 11, 3 → 25, 4 → 39,
    6 → 46, 7 → 57, 8 e 16 → 68, Campione → 100;
  - 0 medaglie, Skarmory alfa Lv 32: la Ball lanciata rimbalza, Poké Ball
    ×37 prima e dopo, foglietto, l'alfa nota ("!") e carica; in lotta
    "aura flared to life", stadi in RAM `6 7 7 7 7 7 6 6`; la Ball dalla
    borsa è rifiutata col messaggio (×37); prima fuga fallita (l'alfa ha +1
    Velocità), seconda riuscita. Flaaffy alfa Lv 34 battuto;
  - 6 medaglie: Skarmory alfa Lv 31 catturato col lancio (×36, al PC,
    alfa, abilità nascosta, SKY ATTACK al posto di AGILITY, la quarta del
    learnset Gen 7 a Lv 31); depositato Poliwrath, ritirato lo Skarmory dal
    PC, salvato, letto dal file (alfa in squadra, checksum giusto),
    ricaricato: ancora alfa. Un secondo Skarmory alfa catturato **in lotta**
    (con l'indicatore R della Ball rapida, che sopra il tetto sparisce): al
    PC, alfa, abilità nascosta, PURSUIT.
  - Non provato in gioco: il rango +4 con ARCEUS FORMULAS accesa (una riga,
    letta e compilata).
- ROM 95,26%.
- **Domanda dell'utente (07/12)**: SG unisce i messaggi di più statistiche in
  uno ("Attack, Defense and Speed rose!", "all stats") con un "batch"
  (`beginstatbuffbatch`/`flushstatbuffbatch`, `AppendBattleStatList`);
  Hasep no (solo l'animazione unica). Il port è grosso (55 punti negli
  script di lotta di SG) e va fatto a parte; lo script dei totem di SG è già
  nel batch, quindi l'alfa ne beneficerebbe senza altro codice.

**Handoff per la fase 14 (Sonnet 5.5)**
- `GetMonData(mon, MON_DATA_IS_ALPHA)` dà il segno del riassunto (anche per
  i box: `GetBoxMonData`). Il bit sta nell'intestazione, non nei dati
  cifrati.
- Il contatore della missione (D13) si aggancia dove l'alfa diventa del
  giocatore: lancio in `GiveCaughtMon` (`overworld_catch.c`) e lotta in
  `FinalizeCapture`/`RecordSideQuestCatch` (`battle_script_commands.c`),
  guardando il bit del Pokémon catturato.
- Ancora aperto dalla fase 12: una ricerca DexNav toglie anche l'alfa e per
  P24 non ne torna un altro finché non si cambia mappa. Da chiedere
  all'utente.
- Ricette di prova: la ROM con trucchi in `OverworldCatch_Update` (medaglie
  in `FLAG_BADGE01_GET..+15`, `gOWEDebugForceAlpha`, `sOWEAlphaVisitMap` a
  zero per un altro alfa) chiude una prova in pochi minuti; la squadra nel
  SaveBlock1 sta a **0x23C** (contatore a 0x238), non a 0x238.

## 6. Scartato, e perché

- **Crafting delle Ball**: escluso dall'utente, per ora.
- **Gattonare**: non esistono frame del giocatore accovacciato; il passo lento
  c'è già.
- **Strumenti da lancio di Leggende Arceus** (bacche, fango, fumogeni): fuori
  da questo piano.
- **Statistiche, IV e colori come premio dell'alfa** (utente, 14/11): gli IV
  si possono già portare al massimo e gli EV togliere, e un colore diverso si
  confonderebbe con lo shiny.
- **Alfa grande in lotta e nei menu**: gli sprite di lotta sono 64×64 fissi;
  solo la mappa può scalare (fase 12).
- **Mira libera o a parabola regolabile**: il motore si muove a caselle; una
  linea retta nella direzione dello sguardo è leggibile e costa poco.
- **Lancio nel Safari e alla Gara** (P5): hanno Ball contate e regole proprie
  (`gNumSafariBalls`, punteggio della Gara). Si possono aggiungere dopo.
- **Tetto `OWE_SPAWNS_MAX` a 4**: sposterebbe i `localId` degli OWE; bastano
  i tetti per zona.
