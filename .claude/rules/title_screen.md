---
paths:
  - "src/title_screen.c"
  - "graphics/title_screen/**"
  - "tools/version_strip.py"
  - "tools/version_header.py"
  - "graphics_file_rules.mk"
---

# Schermata del titolo: pillola PLUS, centratura e versione

La scritta "HEART & SOUL" con sotto la pillola dorata **PLUS** fra due Poké
Ball (scelta dell'utente del 20/12, da un suo mockup; prima c'era un "+" a
destra della pillola, e "PLUS" dentro l'ovale non gli piaceva) è uno sprite
8bpp (`graphics/title_screen/hns/emerald_version.png`, **64×128**) usato come
due sprite da **64×64** affiancati: metà sinistra = righe 0-63, metà destra =
righe 64-127 (`VERSION_BANNER_*` sotto `#if IS_HNS` in `src/title_screen.c`:
forma, offset delle tile 128, foglio 0x2000). Le 32 righe originali stanno in
cima a ogni metà, per questo Y (inizio e arrivo) è +16: la pillola nera resta
dov'era. La pillola PLUS è alle righe 27-41 del disegno combinato 128×64.

**Palette** (OBJ 0, solo di questo sprite: `gReservedSpritePaletteCount = 9`,
PRESS START va nella 9): 0 trasparente, 4 nero (bordi), 7 grigio scuro
(fondo dell'ovale), 15 bianco (lettere). Le entry 1-3, 5, 6, 8, 9 erano
grigi mai usati dai pixel: ora oro (1 chiaro, 2, 3, 5 scuro), rosso 6 e 8,
grigio 9 delle Ball. Restano libere 10-14.

**Tutto centrato sul faro, cioè sullo schermo** (decisione dell'utente del
20/12: HnS centrava titolo e versione sul logo, a x 116, e il blocco
sembrava storto rispetto alla lanterna). Misurato in mGBA: faro x 100-139
(lanterna 105-134), centro 119,5; PRESS START 76-163, già centrato. Il logo è
BG2 affine: `BG2X` -33 invece di -29 di HnS (`#if IS_HNS`), x 50-190, centro
120. Le pillole sono centrate a x 52 del disegno combinato: X = 98+2 e
162+2, ovale x 79-160 (119,5). La pillola PLUS copre la parte alta della
lanterna del faro.

**Versione sotto PRESS START** (`press_start.png`, stesso file del testo
PRESS START): è una striscia di 20 tile = 160×8 px, disposta nel foglio come
riga 1 x40-127 seguita da riga 2 x0-71 (sono 5 sprite 32×8, tile 21-40).
Una colonna x della striscia è la x 48+x a schermo. Il font ha **solo
maiuscole e cifre**: per questo la versione è `v2.0.6.PLUS.1` e non "plus".
Testo centrato su 120 (`CENTRE_X`), come faro e logo: `v2.0.6.PLUS.18` x 79-161.
La striscia di riserva disegnata nel PNG (build senza tag, come la CI) resta
centrata sul vecchio 116.

**La striscia si genera in build** (`tools/version_strip.py`, regola in
`graphics_file_rules.mk`): gbagfx fa il `.4bpp` dal PNG e lo script ci
ridisegna sopra la striscia, senza Pillow. La versione è `HNS_VERSION`; di
default l'ultimo tag `v*` (`git describe`), e la release passa quella che sta
per taggare. Senza né l'una né l'altro (clone senza tag, come la CI di build)
resta la striscia disegnata nel PNG. Un file `build/hns_version.txt` cambia
solo quando cambia la versione, ed è quello che fa rifare il foglio. Le
minuscole vengono rese maiuscole; un carattere senza glifo ferma la build.

Glifi, tutti nella tabella dello script: v, punto, 0 1 2 6, P L U S copiati
dalla striscia fatta a mano (rigenerare `v2.0.6.PLUS.1` la riproduce **pixel
per pixel**: è il test da rifare se si tocca la tabella); 3 4 5 7 8 9
disegnati poi nello stesso schema (7 righe: contorno, corpo colorato per
riga 5, 5, 4, 3, 3 con il 2 sugli angoli arrotondati, contorno). Glifi
adiacenti condividono la colonna di contorno; il punto ha la sua.
Spazio: 160 px di striscia (x 48-207); centrata su 120 ne stanno **144**. Oltre, lo
script la sposta per restare dentro (verificato in mGBA con
`1234.5678.9.PLUS.PLUS`, 147 px, x 48-194); oltre 160 si ferma.
R, E, T e A di PRESS START non sono nella tabella: T e A hanno larghezze
irregolari, e finora non servivano.

**La stessa versione nel menu di salvataggio** (issue #39; l'issue diceva
menu Start, l'utente ha cambiato idea): `tools/version_header.py` scrive
`src/data/hns_version.h` (generato, in `.gitignore`) con `HNS_VERSION_TEXT`,
normalizzato come la striscia del titolo (`v` minuscola, resto maiuscolo).
Senza versione scrive **`dev build`**: il titolo invece tiene la striscia
del PNG (`v2.0.6.PLUS.1`), quindi in un clone senza tag i due non
coincidono; con `HNS_VERSION` (la release) sì. Lo riscrive solo se il testo
cambia. `scaninc` non elenca un header che ancora non esiste: per questo
`start_menu.o` lo nomina a mano in `graphics_file_rules.mk`.
`ShowSaveInfoWindow` (`start_menu.c`): finestra alta 12 tile invece di 10
(finisce al baseBlock 176, prima del Sì/No a 0x125; cornice fino alla riga
13, il riquadro dei dialoghi parte dalla 14). Il numero è nel font stretto:
nel normale `v2.0.6.PLUS.7` lasciava 5 px all'etichetta. Se non entra
comunque, l'etichetta "VERSION" sparisce e resta il numero; oltre 20
caratteri la build si ferma. Verificato in mGBA con `v2.0.6.PLUS.7`,
`v2.0.6.PLUS.10`, `v12.34.56.PLUS.99` (senza etichetta) e `dev build`, con
e senza Pokédex, e un salvataggio completo.
