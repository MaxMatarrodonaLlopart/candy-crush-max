#include "candy.h"


//Operadors per escriure en un fitxer i inicialitzar la classe Candy.
bool Candy::operator==(const Candy& candy) const
{
	if (candy.getColor() == getColor()) // && candy.getTipus() == getTipus()) COMENTAT!
	{
		return true;
	}
	return false;
}

ifstream& operator>>(ifstream& input, Candy& candyStream)
{
	char color;

	input >> color;
	
	switch (color)
	{
		case 'G':
			candyStream.setColor(VERD);
			break;
		case 'P':
			candyStream.setColor(LILA);
			break;
		case 'B':
			candyStream.setColor(BLAU);
			break;
		case 'O':
			candyStream.setColor(TARONJA);
			break;
		case 'R':
			candyStream.setColor(VERMELL);
			break;
		case 'Y':
			candyStream.setColor(GROC);
			break;

	}
	candyStream.setTipus(NORMAL);
	return input;
}

void Candy::copiarCandy(const Candy& c)
{
	m_color = c.getColor();
	m_tipus = c.getTipus();
}




void Candy::dibuixaCandy(const Posicio& pos)
{
	int posY = pos.getFila();
	int posX = pos.getColumna();
	bool accio = true;
	IMAGE_NAME name;

	if (m_tipus != NO_TIPUS && m_color != NO_COLOR)
	{
		name = getCandyName();
	}
	else
		accio = false;
	
	if (accio)
	{
		GraphicManager::getInstance()->drawSprite(name, CELL_INIT_X + (posX * CELL_W) + (CELL_W / 2),
			CELL_INIT_Y + (posY * CELL_H) + (CELL_H / 2), true);
	}

}

IMAGE_NAME Candy::getCandyName()
{
	IMAGE_NAME name;
	switch (m_color)
	{
	case VERMELL:
		if (m_tipus == NORMAL)
			name = IMAGE_PIECE_RED;
		else if (m_tipus == RATLLAT_HORIZONTAL)
			name = IMAGE_PIECE_RED_HORIZONTAL;
		else if (m_tipus == RATLLAT_VERTICAL)
			name = IMAGE_PIECE_RED_VERTICAL;
		break;
	case TARONJA:
		if (m_tipus == NORMAL)
			name = IMAGE_PIECE_ORANGE;
		else if (m_tipus == RATLLAT_HORIZONTAL)
			name = IMAGE_PIECE_ORANGE_HORIZONTAL;
		else if (m_tipus == RATLLAT_VERTICAL)
			name = IMAGE_PIECE_ORANGE_VERTICAL;
		break;
	case GROC:
		if (m_tipus == NORMAL)
			name = IMAGE_PIECE_YELLOW;
		else if (m_tipus == RATLLAT_HORIZONTAL)
			name = IMAGE_PIECE_YELLOW_HORIZONTAL;
		else if (m_tipus == RATLLAT_VERTICAL)
			name = IMAGE_PIECE_YELLOW_VERTICAL;
		break;
	case BLAU:
		if (m_tipus == NORMAL)
			name = IMAGE_PIECE_BLUE;
		else if (m_tipus == RATLLAT_HORIZONTAL)
			name = IMAGE_PIECE_BLUE_HORIZONTAL;
		else if (m_tipus == RATLLAT_VERTICAL)
			name = IMAGE_PIECE_BLUE_VERTICAL;
		break;
	case VERD:
		if (m_tipus == NORMAL)
			name = IMAGE_PIECE_GREEN;
		else if (m_tipus == RATLLAT_HORIZONTAL)
			name = IMAGE_PIECE_GREEN_HORIZONTAL;
		else if (m_tipus == RATLLAT_VERTICAL)
			name = IMAGE_PIECE_GREEN_VERTICAL;
		break;
	case LILA:
		if (m_tipus == NORMAL)
			name = IMAGE_PIECE_PURPLE;
		else if (m_tipus == RATLLAT_HORIZONTAL)
			name = IMAGE_PIECE_PURPLE_HORIZONTAL;
		else if (m_tipus == RATLLAT_VERTICAL)
			name = IMAGE_PIECE_PURPLE_VERTICAL;
		break;
	case COLOR_TUTTI:
			name = IMAGE_TUTTI;
		break;
	default:
		cout << "ERROR: La posicio esta buida. Metode getCandyName";
		break;
	}
	return name;
}


// Candy(VERMELL, NORMAL), Candy(TARONJA, NORMAL), Candy(GROC, NORMAL), 
//Candy(BLAU, NORMAL), Candy(VERD, NORMAL), Candy(LILA, NORMAL) };