#ifndef DEFINICIONS_H
#define DEFINICIONS_H

//////////////////////////////////////////////////////////////////
//      Afegir Includes necessaris de tot el programa aqui:     //
//////////////////////////////////////////////////////////////////
#include <fstream>
#include <iostream>


using namespace std;

//////////////////////////////////////////////////////////////////

typedef enum
{
    VERD,
    LILA,
    BLAU,
    TARONJA,
    VERMELL,
    GROC,
    COLOR_TUTTI,
    NO_COLOR
} ColorCandy;

typedef enum
{
    NORMAL,
    RATLLAT_HORIZONTAL,
    RATLLAT_VERTICAL,
    TIPUS_TUTTI,
    NO_TIPUS
} TipusCandy;

//inicialitzar amb no tipus i no color el tauler

typedef enum
{
    MATCHING_PRIMARI,
    MATCHING_SECUNDARI
} TipusMatch;

typedef enum
{
    HORIZONTAL,
    VERTICAL,
    DESCONEGUDA
} Direccio; 

const int MAX_FILES = 10;
const int MAX_COLUMNES = 10;
const int MIN_MATCHING = 3;
const int MIN_CARAMEL_ESPECIAL = 4;
const int NUM_COLORS = 6;
const int MAX_CANDYS_TAULER = MAX_FILES * MAX_COLUMNES;


#endif
