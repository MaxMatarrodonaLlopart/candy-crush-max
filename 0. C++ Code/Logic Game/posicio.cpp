#include "posicio.h"

bool Posicio::operator==(const Posicio& posicio) const
{
	if (posicio.getColumna() == m_columna && posicio.getFila() == m_fila)
		return true;
	else
		return false;
}

bool Posicio::operator!=(const Posicio& posicio) const
{
	if (posicio.getColumna() == m_columna && posicio.getFila() == m_fila)
		return false;
	else
		return true;
}