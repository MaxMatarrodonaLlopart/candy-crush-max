#ifndef POSICIO_H
#define POSICIO_H

#include "definicions.h"
using namespace std;

class Posicio
{
public:
	Posicio() : m_fila(-1), m_columna(-1) {}

	Posicio(int fila, int columna) : m_fila(fila), m_columna(columna) {}
	void allibera() {m_fila = -1; m_columna = -1;}

	void set(int fila, int columna) { m_fila = fila; m_columna = columna; }
	void setFila(const int& fila) { m_fila = fila; }
	void setColumna(const int& columna) { m_columna = columna; }
	int getFila() const { return m_fila; }
	int getColumna() const { return m_columna; }
	
	bool operator==(const Posicio& posicio) const;
	bool operator!=(const Posicio& posicio) const;


private:
	int m_fila;
	int m_columna;
};



#endif
