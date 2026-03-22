#ifndef Joc_hpp
#define Joc_hpp

#include <stdio.h>
#include <string>
#include "partida.h"

using namespace std;

typedef enum
{
    ESTAT_JOC_ESPERA,
    ESTAT_JOC_INTERCANVI,
    ESTAT_JOC_MOVIMENTS,
    ESTAT_FINAL,
    ESTAT_PREGUNTA
} EstatJoc;


class Joc 
{
public:
    Joc();
    //~Joc();
    
    void inicialitza(const string& nomFitxerInicial);
    void actualitza(int mousePosX, int mousePosY, bool mouseStatus, double deltaTime);
    EstatJoc getEstatJoc() const { return m_estat; };


private:
    Partida m_partida;
    EstatJoc m_estat;
    double m_temps;
    bool m_visible;

    Posicio m_cellMarked; //Guarda la casella clicada pel jugador.
    IMAGE_NAME m_CandyNameMarked; //Guarda el nom del candy seleccionat per a la grafica.
    Posicio m_pos1, m_pos2;
    Posicio m_neighbourCells[4]; //Guarda els veins de la casella m_cellMarked.
    int m_nNeighbours;
    IMAGE_NAME m_nameCandyObjectiu; //Guarda el caramel objectiu que apareix a dalt dreta-
    double m_tempsFinal; //Es fa servir per a les animacions
    int m_axisY; //Ajuda a fer l'animacio de baixada de missatge final (Win or Lose).

    void alliberaNeigbours();
    void addNeighbours(); //Amb ajuda de l'atribut m_cellMarked, afegeix els seus veïns.
};

#endif /* Joc_hpp */
