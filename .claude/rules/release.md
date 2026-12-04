---
paths:
  - "tools/make_patch.sh"
  - "tools/changelog_section.py"
  - ".github/workflows/**"
  - "CHANGELOG.md"
---

# Release e patch BPS

**Le note della release vengono da `CHANGELOG.md`** (in radice, ora il
changelog del fork; quelli di pokeemerald-expansion sono in
`docs/changelogs/`, con un rimando in fondo al file). Il workflow pubblica la sezione `## <versione>` (senza la `v` del tag)
estratta da `tools/changelog_section.py`, seguita da come applicare la patch e
dall'elenco delle PR di GitHub. **Senza quella sezione la release si ferma
subito**, prima della build: va scritta nel commit che si rilascia. Se una
sezione cambia dopo la release (es. spoiler chiusi in un `<details>`), le note
pubblicate si riscrivono con Actions → **Release notes** (`release_notes.yml`,
tag separati da spazi): sostituisce solo la parte presa dal CHANGELOG, fino a
`## How to apply`. Le sessioni di Claude non possono modificare le release.

Un port o una feature nuova si annotano nel CHANGELOG sotto la prossima
versione, a titoletti. **La prossima è quella dopo l'ultimo tag `v*`**
(`git fetch --tags; git tag -l 'v*' --sort=-v:refname | head -1`), non la
sezione più in alto: se la sezione in cima ha già il suo tag, se ne apre una
nuova. Il ricorda mosse (30/11-04/12) era finito per errore nella 2.0.6.PLUS.13,
uscita il 30/11 alle 12:19, perché un handoff lo dava "già scritto" lì. **Niente spoiler fuori da un `<details>`**: chi dà una
missione, dove, quando si apre, i premi e i colpi di scena della storia vanno
nel blocco *Spoilers* della sezione (modello: 2.0.6.PLUS.13).

La base è **Emerald USA pulito**, e non la deve fornire nessuno: lo script lo
ricompila da pret/pokeemerald (commit fissati nello script, ~1 min, in cache in
`~/.cache/hasep-patch`) e si ferma se lo SHA-1 non è
`f3ae088181bf583e55daf962a92bb46f4f1d07b7`. Poi riapplica la patch alla base e
la confronta con la ROM: una patch che non riproduce la build non viene
scritta. **BPS e non IPS**: IPS ha offset a 24 bit e si ferma a 16 MB, Hasep
ne occupa 32. Non aspettarti una patch piccola: un hack compilato dal decomp
ridispone quasi tutta la ROM. Misurato sulla build di `668cfc6d`: `.bps` di
**18,4 MB**, 17,2 zippata, cioè quanto la ROM zippata. La patch esce identica
byte per byte rilanciando lo script, ed è stata verificata anche con un
applicatore BPS scritto a parte, non solo con Flips che l'ha creata.

**Pulizia dei run (ultimo step del workflow).** Dopo la pubblicazione, `release.yml`
cancella tutti i run di Actions tranne: quelli di Release e l'ultimo di ogni altro
workflow (build, labels). Solo a release fatta, mai nei run normali; è
`continue-on-error` perché non deve rendere rossa una release già pubblicata. Serve
`actions: write`. I run in corso non si possono cancellare e vengono saltati.
