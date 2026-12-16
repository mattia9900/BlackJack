# Blackjack (Immediate2D)

Implementazione del gioco del **Blackjack** in C++ utilizzando la libreria grafica **Immediate2D**.

## Stato attuale del progetto

Attualmente sono implementate le seguenti funzionalità di base:

- **Caricamento delle carte**: caricamento degli asset grafici delle carte da gioco.
- **Generazione del mazzo e carte casuali**: creazione del mazzo e pesca/generazione casuale delle carte.
- **Gestione del click**: rilevamento dell'input tramite mouse per interagire con l'interfaccia/gioco.
- **Pesca di un'altra carta (Hit)**: generazione e aggiunta di una nuova carta durante il turno.
- **Sistema di punteggio**: calcolo, aggiornamento/aumento del punteggio e controlli sui valori (es. superamento del 21 / bust o condizioni di soglia).

## Prossimi sviluppi (TODO)

- [ ] Gestione completa del turno del banco (dealer)
- [ ] Azione di *Stand* (stare), *Double Down* o *Split*
- [ ] Gestione dell'Asso (valore 1 o 11) e *Blackjack* naturale
- [ ] Schermata di fine partita / reset rapido del round
- [ ] Gestione fiches e scommesse
