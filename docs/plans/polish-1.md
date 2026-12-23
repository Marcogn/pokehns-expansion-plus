# Piano: rifinitura tecnica e di scrittura (polish-1)

**Stato (23/12): chiuso.** Fasi 1-4 in #259, in `master` con la PR #261. Branch:
`plan/polish-1`. Chiude #230; di #7 restano i test di lotta (`test-suite.md`).

Nasce dalla richiesta dell'utente del 22/12 ("proponi una serie di migliorie
tecniche e di scrittura", poi "voglio tutte queste cose"): dieci proposte, nove
qui; la decima (missioni dei Superquattro) ha il suo piano,
[`elite-four-quests.md`](elite-four-quests.md) §7, ed è
nella stessa PR.

## 1. Decisioni

| # | Decisione |
| --- | --- |
| D1 | **Dialoghi**: vale la regola di `side-quests.md` D1 (li decide l'utente). Qui ci sono testi **veri**, non segnaposto, perché sono righe brevi e isolate: sono una **bozza da approvare** (§4), e il merge in `master` li aspetta. |
| D2 | **La missione del Dojo conta chi è stato invitato, non chi è stato battuto.** Le rivincite normali di Kanto usano lo stesso id della palestra (`TRAINER_BROCK_HNS`): il salvataggio non distingue le due vittorie. Contarle vorrebbe 16 flag nuovi e ripartirebbe da zero nei salvataggi esistenti. |
| D3 | **Nessun premio** per la missione: ogni rivincita paga già 10 BP. |
| D4 | **FAST TRANSITION** (#230) non tocca Capipalestra, Superquattro, Campione, rivale e leggendari con transizione propria: è la scena, non un'attesa. |
| D5 | **Nessun test tolto per far tornare il verde.** Tolto solo "Holding R", che descriveva un comando che non esiste più. |

## 2. Fasi

| # | Fase | Modello | Cancello | Stato |
| --- | --- | --- | --- | --- |
| 1 | Testi tagliati e refusi, `check_texts.py`; test non di lotta in CI; smoke test in CI; soglia EWRAM | Opus 5.5 | ogni controllo nuovo fallisce senza la correzione | fatta |
| 2 | FAST TRANSITION (#230) | Opus 5.5 | fotogrammi con e senza, Capopalestra uguale | fatta |
| 3 | Missione *Dojo Leaders*, 35 reazioni | Opus 5.5 | 16 righe lette a schermo; ogni dialogo prima e dopo | fatta |
| 4 | Testi (§4): approvati il 22/12; chiusura in `master` | Sonnet 5.5 | CI verde, ROM provata dall'utente | chiusa il 23/12, revisione in #259 |

## 3. Com'è stata fatta

- **Testi**: 20 errori in 18 mappe (`\n` sulla terza riga: la riga finiva fuori
  dalla finestra e non si leggeva; più parole doppie e due refusi). Il
  controllo legge 5 715 testi in 0,3 s.
- **Test**: da "non compila" a 141 verdi più 6 fallimenti attesi, un minuto e
  mezzo da zero. I ~25 rossi più strani avevano una causa sola: a memoria
  azzerata la sfida mono-tipo vale "Normale" (`ONE_TYPE_OFF` è 31), quindi
  ogni altro Pokémon finiva nel PC. **Probabile causa anche di parte dei ~1 480
  rossi di lotta: non verificato.** Un bug vero trovato: il Raticate di Alola
  dominante aveva la tabella delle forme di quello di Kanto.
- **Migrazioni**: un salvataggio per ogni versione da 5 a 18, scritto in flash
  con 0xFF nei campi aggiunti dopo e ricaricato. Tolto il passo 14, il test cade.
- **Smoke test** (`tools/smoke/`): intro vera, menu, lotta, cattura, allenatore,
  salvataggio, reset, Continua, poi le 484 mappe HnS con un warp. 18 s. Tre
  ROM rotte apposta (opzioni, inizio lotta, caricamento): le ferma tutte.
- **FAST TRANSITION**, fotogrammi dal campo alla lotta: selvatico 120 → 54,
  allenatore 178 → 52, Falkner 252 → 252.
- **Spazio**: nessun byte di salvataggio (un bit di `ExtraOptions`, ne restano 2).

**Da sapere per `side-quests-2` (PR #258)**: *Dojo Leaders* prende l'id 22, e il
libro ne salva 48. Con le 23 missioni di quel piano e le 4 dei Superquattro si
arriva a 50: l'allargamento già previsto lì (9 byte, 72 id) basta.

## 4. I testi (approvati il 22/12)

`/` separa le finestre. Per i Capipalestra il testo nuovo è quello che HnS aveva
già scritto per la rivincita in palestra, mai mostrato da quando le rivincite sono
al Dojo, senza la domanda finale; Brock e Janine non lo avevano e sono nuovi.

| Mappa | Chi | Da quando | Prima | Dopo |
| --- | --- | --- | --- | --- |
| CherrygroveCity | Lass | Campione di Johto | When you're with POKéMON, going anywhere is fun. | You're the CHAMPION! / You left on your journey down this very road. I'll tell everyone! |
| VioletCity | Gramps | Campione di Johto | FALKNER, from the VIOLET POKéMON GYM, is a fine trainer! / He inherited his father's gym and has done a great job with it. | FALKNER told me about you. / He says that losing to a future CHAMPION is nothing to hide. |
| VioletCity | Boy | Campione di Johto | Hey, you're a POKéMON trainer? / If you head to the ACADEMY, you might learn something new! | You're the CHAMPION? / Then the ACADEMY should ask you to teach a class! |
| AzaleaTown | Lass | Campione di Johto | Did you come to get KURT to make some BALLS? / A lot of people do just that. | KURT tells every visitor that he knows the CHAMPION. / He's grumpy about it, but I think he's proud. |
| GoldenrodCity | Woman | Campione di Johto | I used to train in WHITNEY's GYM, but all her crying gave me a headache. | WHITNEY cried again when you became CHAMPION. / She said they were happy tears. / My head still hurts. |
| GoldenrodCity | PokefanM | Torre Radio liberata | They built the new RADIO TOWER to replace the old creaky one. | TEAM ROCKET, in our RADIO TOWER… / They say that a kid went in alone and chased them all out! |
| GoldenrodCity | Gramps | Torre Radio liberata | Whew! This town is so big, I can't find anything at all. | Whew! TEAM ROCKET is gone at last. / Now I can get lost in this town in peace. |
| EcruteakCity | Youngster | Torre Radio liberata | I hear POKéMON are rampaging at the LAKE OF RAGE. I'd like to see that. | I went to the LAKE OF RAGE, but it was quiet. / Somebody got there before me. |
| LakeOfRage | Nerd | Torre Radio liberata | I heard this lake was made by rampaging GYARADOS. / I wonder if there is any connection to their mass outbreak now? | The GYARADOS have calmed down. / It was a radio signal that made them so angry, not the lake. / TEAM ROCKET should be ashamed! |
| OlivineCity | Sailor2 | Campione di Johto | The league has JASMINE pegged as the sixth strongest GYM LEADER! / Hah! That's a load of crud. / There's no way PRYCE could hurt JASMINE's STEEL-type POKéMON! / Bureaucracy if you ask me. / She's something to be feared, that's for sure! | JASMINE is the strongest LEADER in all of JOHTO! / You beat her? And the LEAGUE too? / Hah! Then losing to you doesn't count. |
| CianwoodCity | Lass | Campione di Johto | CHUCK, the GYM LEADER, spars with his fighting POKéMON. | Since you became CHAMPION, CHUCK makes us train twice as hard. / Thanks a lot… |
| BlackthornCity | Youngster | Campione di Johto | Dragon masters all come from the city of BLACKTHORN. | Dragon masters all come from the city of BLACKTHORN. / But the one who beat LANCE doesn't! |
| NewBarkTown_House1 | Daughter | Campione di Johto | PIKACHU is an evolved POKéMON. / I was amazed by PROF.ELM's findings. / He's so famous for his research on POKéMON evolution. / …sigh… / I wish I could be a researcher like him… | PROF.ELM talks about you all day. / The CHAMPION's first POKéMON came from his LAB! / …sigh… Now I have to work even harder to become his assistant. |
| VermilionCity | Nerd | Campione di Kanto | There are eight GYMS in KANTO. / That big building is VERMILION's POKéMON GYM. | There are eight GYMS in KANTO. / And you've beaten them all? And the ones in JOHTO too?! |
| PewterCity | Cooltrainer | Campione di Kanto | Have you visited PEWTER GYM? / The LEADER uses ROCK-type POKéMON. | BROCK said something funny. / Battling you reminded him of a boy from PALLET TOWN, years ago. |
| CeruleanCity | Boy | Campione di Kanto | The CAPE in the north is a good place for dates. / Girls like it! | I took a girl to the CAPE, and all she talked about was you. / It's not easy being near a CHAMPION… |
| SaffronCity | CooltrainerM | Campione di Kanto | I went to the GYM, raring for battles against trainers… / It turns out, I stumbled into the unused GYM next door. / Boy, I was pretty embarrassed. | I walked into the wrong GYM again. / The LEADERS who train there now all asked me if I had seen you! |
| FuchsiaCity | PokefanM | Campione di Kanto | KOGA's daughter succeeded him as the GYM LEADER after he joined the ELITE FOUR. | You beat JANINE, and then you beat KOGA? / That must be a quiet dinner table. |
| ViridianCity | Youngster | Campione di Kanto | I heard that there are many items on the ground in VIRIDIAN FOREST. | You beat BLUE? Nobody beats BLUE! / Well… He says there was one other. |
| PalletTown | Woman | Rosso battuto | I'm raising POKéMON too. / They serve as my private guards. | RED's mother has been smiling all day. / Somebody climbed the mountain and told her that he's well. |
| PalletTown | Fatman | Rosso battuto | Technology is incredible! / You can now trade POKéMON across time like e-mail. | BLUE came by the other day. / Someone told him that RED had lost a battle. / He laughed so hard that he had to sit down. |
| IndigoPlateau_PokemonCenter | Cooltrainer | Rosso battuto | At the POKéMON LEAGUE, you'll get tested by the ELITE FOUR. / You have to beat them all. If you lose, you have to start all over! | The ELITE FOUR were whispering. / A trainer went up MT.SILVER and won. / Not even LANCE had managed that! |
| VioletCity_Gym | Falkner | Campione di Johto | There are POKéMON GYMS in cities and towns ahead. / You should test your skills at these GYMS. / I'm going to train harder to become the greatest bird master! | Congratulations on defeating the ELITE 4! / I've been training my FLYING-type POKéMON even harder. / One day you will take on the power of the skies again! |
| AzaleaTown_Gym | Bugsy | Campione di Johto | Bug POKéMON are deep. There are many mysteries to be explored. / Study your favorites thoroughly. | Wow, you're the JOHTO CHAMPION now! / Your skills are truly impressive! / I've been busy with my research. / I can't wait to show you my new findings. |
| GoldenrodCity_Gym | Whitney | Campione di Johto | Ah, that was a good cry! | Hi! It's you! / Wow, JOHTO CHAMPION now? / You really are amazing! / But I won't cry next time! |
| EcruteakCity_Gym | Morty | Campione di Johto | I see... / Your journey has taken you to far-off places. / You've witnessed more than I ever have. / I envy you for that... | Ah, the JOHTO CHAMPION! Good of you to come. / You've shown strength and skill, and you have grown since we last battled. / I've trained with my GHOST-type POKéMON ever since. / One day we will see if you can overcome the shadows again. |
| OlivineCity_Gym | Jasmine | Campione di Johto | Um… I don't know how to say this, but good luck… | …Congratulations, JOHTO CHAMPION. / You have become so strong… / I wonder if I have improved, too. |
| MahoganyTown_Gym | Pryce | Campione di Johto | When the ice and snow melt, spring arrives. / You and your POKéMON will be together for many years to come. / Cherish your time together! | Ah, JOHTO CHAMPION! / Your skills are indeed remarkable. / I am impressed. / But even now, there is much to learn from each other. / I, PRYCE--the winter trainer-- still have a few tricks left. |
| CeruleanCity_Gym | Misty | Campione di Kanto | Are there many strong trainers in JOHTO? Like you, I mean. / I'm going to travel one day, so I can battle some skilled trainers. | Wow, you're the KANTO CHAMPION now! / That's amazing! You've come a long way, {PLAYER}. / But I'm not backing down! |
| VermilionCity_Gym | Surge | Campione di Kanto | Hey, kid! Still slugging and chugging away? / My POKéMON and I are still at it! | So, you're now KANTO CHAMPION! / Impressive work, kid! But don't think I'm done! |
| CeladonCity_Gym | Erika | Campione di Kanto | Losing leaves a bitter aftertaste… / But knowing that there are strong trainers spurs me to do better… | Oh, hello. / What a surprise, KANTO CHAMPION! / It's so lovely to see you again. / Your journey must have been so exciting. / Do come by again. The GYM is always in bloom. |
| SaffronCity_Gym | Sabrina | Campione di Kanto | Your love for your POKéMON overwhelmed my psychic power… / The power of love, I think, is also a kind of psychic power… | Ah, the KANTO CHAMPION. / I sensed your return. / Your power has grown immensely. / Even now, I feel your aura. |
| SeafoamIslands_Gym | Blaine | Campione di Kanto | I did lose this time, but I'm going to win the next time. / When I rebuild my CINNABAR GYM, we'll have to have a rematch. | Whoa! / I see you've become the KANTO CHAMPION! / That's blazing! / Your skills are top-notch. / I'm always up for a battle! |
| PewterCity_Gym | Brock | Campione di Kanto | The world is huge. There are still many strong trainers like you. / Just wait and see. I'm going to become a lot stronger too. | The KANTO CHAMPION, here in PEWTER CITY! / A rock doesn't boast, but it does remember who moved it. / Well done, {PLAYER}. |
| FuchsiaCity_Gym | Janine | Campione di Kanto | I'm going to really apply myself and improve my skills. / I want to become better than both Father and you! | So you defeated my father, and then the CHAMPION… / I must apply myself even more! |

