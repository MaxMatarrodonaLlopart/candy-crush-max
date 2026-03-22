#include <stdio.h>
#include <string>

#include "InfoJoc.h"
#include "GraphicManager.h"

using namespace std;

typedef enum 
{
    NO_NIVELL,
    NIVELL_1,
    NIVELL_2,
    NIVELL_3
} Nivells;

typedef enum
{
    ESTAT_ESPERA,
    ESTAT_JOC,
    ESTAT_MENU_PREGUNTA,
    ESTAT_FINAL_PARTIDA
}EstatMenu;

class Menu
{
public:
    Menu() { m_estat = ESTAT_ESPERA; m_nivell = NO_NIVELL; m_tempsMenu = 0.0; m_tempsMenuMostra = 0.0; m_menuAxisY = 0;  }

    void menuActualitza(int mousePosX, int mousePosY, bool mouseStatus, double deltaTime); //Està basada en la clase Actualitza de Partida
    void menuFinal(int mousePosX, int mousePosY, bool mouseStatus, double deltaTime); //Semblant a menuActualitza reciclant codi. Pregunta al jugador que vol fer a l'acabar la partida
    void setEstat(const EstatMenu& estat) { m_estat = estat; }
    Nivells getNivell() const { return m_nivell; }
    EstatMenu getEstat() const { return m_estat; }

private:
    Nivells m_nivell; //Nivells de joc
    EstatMenu m_estat; //Estat del menu. Semblant a l'estat de partida.
    double m_tempsMenu; //S'utilitza a la clase MenuFinal. Serveixen per fer l'animacio de baixada del menu. 
    double m_tempsMenuMostra; //S'utilitza a la clase Actualitza
    int m_menuAxisY; //Guarda la posicio en l'eix de les Y del menu perque no canvi en cada bucle. Ajuda a l'animacio.
};


void tempsEspera(Screen& pantalla);


