#include "Joc.hpp"
#include "InfoJoc.h"
#include "GraphicManager.h"

Joc::Joc()
{
    m_temps = 0;
    m_visible = true;
    /*
    m_estat = ESTAT_JOC_ESPERA;
    m_cellMarked = Posicio(-1, -1);
    m_pos1 = Posicio(-1, -1);
    m_pos2 = Posicio(-1, -1);
    m_nNeighbours = 0;
    m_tempsFinal = 0;
    m_axisY = 0;
    m_nameCandyObjectiu = IMAGE_NO_NAME;
    m_CandyNameMarked = IMAGE_NO_NAME;
    */

}

/*
Joc::~Joc()
{
    m_temps = 0.0;
    m_visible = true;
    m_estat = ESTAT_JOC_ESPERA;
    m_cellMarked = Posicio(-1, -1);
    m_pos1 = Posicio(-1, -1);
    m_pos2 = Posicio(-1, -1);
    m_nNeighbours = 0;
    m_tempsFinal = 0;
    m_axisY = 0;
    m_nameCandyObjectiu = IMAGE_NO_NAME;
    m_CandyNameMarked = IMAGE_NO_NAME;
}
// */

void Joc::inicialitza(const string& nomFitxer)
{
    m_partida.inicialitza(nomFitxer);
    m_estat = ESTAT_JOC_ESPERA;
    m_cellMarked = Posicio(-1, -1);
    m_pos1 = Posicio(-1, -1);
    m_pos2 = Posicio(-1, -1);
    m_nNeighbours = 0;
    m_tempsFinal = 0;
    m_axisY = 0;
    //m_nameCandyObjectiu = m_partida.getCandyObjectiu().getCandyName();
}

/*
NOTES ERRORS:
Hi ha error alhora deliminar candys distribuidas en forma de T.
*/

void Joc::actualitza(int mousePosX, int mousePosY, bool mouseStatus, double deltaTime)
{
    int posX = mousePosX / CELL_H;
    int posY = mousePosY / CELL_W;
    Posicio cellObserved(-1, -1); //Indica la casella que marca en aquell moment el ratolí. Es diferent al m_cellMarked.
    bool cellIsObserved = false;
    Posicio posNul(-1, -1);

    m_partida.dibuixaPartida(m_cellMarked);

    if ((posX >= 1 && posX <= 10) && (posY >= 3 && posY <= 12))
    {
        cellObserved = Posicio(posY-3, posX-1);
        cellIsObserved = true;
    }

    switch (m_estat)
    {
    case ESTAT_JOC_ESPERA:
        if (cellIsObserved == true && mouseStatus)
        {
            m_cellMarked = cellObserved;
            Candy candyMarked = m_partida.getTauler().retornaCandyPosicio(m_cellMarked.getFila(), m_cellMarked.getColumna());
            m_CandyNameMarked = candyMarked.getCandyName();
            addNeighbours();            
            m_estat = ESTAT_JOC_INTERCANVI;
        }
        break;
    case ESTAT_JOC_INTERCANVI:
        if (mouseStatus)
        {
            GraphicManager::getInstance()->drawSprite(m_CandyNameMarked, mousePosX, mousePosY, true);

        }
        else if (!mouseStatus && cellIsObserved && cellObserved != m_cellMarked)
        {
            bool trobat = false;
            int i = 0;
            while (i < m_nNeighbours && !trobat)
            {
                if (cellObserved == m_neighbourCells[i])
                    trobat = true;
                else
                    i++;
            }
            if (trobat)
            {
                m_pos1 = m_cellMarked;
                m_pos2 = cellObserved;
                m_cellMarked = posNul;
                m_partida.iniciaMoviment(m_pos1, m_pos2);
                if (m_partida.getMatch() == true)
                {
                    m_estat = ESTAT_JOC_MOVIMENTS;
                }
                else
                {
                    m_partida.getTauler().intercanviarCaramels(m_pos1, m_pos2);
                    m_estat = ESTAT_JOC_ESPERA;
                    m_cellMarked = posNul;
                    alliberaNeigbours();
                }
            }
        }
        else
        {
            m_estat = ESTAT_JOC_ESPERA;
            m_cellMarked = posNul;
            alliberaNeigbours();
        }
        break;

    case ESTAT_JOC_MOVIMENTS:
        m_temps += deltaTime;
        if (m_temps > TEMPS_PAUSA)
        {
            m_visible = !m_visible;
            m_temps = 0.0;
            bool continua = m_partida.continuaMoviment();
            if (!continua)
            {
                if (m_partida.finalPartida())
                    m_estat = ESTAT_FINAL;
                else
                {
                    m_estat = ESTAT_JOC_ESPERA;
                    m_partida.finalMoviment();
                    m_nNeighbours = 0;
                }
            }

        }
        break;
    case ESTAT_FINAL:
        GraphicManager::getInstance()->drawSprite(IMAGE_BACK_GROUND_SEMI_TRANSPARENT, 0, 0, false);
        int centeredX = 300;
        int centeredY = 350;
        
        m_tempsFinal += deltaTime;
        if (m_axisY < centeredY && m_tempsFinal >= 0.005)
        {
            m_tempsFinal = 0;
            m_axisY++;
        }
        if (m_partida.getJugadorGuanya())
            GraphicManager::getInstance()->drawSprite(IMAGE_YOU_WIN, centeredX, m_axisY, true);
        else
            GraphicManager::getInstance()->drawSprite(IMAGE_YOU_LOSE, centeredX, m_axisY, true);

        if (mouseStatus)
        {
            m_estat = ESTAT_PREGUNTA;
        }
     
    }

    /*string msg = "X: " + to_string(mousePosX) + ", Y: " + to_string(mousePosY);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, FINAL_INIT_X, FINAL_INIT_Y, 1.0, msg);*/
    string msgMoviments = "Moviments: " + to_string(m_partida.getNMovimentsObjectiu());
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, MOVIMENTS_INIT_X, MOVIMENTS_INIT_Y - 30, 1.0, msgMoviments);
    string msgPuntuacio = "Puntuacio: " + to_string(m_partida.getTauler().getPuntuacioJugador());
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, MOVIMENTS_INIT_X, MOVIMENTS_INIT_Y + 20, 1.0, msgPuntuacio);
    string msgObjectiuRestants = "Objectiu       :" + to_string(m_partida.getTauler().getNCandyRestants());
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, OBJECTIU_INIT_X - 200, OBJECTIU_INIT_Y + 10, 1.0, msgObjectiuRestants);
    GraphicManager::getInstance()->drawSprite(m_partida.getCandyObjectiu().getCandyName(), OBJECTIU_INIT_X - 84, OBJECTIU_INIT_Y + 10, false);


    //TODO 1: Interactuar amb la crida per dibuixar gràfics (sprites).
    // 	      Dibuixar a pantalla el fons i el gràfic amb el tauler buit.
    //------------------------------------------------------------------
    

    //TODO 1.1 Afegir l'include de GraphicManager --> #include "GraphicManager.h"
    //TODO 1.2 Fer la crida de dibuixar un sprite --> GraphicManager::getInstance()->drawSprite(image, posX, posY, centered);
    //	    Per començar podem cridar el drawSprite amb els params --> 
    //          (IMAGE_BACKGROUND,0,0, false) i 
    //          (IMAGE_BOARD, CELL_INIT_X, CELL_INIT_Y, false)

    
    

    //TODO 1.3: Dibuixar a pantalla el gràfic amb el tauler i un caramel blau centrat a la posició (2,2) del tauler




    
    //TODO 2: Interacció amb el mouse
    //------------------------------------------
    // TODO 2.1: Dibuixar un caramel blau centrat a la posició (2,2) del tauler només si estem pressionant el botó esquerre del mouse
    //          Si no l'estem pressionant només s'ha de dibuixar el tauler sense el caramel

 



    // TODO 2.2 Si estem pressionant el botó esquerre del mouse, dibuixar un caramel blau centrat a la posició del tauler on tenim el mouse
    //          Si no l'estem pressionant només s'ha de dibuixar el tauler sense el caramel



    //TODO 3: Introduir un temps d'espera
    //-----------------------------------
    // Dibuixar un caramel blau a la posicio (2,2) del tauler. Eliminar-lo quan hagi passat mig segon. 
    // Tornar-lo a dibuixar al cap de mig segon i anar repetint el cicle eliminar/dibuixar cada mig segon


 
    
    // TODO 4: Imprimir text per pantalla
    //------------------------------------------
    // TODO 4.1: Imprimir les coordenades de la posició actual del ratolí a sota del tauler




    //TODO 5: Mostrar l’estat inicial del joc amb tots els caramels col·locats a la seva posició inicial
    //-----------------------------------------
 



}

//NOTA D'ACTUALITZACIÓ: Dins dels claudators hi havia un 0. Això feia que només hi hagués un element dins de l'array
//de neighboursCells. Ho he canviat per m_nNeighbours.
void Joc::addNeighbours()
{
    if (m_cellMarked.getFila() - 1 >= 0)
    {
        m_neighbourCells[m_nNeighbours] = Posicio(m_cellMarked.getFila() - 1, m_cellMarked.getColumna());
        m_nNeighbours++;
    }
    if (m_cellMarked.getFila() + 1 < MAX_FILES)
    {
        m_neighbourCells[m_nNeighbours] = Posicio(m_cellMarked.getFila() + 1, m_cellMarked.getColumna());
        m_nNeighbours++;
    }
    if (m_cellMarked.getColumna() - 1 >= 0)
    {
        m_neighbourCells[m_nNeighbours] = Posicio(m_cellMarked.getFila(), m_cellMarked.getColumna() - 1);
        m_nNeighbours++;
    }
    if (m_cellMarked.getColumna() + 1 < MAX_COLUMNES)
    {
        m_neighbourCells[m_nNeighbours] = Posicio(m_cellMarked.getFila(), m_cellMarked.getColumna() + 1);
        m_nNeighbours++;
    }
}

void Joc::alliberaNeigbours()
{
    m_nNeighbours = 0;
    for (int i = 0; i < 4; i++)
    {
        m_neighbourCells[i] = Posicio(-1, -1);
    }
}



