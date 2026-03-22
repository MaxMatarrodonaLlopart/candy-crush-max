#ifndef CANDY_H
#define CANDY_H

#include "GraphicManager.h"
#include "definicions.h"
#include "InfoJoc.h"
#include "posicio.h"

using namespace std;

class Candy
{
public:
	Candy(): m_color(NO_COLOR), m_tipus(NO_TIPUS) {}
	Candy(ColorCandy color, TipusCandy tipus) { m_color = color;  m_tipus = tipus;  }

	ColorCandy getColor() const { return m_color; }
	TipusCandy getTipus() const { return m_tipus; }

	void setColor(const ColorCandy& color) { m_color = color; }
	void setTipus(const TipusCandy& tipus) { m_tipus = tipus; }

	bool operator==(const Candy& candy) const;
	
	void copiarCandy(const Candy& c);

	void dibuixaCandy(const Posicio& pos);
	
	IMAGE_NAME getCandyName();

private:
	ColorCandy m_color;
	TipusCandy m_tipus;
};


ifstream& operator>>(ifstream& input, Candy& candyStream);
//ofstream& operator<<(ofstream& output, Candy& candyStream);



#endif
