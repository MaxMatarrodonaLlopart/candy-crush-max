#ifndef PARTIDA_H
#define PARTIDA_H

#include <string>
#include "tauler.h"
#include "InfoJoc.h"
using namespace std;

class Partida
{
public:
    Partida();
    void inicialitza(const string& nomFitxer);
    void escriuTauler(const string& nomFitxer);

    void dibuixaPartida(const Posicio& cellMarked);
    IMAGE_NAME getCandyName(Posicio cellMarked);
    void iniciaMoviment(const Posicio& pos1, const Posicio& pos2); //FesMoviment s'ha dividit en dues parts: iniciaMoviment i conituaMoviment.
    bool continuaMoviment(); //Es divideix si el continuaMoviment es degut al jugador o a la maquina.
    bool getMatch() { return m_match; }
    Tauler& getTauler() { return m_tauler; }
    bool finalPartida();
    void finalMoviment();
    int getNMovimentsObjectiu() const { return m_nMovimentsObjectiu; }
    Candy getCandyObjectiu() const { return m_candyObjectiu; }
    bool getJugadorGuanya() const { return m_jugadorGuanya; }

private:
	Tauler m_tauler;
    Candy m_candyObjectiu;
    int m_nCandysObjectiu;
    int m_nMovimentsObjectiu;
    bool m_jugadorGuanya;

    bool m_match; //Guarda si hi ha match en candysAlineats.
    int m_actionCount; //Serveix per a la funcio continuaMoviment.
    bool m_machineTurn; //Indica si els moviments son de la maquina i no degut al jugador.
    bool m_newMatchings;
    
    void continuaMovimentSwitch(); //Es una subfuncio de continuaMoviment
};

#endif
