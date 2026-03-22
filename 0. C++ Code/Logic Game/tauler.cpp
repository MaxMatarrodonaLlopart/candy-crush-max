#include "tauler.h"


Tauler::Tauler()
{
	int k = 0;
	for (int i = 0; i < MAX_FILES; i++)
	{
		for (int j = 0; j < MAX_COLUMNES; j++)
		{
			m_tauler[i][j] = Candy();
			m_coorDelete[k] = Posicio();
			k++;
		}
	}
	for (int j = 0; j < 2; j++)
	{
		m_newCandyRatllat[j] = Posicio();
		m_newCandyRatllatTipus[j] = Candy(); //guarda el candy, no només el seu atribut tipus
	}
	m_direccio = DESCONEGUDA;
	m_midaCoorDelete = 0;
	m_nextColor = 0;
	m_colorObjectiu = NO_COLOR;
	m_nCandyRestants = 0;
	m_puntuacioJugador = 0;
}

void Tauler::inicialitza()
{
	int k = 0;
	for (int i = 0; i < MAX_FILES; i++)
	{
		for (int j = 0; j < MAX_COLUMNES; j++)
		{
			m_tauler[i][j] = Candy();
			m_coorDelete[k] = Posicio();
			k++;
		}
	}
	for (int j = 0; j < 2; j++)
	{
		m_newCandyRatllat[j] = Posicio();
		m_newCandyRatllatTipus[j] = Candy(); //guarda el candy, no només el seu atribut tipus
	}
	m_direccio = DESCONEGUDA;
	m_midaCoorDelete = 0;
	m_nextColor = 0;
}

void Tauler::inicialitzaCadaCasellaTauler(const int& i, const int& j, const Candy& candy)
{
	m_tauler[i][j] = candy;
}

void Tauler::intercanviarCaramels(const Posicio& posCandy1, const Posicio& posCandy2)
{
	Candy aux = m_tauler[posCandy1.getFila()][posCandy1.getColumna()];
	m_tauler[posCandy1.getFila()][posCandy1.getColumna()].copiarCandy(m_tauler[posCandy2.getFila()][posCandy2.getColumna()]);
	m_tauler[posCandy2.getFila()][posCandy2.getColumna()].copiarCandy(aux);
}

bool Tauler::candysAliniats(Posicio coordenada, TipusMatch tipusMatch, const ColorCandy& colorVei) 
{
	bool candyIgual = true, match[2] = { false, false };
	int contadorIgualHoritzontal = 1;
	int contadorIgualVertical = 1;
	Posicio ultimaEntradaHoritzontal = coordenada;
	Posicio ultimaEntradaVertical = coordenada;

	if (tipusMatch == MATCHING_PRIMARI && retornaCandyPosicio(coordenada.getFila(), coordenada.getColumna()).getColor() == COLOR_TUTTI)
	{
		m_coorDelete[m_midaCoorDelete++] = coordenada;
		eliminaCandyTutti(colorVei);
	}
	else
	{
		comprobarVeiDreta(m_tauler, coordenada, contadorIgualHoritzontal, ultimaEntradaHoritzontal, candyIgual);
		comprobarVeiEsquerra(m_tauler, coordenada, contadorIgualHoritzontal, candyIgual);
		comprobarVeiAdalt(m_tauler, coordenada, contadorIgualVertical, ultimaEntradaVertical, candyIgual);
		comprobarVeiAbaix(m_tauler, coordenada, contadorIgualVertical, candyIgual);
	}
	
	match[0] = eliminarCandysHoritzontalsAlineats(contadorIgualHoritzontal, coordenada, ultimaEntradaHoritzontal, tipusMatch);
	match[1] = eliminarCandysVerticalsAlineats(contadorIgualVertical, coordenada, ultimaEntradaVertical, tipusMatch);

	if (match[0] || match[1])
		return true;
	else
		return false;
}


void Tauler::eliminarCandys()
{
	for (int i = 0; i < m_midaCoorDelete; i++)
	{
		int fila = m_coorDelete[i].getFila();
		int colu = m_coorDelete[i].getColumna();
		if (m_tauler[fila][colu].getColor() == m_colorObjectiu)
		{
			m_nCandyRestants--;
		}
		m_tauler[fila][colu] = Candy();
		m_puntuacioJugador += 10;
	}
}

void Tauler::desplacamentCandys()
{
	//Afegir els nous candis ratllats abans d'afegir els normals.
	aparicioCandyTutti();
	aparicioCandysRatllats();
		

	//files
	for (int k = m_midaCoorDelete; k > 0; k--)
	{
		for (int i = MAX_FILES - 1; i > 0; i--)
			{
				for (int j = 0; j < MAX_COLUMNES; j++)
				{
					if (m_tauler[i][j] == Candy() && !(m_tauler[i - 1][j] == Candy()) && m_tauler[i][j].getColor() != COLOR_TUTTI)
					{
						Posicio pos1 = Posicio(i, j);
						Posicio pos2 = Posicio(i - 1, j);
						intercanviarCaramels(pos1, pos2);
					}
				}
			}
	}
	for (int i = 0; i < m_midaCoorDelete; i++)
	{
		m_coorDelete[i].allibera();
	}
	m_midaCoorDelete = 0;
	m_newCandyRatllat[0].allibera();
	m_newCandyRatllat[1].allibera();
	m_newCandyRatllatTipus[0].copiarCandy(Candy());
	m_newCandyRatllatTipus[1].copiarCandy(Candy());
}

void Tauler::candyRatllat(const Candy& candyR, const Posicio& coordenades)
{
	TipusCandy direccio = candyR.getTipus();
	int fila = coordenades.getFila();
	int colum = coordenades.getColumna();
	switch (direccio)
	{
	case RATLLAT_HORIZONTAL:
		
		for (int i = 0; i < MAX_COLUMNES; i++)
		{
			Posicio auxPerComprobar = Posicio(fila, i);
			if (!buscarCoordenadaDelete(auxPerComprobar))
			{
				m_coorDelete[m_midaCoorDelete++] = auxPerComprobar;
				if (m_tauler[fila][i].getTipus() == RATLLAT_HORIZONTAL ||
					m_tauler[fila][i].getTipus() == RATLLAT_VERTICAL)
				{
					candyRatllat(m_tauler[fila][i], auxPerComprobar);
				}
			}

		
		}
		break;
	case RATLLAT_VERTICAL:
		
		for (int i = 0; i < MAX_FILES; i++)
		{
			Posicio comprobar = Posicio(i, colum);
			if (!buscarCoordenadaDelete(comprobar))
			{
				m_coorDelete[m_midaCoorDelete++] = comprobar;
				if (m_tauler[i][colum].getTipus() == RATLLAT_HORIZONTAL ||
					m_tauler[i][colum].getTipus() == RATLLAT_VERTICAL)
				{
					candyRatllat(m_tauler[i][colum], comprobar);
				}
			}
		}
		break;
	//default:
		//cout << endl << "Error: Caramel no es ratllat!!" << endl;
	}
}

bool Tauler::buscarCoordenadaDelete(const Posicio& coordenada) const
{
	bool trobat = false;
	int i = 0;
	while (i < m_midaCoorDelete && !trobat)
	{
		if (coordenada == m_coorDelete[i])
			trobat = true;
		else
			i++;
	}
	return trobat;
}

//Ordre: R O Y B G P
void Tauler::aparicioCandys()
{
	Candy ordreCandys[NUM_COLORS] = { Candy(VERMELL, NORMAL), Candy(TARONJA, NORMAL), Candy(GROC, NORMAL), 
							Candy(BLAU, NORMAL), Candy(VERD, NORMAL), Candy(LILA, NORMAL) };
	for (int fila = MAX_FILES - 1; fila >= 0; fila--)
	{
		for (int colum = 0; colum < MAX_COLUMNES; colum++)
		{	

			if (m_tauler[fila][colum] == Candy())
			{
				m_tauler[fila][colum] = ordreCandys[m_nextColor++];
			}

			if (m_nextColor == NUM_COLORS)
				m_nextColor = 0;
		}
	}
}

void Tauler::comprobarVeiDreta(const Candy m_tauler[MAX_FILES][MAX_COLUMNES], Posicio coordenada, int& contador, Posicio& ultimaEntrada, bool& candyIgual)
{
	do
	{
		if ((coordenada.getColumna() + 1) < MAX_COLUMNES && 
			m_tauler[coordenada.getFila()][coordenada.getColumna()] == m_tauler[coordenada.getFila()][coordenada.getColumna() + 1])
		{
			contador++;
			ultimaEntrada.setFila(coordenada.getFila());
			ultimaEntrada.setColumna(coordenada.getColumna() + 1);
			coordenada.setColumna(coordenada.getColumna() + 1);
			candyIgual = true;
		}
		else
			candyIgual = false;
	} while (candyIgual);
}

void Tauler::comprobarVeiEsquerra(const Candy m_tauler[MAX_FILES][MAX_COLUMNES], Posicio coordenada, int& contador, bool& candyIgual)
{
	do
	{
		if ((coordenada.getColumna() - 1) >= 0 &&
			m_tauler[coordenada.getFila()][coordenada.getColumna()] == m_tauler[coordenada.getFila()][coordenada.getColumna() - 1])
		{
			contador++;
			coordenada.setColumna(coordenada.getColumna() - 1);
			candyIgual = true;
		}
		else
			candyIgual = false;
	} while (candyIgual);
}

void Tauler::comprobarVeiAdalt(const Candy m_tauler[MAX_FILES][MAX_COLUMNES], Posicio coordenada, int& contador, Posicio& ultimaEntrada, bool& candyIgual)
{

	do
	{
		if ((coordenada.getFila() - 1 ) >= 0 && 
			 m_tauler[coordenada.getFila()][coordenada.getColumna()] == m_tauler[coordenada.getFila() - 1][coordenada.getColumna()])
		{
			contador++;
			ultimaEntrada.setFila(coordenada.getFila() - 1);
			// NO FA FALTA ultimaEntrada.setColumna(coordenada.getColumna())
			coordenada.setFila(coordenada.getFila() - 1);
			candyIgual = true;
		}
		else
			candyIgual = false;
	} while (candyIgual);

}

void Tauler::comprobarVeiAbaix(const Candy m_tauler[MAX_FILES][MAX_COLUMNES], Posicio coordenada, int& contador, bool& candyIgual)
{
	do
	{
		if ((coordenada.getFila() + 1) < MAX_FILES && 
			m_tauler[coordenada.getFila()][coordenada.getColumna()] == m_tauler[coordenada.getFila() + 1][coordenada.getColumna()])
		{
			contador++;
			coordenada.setFila(coordenada.getFila() + 1);
			candyIgual = true;
		}
		else
			candyIgual = false;
	} while (candyIgual);

}

bool Tauler::eliminarCandysHoritzontalsAlineats(int& contador, const Posicio& coordenada, Posicio ultimaEntrada, const TipusMatch& tipusMatch)
{
	bool match = false;
	if (contador >= 3)
	{
		for (int i = contador; i > 0; i--)
		{
			//Utilitzar apuntadors, serà mès fàcil de llegir xdddddd!!!!!!!!
			Posicio posicio = ultimaEntrada;
			if (!buscarCoordenadaDelete(posicio))
			{
				m_coorDelete[m_midaCoorDelete].setFila(ultimaEntrada.getFila());
				m_coorDelete[m_midaCoorDelete].setColumna(ultimaEntrada.getColumna());
				m_midaCoorDelete++;

				int fila = ultimaEntrada.getFila();
				int columna = ultimaEntrada.getColumna();
				if (caramelEsRatllat(m_tauler[fila][columna]))
				{
					candyRatllat(m_tauler[fila][columna], ultimaEntrada);
				}
				 //restem una pos horitzontal
			}
			if (i>1) //Comentari abaix en Vertical
					ultimaEntrada.setColumna(ultimaEntrada.getColumna() - 1);

		}
		//Se suma un 1 per evitar la posicio columna = -1
		//ultimaEntrada.setColumna(ultimaEntrada.getColumna() + 1);
		if (contador == 4)
		{
			ColorCandy colorC = m_tauler[coordenada.getFila()][coordenada.getColumna()].getColor();
			if (tipusMatch == MATCHING_PRIMARI)
			{
				afegirCandyRatllatJugador(coordenada, colorC);
			}
			else
			{
				Direccio direccioAliniacio = HORIZONTAL;
				afegirCandyRatllatMaquina(ultimaEntrada, colorC, direccioAliniacio);
			}

		}
		else if (contador >= 5)
			afegirCandyTutti(coordenada);
		match = true;
	}
	return match;
}

bool Tauler::eliminarCandysVerticalsAlineats(int& contador, const Posicio& coordenada, Posicio ultimaEntrada, const TipusMatch& tipusMatch)
{
	Posicio auxiliar = ultimaEntrada;
	bool match = false;
	if (contador >= 3)
	{
		for (int i = contador; i > 0; i--)
		{
			Posicio posicio = ultimaEntrada;
			if (!buscarCoordenadaDelete(posicio))
			{
				m_coorDelete[m_midaCoorDelete].setFila(ultimaEntrada.getFila());
				m_coorDelete[m_midaCoorDelete].setColumna(ultimaEntrada.getColumna());
				m_midaCoorDelete++;
				int fila = ultimaEntrada.getFila();
				int columna = ultimaEntrada.getColumna();
				if (caramelEsRatllat(m_tauler[fila][columna]))
				{
					candyRatllat(m_tauler[fila][columna], ultimaEntrada);
				}
			}
			if (i > 1) //Comentari: Per evitar sumar una fila més a ultima entrada quan ja arribat a 1. Això es per guardar la coordenada a on es posarà un caramel especial si esdevè el cas en que apareixi
					ultimaEntrada.setFila(ultimaEntrada.getFila() + 1);
		}
		if (contador == 4)
		{
			ColorCandy colorC = m_tauler[coordenada.getFila()][coordenada.getColumna()].getColor();
			if (tipusMatch == MATCHING_PRIMARI)
			{
				//Dirreccio direccioMovimentJugador = m_direccio;
				afegirCandyRatllatJugador(coordenada, colorC);
			}
			else
			{
				Direccio direccioAliniacio = VERTICAL;
				afegirCandyRatllatMaquina(auxiliar, colorC, direccioAliniacio);
			}
		}
		else if (contador >= 5)
			afegirCandyTutti(coordenada);
		match = true;
	}
	return match;
}


bool Tauler::caramelEsRatllat(const Candy& candy)
{
	if (candy.getTipus() == RATLLAT_HORIZONTAL || candy.getTipus() == RATLLAT_VERTICAL)
		return true;
	else
		return false;
}

void Tauler::afegirCandyRatllatJugador(const Posicio& coordenada, const ColorCandy& color) 
{
	int i = 0;
	bool trobat = false;
	while (i < 2 && !trobat)
	{
		if (m_newCandyRatllat[i] == Posicio(-1, -1))
		{
			m_newCandyRatllat[i].setFila(coordenada.getFila());
			m_newCandyRatllat[i].setColumna(coordenada.getColumna());
			m_newCandyRatllatTipus[i].setColor(color);
			if (m_direccio == HORIZONTAL)
				m_newCandyRatllatTipus[i].setTipus(RATLLAT_HORIZONTAL);
			else
				m_newCandyRatllatTipus[i].setTipus(RATLLAT_VERTICAL);
			trobat = true;
		}
		else i++;
	}	
}

//Es diferencia de l'anterior mètode per una linia/variable/paràmetre. Es poden ajuntar/combinar
void Tauler::afegirCandyRatllatMaquina(const Posicio& coordenadaAux, const ColorCandy& color, const Direccio& direccioAliniacio)
{
	int i = 0;
	bool trobat = false;
	while (i < 2 && !trobat)
	{
		if (m_newCandyRatllat[i] == Posicio(-1, -1))
		{
			m_newCandyRatllat[i].setFila(coordenadaAux.getFila());
			m_newCandyRatllat[i].setColumna(coordenadaAux.getColumna());
			m_newCandyRatllatTipus[i].setColor(color);
			if (direccioAliniacio == HORIZONTAL)
				m_newCandyRatllatTipus[i].setTipus(RATLLAT_HORIZONTAL);
			else
				m_newCandyRatllatTipus[i].setTipus(RATLLAT_VERTICAL);
			trobat = true;
		}
		else i++;
	}

}

void Tauler::aparicioCandysRatllats()
{
	for (int i = 0; i < 2; i++)
	{
		if (m_newCandyRatllat[i] != Posicio(-1, -1))
		{
			m_tauler[m_newCandyRatllat[i].getFila()][m_newCandyRatllat[i].getColumna()].copiarCandy(m_newCandyRatllatTipus[i]);
			m_newCandyRatllat[i].allibera();
		}
	}
}

//Mètode per comprobar nous matchings realitzats per la màquina
bool Tauler::comprobarNewMatchings()
{
	bool match = false;

	for (int i = 0; i < MAX_FILES; i++)
	{
		for (int j = 0; j < MAX_COLUMNES; j++)
		{
			Posicio pos(i, j);
			//Per evitar repeticions y millorar eficiencia
			bool jaEliminat = buscarCoordenadaDelete(pos);
			if (!jaEliminat && candysAliniats(pos, MATCHING_SECUNDARI, NO_COLOR)) //es va creant el coorDelete[].
				match = true;
		}
	}
	return match;
}

Candy Tauler::retornaCandyPosicio(const int& fila, const int& columna)
{
	return m_tauler[fila][columna];
}


//Identifica quin tipus de moviment ha realitzat el jugador. La variable s'utilitzarà en el mètode candysAlineats
void Tauler::movimentJugador(const Posicio& pos1, const Posicio& pos2)
{
	if (pos1.getColumna() == pos2.getColumna())
		m_direccio = VERTICAL;
	else if (pos1.getFila() == pos2.getFila())
		m_direccio = HORIZONTAL;
	else
		cout << endl << "Error: Les dues posicions no comparteixen ni columna ni fila." << endl;

}


//Métode per buidar l'array de les coordenades dels caramels a eliminar
void Tauler::buidarAtributs()
{
	for (int i = 0; i < m_midaCoorDelete; i++)
	{
		m_coorDelete[i].allibera();
	}
	m_midaCoorDelete = 0;
	for (int i = 0; i < 2; i++)
	{
		m_newCandyRatllat[i].allibera();
		m_newCandyRatllatTipus[i].copiarCandy(Candy());
	}
	m_direccio = DESCONEGUDA;
	m_nextColor = 0;
}


void Tauler::dibuixaTauler(const Posicio& cellMarked)
{
	GraphicManager::getInstance()->drawSprite(IMAGE_PLAYING_BACKGROUND, 0, 0, false);
	GraphicManager::getInstance()->drawSprite(IMAGE_BOARD, CELL_INIT_X, CELL_INIT_Y, false);
	for (int i = 0; i < MAX_FILES; i++)
	{
		for (int j = 0; j < MAX_COLUMNES; j++)
		{
			Posicio pos(i, j);
			if (pos != cellMarked)
				m_tauler[i][j].dibuixaCandy(pos);
		}
	}
}


void Tauler::afegirCandyTutti(const Posicio& coordenada)
{
	int i = 0;
	bool trobat = false;
	while (i<2 && !trobat)
	{
		if (m_newCandyTutti[i] == Posicio(-1, -1))
		{
			m_newCandyTutti[i].setFila(coordenada.getFila());
			m_newCandyTutti[i].setColumna(coordenada.getColumna());
			trobat = true;
		}
		else i++;
	}
}

void Tauler::aparicioCandyTutti()
{
	for (int i = 0; i < 2; i++)
	{
		if (m_newCandyTutti[i] != Posicio(-1, -1))
		{
			m_tauler[m_newCandyTutti[i].getFila()][m_newCandyTutti[i].getColumna()].copiarCandy(Candy(COLOR_TUTTI, TIPUS_TUTTI));
			m_newCandyTutti[i].allibera();
		}
	}
}

void Tauler::eliminaCandyTutti(const ColorCandy& colorVei)
{
	for (int i = 0; i < MAX_FILES; i++)
	{
		for (int j = 0; j < MAX_COLUMNES; j++)
		{
			if (m_tauler[i][j].getColor() == colorVei)
			{
				m_coorDelete[m_midaCoorDelete++] = Posicio(i, j);
				if (caramelEsRatllat(m_tauler[i][j]))
				{
					candyRatllat(m_tauler[i][j], Posicio(i, j));
				}
			}

		}
	}
	
}
