#include "menu.h"


void Menu::menuActualitza(int mousePosX, int mousePosY, bool mouseStatus, double deltaTime)
{
    int centreX = 300;
    int centreY = 350;
    string msgNivell1 = "Nivell 1";
    string msgNivell2 = "Nivell 2";
    string msgNivell3 = "Nivell 3";

    m_tempsMenuMostra += deltaTime;
    if (m_tempsMenuMostra > 0.001 && m_menuAxisY <= 240)
    {
        m_menuAxisY += 3;
    }

    int centreYEnMoviment = m_menuAxisY + 110;
    GraphicManager::getInstance()->drawSprite(IMAGE_MENU_BACKGROUND, 0, 0, false);
    GraphicManager::getInstance()->drawSprite(IMAGE_MENU_RECTANGLE, centreX, centreYEnMoviment, true);
    GraphicManager::getInstance()->drawSprite(IMAGE_MENU_BARRA, centreX, centreYEnMoviment - 80, true);
    GraphicManager::getInstance()->drawSprite(IMAGE_MENU_BARRA, centreX, centreYEnMoviment, true);
    GraphicManager::getInstance()->drawSprite(IMAGE_MENU_BARRA, centreX, centreYEnMoviment + 80, true);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, centreX - 70, centreYEnMoviment - 115, 1.5, msgNivell1);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, centreX - 70, centreYEnMoviment - 35, 1.5, msgNivell2);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, centreX - 70, centreYEnMoviment + 45, 1.5, msgNivell3);

    int casellaAmpladaEsq = 190;
    int casellaAmpladaDret = 410;
    switch (m_estat)
    {
    case ESTAT_ESPERA:
        if (mouseStatus && mousePosX >= casellaAmpladaEsq && mousePosX <= casellaAmpladaDret)
        {
            int casellaAltura = 65;
            int cas1Pos = m_menuAxisY;
            int cas1PosBaix = cas1Pos + casellaAltura;
            int cas2Pos = m_menuAxisY + 80;
            int cas2PosBaix = cas2Pos + casellaAltura;
            int cas3Pos = m_menuAxisY + 160;
            int cas3PosBaix = cas3Pos + casellaAltura;
            if (mousePosY >= cas1Pos && mousePosY <= cas1PosBaix)
            {
                m_estat = ESTAT_JOC;
                m_nivell = NIVELL_1;
            }
            else if (mousePosY >= cas2Pos && mousePosY <= cas2PosBaix)
            {
                m_estat = ESTAT_JOC;
                m_nivell = NIVELL_2;
            }
            else if (mousePosY >= cas3Pos && mousePosY <= cas3PosBaix)
            {
                m_estat = ESTAT_JOC;
                m_nivell = NIVELL_3;
            }

        }
    default:
        break;
    }


    /*string msg = "X: " + to_string(mousePosX) + ", Y: " + to_string(mousePosY);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, FINAL_INIT_X, FINAL_INIT_Y, 1.0, msg);*/
}

void Menu::menuFinal(int mousePosX, int mousePosY, bool mouseStatus, double deltaTime)
{
    int centreX = 300;
    int centreY = 350;
    string msgTornar = "MENU";
    string msgAcabar= "FINALITZAR";
    string msgReiniciar = "REINICIAR";
    GraphicManager::getInstance()->drawSprite(IMAGE_PLAYING_BACKGROUND, 0, 0, false);
    GraphicManager::getInstance()->drawSprite(IMAGE_BACK_GROUND_SEMI_TRANSPARENT, 0, 0, false);
    GraphicManager::getInstance()->drawSprite(IMAGE_MENU_RECTANGLE, centreX, centreY, true);
    GraphicManager::getInstance()->drawSprite(IMAGE_MENU_BARRA, centreX, centreY - 80, true);
    GraphicManager::getInstance()->drawSprite(IMAGE_MENU_BARRA, centreX, centreY, true);
    GraphicManager::getInstance()->drawSprite(IMAGE_MENU_BARRA, centreX, centreY + 80, true);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, centreX - 90, centreY - 20, 1.0, msgTornar);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, centreX - 90, centreY - 100, 1.0, msgReiniciar);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, centreX - 90, centreY + 60, 1.0, msgAcabar);

    int casellaAmpladaEsq = 190;
    int casellaAmpladaDret = 410;
    switch (m_estat)
    {
    case ESTAT_MENU_PREGUNTA:
        m_tempsMenu += deltaTime;
        if (m_tempsMenu > TEMPS_PAUSA)
        {
            m_tempsMenu = 0.0;
            
            if (mouseStatus && mousePosX >= casellaAmpladaEsq && mousePosX <= casellaAmpladaDret)
            {
                int casellaAltura = 65;
                int cas1Pos = 240;
                int cas1PosBaix = cas1Pos + casellaAltura;
                int cas2Pos = 320;
                int cas2PosBaix = cas2Pos + casellaAltura;
                int cas3Pos = 400;
                int cas3PosBaix = cas3Pos + casellaAltura;
                if (mousePosY >= cas1Pos && mousePosY <= cas1PosBaix)
                {
                    m_nivell = m_nivell;
                    m_estat = ESTAT_JOC;
                }
                else if (mousePosY >= cas2Pos && mousePosY <= cas2PosBaix)
                {
                    m_estat = ESTAT_ESPERA;
                    m_nivell = NO_NIVELL;
                }
                else if (mousePosY >= cas3Pos && mousePosY <= cas3PosBaix)
                {
                    m_estat = ESTAT_FINAL_PARTIDA;
                    m_nivell = NO_NIVELL;
                }
            }

        }
    default:
        break;
    }


    /*string msg = "X: " + to_string(mousePosX) + ", Y: " + to_string(mousePosY);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, FINAL_INIT_X, FINAL_INIT_Y, 1.0, msg);*/
}



void tempsEspera(Screen& pantalla)
{
    double tempsEspera = 0.0;
    Uint64 NOW4 = SDL_GetPerformanceCounter();
    Uint64 LAST4 = 0;
    double deltaTime4 = 0;
    while (tempsEspera <= 0.05)
    {
        LAST4 = NOW4;
        NOW4 = SDL_GetPerformanceCounter();
        deltaTime4 = (double)((NOW4 - LAST4) / (double)SDL_GetPerformanceFrequency());

        pantalla.processEvents();
        tempsEspera += deltaTime4;
    }
}