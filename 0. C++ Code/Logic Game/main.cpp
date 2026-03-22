//
//  main.cpp
//
//  Copyright � 2018 Compiled Creations Limited. All rights reserved.
//

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__) || defined  (_WIN64)

#include <iostream>
//Definicio necesaria per poder incloure la llibreria i que trobi el main
#define SDL_MAIN_HANDLED
#include <windows.h>
//Llibreria grafica
#include "../Graphic Lib/libreria.h"
#include "../Graphic Lib/NFont/NFont.h"
#include <conio.h>      /* getch */ 

#elif __APPLE__
//Llibreria grafica
#include "../Graphic Lib/libreria.h"
#include "../Graphic Lib/NFont/NFont.h"
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdocumentation"
#include <SDL2/SDL.h>
#pragma clang diagnostic pop

#endif

#include "./Joc.hpp"
#include "./InfoJoc.h"
#include "./menu.h"


int main(int argc, const char* argv[])
{
    //Instruccions necesaries per poder incloure la llibreria i que trobi el main
    SDL_SetMainReady();
    SDL_Init(SDL_INIT_VIDEO);

    //Inicialitza un objecte de la classe Screen que s'utilitza per gestionar la finestra grafica
    Screen pantalla(SCREEN_SIZE_X, SCREEN_SIZE_Y);
    //Mostrem la finestra grafica
    pantalla.show();

    Uint64 NOW2 = SDL_GetPerformanceCounter();
    Uint64 LAST2 = 0;
    double deltaTime2 = 0;

    Menu menu = Menu();
    do
    {
        LAST2 = NOW2;
        NOW2 = SDL_GetPerformanceCounter();
        deltaTime2 = (double)((NOW2 - LAST2) / (double)SDL_GetPerformanceFrequency());

        // Captura tots els events de ratolí i teclat de l'ultim cicle
        pantalla.processEvents();

        bool mouseStatus = Mouse_getBtnLeft();
        int mousePosX = Mouse_getX();
        int mousePosY = Mouse_getY();
        menu.menuActualitza(mousePosX, mousePosY, mouseStatus, deltaTime2);
        pantalla.update();

        string nivellsText = "";
        if (menu.getNivell() == NIVELL_1)
        {
            nivellsText = "data/Games/partida_nivell_1.txt";
        }
        else if (menu.getNivell() == NIVELL_2)
        {
            nivellsText = "data/Games/partida_nivell_2.txt";
        }
        else
        {
            nivellsText = "data/Games/partida_nivell_3.txt";
        }

        //Per evitar errors del codi al captura el moviment i estatus del ratolí, obliga al programa a esperar.
        tempsEspera(pantalla);
        while (menu.getEstat() == ESTAT_JOC)
        {
            //Funcio normal del main original.
            Joc game;
            game.inicialitza(nivellsText);
            Uint64 NOW = SDL_GetPerformanceCounter();
            Uint64 LAST = 0;
            double deltaTime = 0;
            if (game.getEstatJoc() != ESTAT_PREGUNTA) {

                do
                {
                    LAST = NOW;
                    NOW = SDL_GetPerformanceCounter();
                    deltaTime = (double)((NOW - LAST) / (double)SDL_GetPerformanceFrequency());

                    // Captura tots els events de ratolí i teclat de l'ultim cicle
                    pantalla.processEvents();

                    bool mouseStatus = Mouse_getBtnLeft();
                    int mousePosX = Mouse_getX();
                    int mousePosY = Mouse_getY();
                    game.actualitza(mousePosX, mousePosY, mouseStatus, deltaTime);

                    // Actualitza la pantalla
                    pantalla.update();

                } while (game.getEstatJoc() != ESTAT_PREGUNTA && !Keyboard_GetKeyTrg(KEYBOARD_ESCAPE));
                //El while ha cambiat afegint un condició per preguntar l'estat del joc. Es quan acaba la paratida o es clicla esc.
            }
            tempsEspera(pantalla);

            //Mostra el menu de final de partida o ESC. Recicla el codi del main original.
            menu.setEstat(ESTAT_MENU_PREGUNTA);
            Uint64 NOW3 = SDL_GetPerformanceCounter();
            Uint64 LAST3 = 0;
            double deltaTime3 = 0;
            while (menu.getEstat() == ESTAT_MENU_PREGUNTA)
            {
                LAST3 = NOW3;
                NOW3 = SDL_GetPerformanceCounter();
                deltaTime3 = (double)((NOW3 - LAST3) / (double)SDL_GetPerformanceFrequency());
                pantalla.processEvents();
                bool mouseStatusPregunta = Mouse_getBtnLeft();
                int mousePosXPregunta = Mouse_getX();
                int mousePosYPregunta = Mouse_getY();
                menu.menuFinal(mousePosXPregunta, mousePosYPregunta, mouseStatusPregunta, deltaTime3);
                pantalla.update();
            }

            //Espera de pantalla
            tempsEspera(pantalla);
        }
        
    } while (menu.getEstat() != ESTAT_FINAL_PARTIDA && !Keyboard_GetKeyTrg(KEYBOARD_ESCAPE));

    //Instruccio necesaria per alliberar els recursos de la llibreria 
    SDL_Quit();
    return 0;
}

