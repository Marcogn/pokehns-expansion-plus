# Idea: lotta automatica nel campo (backlog, non un piano)

**Stato (11/12): idea dell'utente, nessuna ricerca fatta.** Nata da #170:
la modalità Pokémon di OVERWORLD CATCH oggi non serve a niente senza un
selvatico davanti, e per ora la si spegne (`open-issues-1.md`, D6). Quando
diventerà un piano (`/new-plan`), la modalità si riaccende da qui.

## Cosa vuole l'utente (11/12, parole sue riassunte)

Come la modalità Vai di Scarlatto e Violetto: con la modalità Pokémon si
lancia il proprio Pokémon contro un selvatico nel campo; fanno una lotta
breve (due "saltelli" a testa); se vince il nostro torna vicino al
giocatore e un banner di una riga in alto dice "X ha guadagnato Y Exp.",
con la salita di livello e l'eventuale evoluzione.

## Da capire prima di scrivere il piano

- **Come funziona davvero in Scarlatto e Violetto** (chi vince, quanta
  Exp., cosa succede se il nostro perde, quali selvatici si possono
  sfidare): da ricercare su fonti affidabili, anche internazionali (es.
  Bulbapedia, Serebii), **non** dalla memoria.
- Esito della lotta: serve un calcolo minimo con le statistiche del
  selvatico (oggi un OWE ha specie e livello; le statistiche nascono con
  la lotta vera). Il segnalatore stesso lo indica come il punto difficile.
- Exp., livello ed evoluzione **fuori dalla lotta**: quali funzioni di
  lotta si possono chiamare dal campo (evoluzione = schermata a parte).
- Cosa fa il selvatico sconfitto (sparisce? scappa?) e con gli alfa.
- Come convive con il lancio attuale che avvia la lotta vera (D17 di
  `overworld-catch.md`, spento insieme alla modalità).
