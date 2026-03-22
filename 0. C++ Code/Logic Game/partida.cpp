#include "partida.h"


Partida::Partida()
{
	m_tauler.inicialitza();
	m_candyObjectiu = Candy();
	m_nCandysObjectiu = 0;
	m_nMovimentsObjectiu = 0;
	m_match = false;
	m_actionCount = 0;
	m_machineTurn = false;
	m_newMatchings = false;
	m_jugadorGuanya = false;
}

void Partida::inicialitza(const string& nomFitxer)
{
	m_tauler.inicialitza();

	ifstream fitxer;

	fitxer.open(nomFitxer);

	if (fitxer.is_open())
	{
		Candy candy;
		fitxer >> m_candyObjectiu >> m_nCandysObjectiu >> m_nMovimentsObjectiu;
		fitxer >> candy;

		while (!fitxer.eof())
		{
			for (int i = 0; i < MAX_FILES; i++)
			{
				for (int j = 0; j < MAX_COLUMNES; j++)
				{
					m_tauler.inicialitzaCadaCasellaTauler(i, j, candy);
					fitxer >> candy;
				}
			}
			
		}
	}
	m_tauler.setCandyObjectiu(m_candyObjectiu.getColor());
	m_tauler.setNCandyRestants(m_nCandysObjectiu);
	fitxer.close();
}

//trencar la funcio
/*bool Partida::fesMoviment(const Posicio& pos1, const Posicio& pos2)
{
	iniciaMoviment(pos1, pos2);

	bool enMoviment = false;

	if (m_match)
		enMoviment = continuaMoviment();
	else
		m_tauler.intercanviarCaramels(pos1, pos2);

	if (!enMoviment)
	{
		m_match = false;
		m_actionCount = 0;
		m_machineTurn = false;
		m_newMatchings = false;
	}
	return enMoviment;
}
*/


void Partida::iniciaMoviment(const Posicio& pos1, const Posicio& pos2)
{
	m_tauler.intercanviarCaramels(pos1, pos2);
	m_tauler.movimentJugador(pos1, pos2);
	ColorCandy colorVei;
	bool candysAlineats1 = false;
	bool candysAlineats2 = false;
	bool hiHaTutti = false;
	colorVei = m_tauler.retornaCandyPosicio(pos2.getFila(), pos2.getColumna()).getColor();
	if (colorVei == COLOR_TUTTI)
		hiHaTutti = true;
	candysAlineats1 = m_tauler.candysAliniats(pos1, MATCHING_PRIMARI, colorVei);
	colorVei = m_tauler.retornaCandyPosicio(pos1.getFila(), pos1.getColumna()).getColor();
	if (colorVei == COLOR_TUTTI)
		hiHaTutti = true;
	candysAlineats2 = m_tauler.candysAliniats(pos2, MATCHING_PRIMARI, colorVei);
	bool match = (candysAlineats1 || candysAlineats2 || hiHaTutti);

	if (match)
		m_nMovimentsObjectiu--;
	m_match = match;
}

bool Partida::continuaMoviment()
{
	bool accio = true;
	if (!m_machineTurn)
	{
		continuaMovimentSwitch();
		m_actionCount++;
		if (m_actionCount >= 3)
			m_machineTurn = true;
	}
	else if (m_actionCount >= 3)
	{
		m_actionCount = 0;
		m_newMatchings = m_tauler.comprobarNewMatchings();
	}
	else if (m_newMatchings)
	{
		continuaMovimentSwitch();
		m_actionCount++;
	}
	else
		accio = false;

	return accio;
}

void Partida::continuaMovimentSwitch()
{
	switch (m_actionCount)
	{
	case 0:
		m_tauler.eliminarCandys();
		break;
	case 1:
		m_tauler.desplacamentCandys();
		break;
	case 2:
		m_tauler.aparicioCandys();
		break;
	default:
		cout << "Error en Partida::continuaMovimentSwitch!!!" << endl;
		break;
	}
}

void Partida::finalMoviment()
{
	m_match = false;
	m_actionCount = 0;
	m_machineTurn = false;
	m_newMatchings = false;
}

bool Partida::finalPartida()
{
	bool finalitzat = false;
	if (m_tauler.getNCandyRestants() <= 0)
	{
		m_jugadorGuanya = true;
		finalitzat = true;
	}
	else if (m_nMovimentsObjectiu == 0)
		finalitzat = true;
	return finalitzat;
}


void Partida::escriuTauler(const string& nomFitxer)
{
	ofstream fitxer;

	fitxer.open(nomFitxer);

	for (int i = 0; i < MAX_FILES; i++)
	{
		for (int j = 0; j < MAX_COLUMNES; j++)
		{
			int color = m_tauler.retornaCandyPosicio(i, j).getColor();
			int tipus = m_tauler.retornaCandyPosicio(i, j).getTipus();

			if (tipus == NORMAL)
			{
				switch (color)
				{
				case VERMELL:
					fitxer << "R";
					break;
				case TARONJA:
					fitxer << "O";
					break;
				case GROC:
					fitxer << "Y";
					break;
				case BLAU:
					fitxer << "B";
					break;
				case VERD:
					fitxer << "G";
					break;
				case LILA:
					fitxer << "P";
					break;
				default:
					break;
				}
			}
			else
				if (tipus == RATLLAT_HORIZONTAL || tipus == RATLLAT_VERTICAL)
				{
					switch (color)
					{
						case VERMELL:
							fitxer << "r";
							break;
						case TARONJA:
							fitxer << "o";
							break;
						case GROC:
							fitxer << "y";
							break;
						case BLAU:
							fitxer << "b";
							break;
						case VERD:
							fitxer << "g";
							break;
						case LILA:
							fitxer << "p";
							break;
					}
				}
			fitxer << " ";
		}
		fitxer << endl;
	}
	fitxer.close();

	
}

void Partida::dibuixaPartida(const Posicio& cellMarked)
{
	m_tauler.dibuixaTauler(cellMarked);
}

IMAGE_NAME Partida::getCandyName(Posicio cellMarked)
{
	IMAGE_NAME candyName = m_tauler.retornaCandyPosicio(cellMarked.getFila(),
		cellMarked.getColumna()).getCandyName();
	return candyName;
}