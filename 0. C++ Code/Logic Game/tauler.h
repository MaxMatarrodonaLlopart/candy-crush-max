#ifndef TAULER_H
#define TAULER_H
#include "candy.h"
#include "posicio.h"

using namespace std;

class Tauler
{
public:
	Tauler();
	void inicialitza();

	void intercanviarCaramels(const Posicio& posCandy1, const Posicio& posCandy2);
	bool candysAliniats(Posicio Coordenada, TipusMatch tipusMatch, const ColorCandy& colorVei);
	void inicialitzaCadaCasellaTauler(const int& i, const int& j, const Candy& candy);
	Candy retornaCandyPosicio(const int& fila, const int& columna);

	void eliminarCandys(); //Eliminar les coordenades pasades com a parámetre.
	void desplacamentCandys();
	void aparicioCandys(); //(Te espai per millorar eficiencia)
	void candyRatllat(const Candy& candyR, const Posicio& coordenades);
	bool buscarCoordenadaDelete(const Posicio& coordenada) const;
	bool comprobarNewMatchings();
	void movimentJugador(const Posicio& pos1, const Posicio& pos2);
	void buidarAtributs();
	void setNexColor(int nextColor) { m_nextColor = nextColor; }
	void dibuixaTauler(const Posicio& cellMarked);
	void setCandyObjectiu(const ColorCandy& color) { m_colorObjectiu = color; }
	void setNCandyRestants(const int& numObjectiu) { m_nCandyRestants = numObjectiu; }
	int getNCandyRestants() const { return m_nCandyRestants; }
	int getPuntuacioJugador() const { return m_puntuacioJugador; }

private:
	Candy m_tauler[MAX_FILES][MAX_COLUMNES];
	Posicio m_coorDelete[MAX_CANDYS_TAULER];
	int m_midaCoorDelete; //Amb això ja no fa falta passar per paràmetres la mida a cada rato
	Posicio m_newCandyRatllat[2];
	Candy m_newCandyRatllatTipus[2];
	Direccio m_direccio;
	int m_nextColor;
	ColorCandy m_colorObjectiu;
	int m_nCandyRestants;
	int m_puntuacioJugador;
	Posicio m_newCandyTutti[2];

	void comprobarVeiDreta(const Candy m_tauler[MAX_FILES][MAX_COLUMNES], Posicio coordenada, int& contador, Posicio& ultimaEntrada, bool& candyIgual);
	void comprobarVeiEsquerra(const Candy m_tauler[MAX_FILES][MAX_COLUMNES], Posicio coordenada, int& contador, bool& candyIgual);
	void comprobarVeiAdalt(const Candy m_tauler[MAX_FILES][MAX_COLUMNES], Posicio coordenada, int& contador, Posicio& ultimaEntrada, bool& candyIgual);
	void comprobarVeiAbaix(const Candy m_tauler[MAX_FILES][MAX_COLUMNES], Posicio coordenada, int& contador, bool& candyIgual);
	bool eliminarCandysHoritzontalsAlineats(int& contador, const Posicio& coordenada, Posicio ultimaEntrada, const TipusMatch& tipusMatch);
	bool eliminarCandysVerticalsAlineats(int& contador, const Posicio& coordenada, Posicio ultimaEntrada, const TipusMatch& tipusMatch);
	bool caramelEsRatllat(const Candy& candy);
	void afegirCandyRatllatJugador(const Posicio& coordenada, const ColorCandy& color);
	void afegirCandyRatllatMaquina(const Posicio& coordenada, const ColorCandy& color, const Direccio& direccioAliniacio);
	void aparicioCandysRatllats();
	void afegirCandyTutti(const Posicio& coordenada);
	void aparicioCandyTutti();
	void eliminaCandyTutti(const ColorCandy& colorVei);

 };

#endif

