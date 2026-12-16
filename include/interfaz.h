#ifndef INTERFAZ_H
#define INTERFAZ_H

#include "planificador.h"

/* Limpia la pantalla y dibuja el estado actual.
   'mensaje' es una linea de aviso al final (puede ser "") */
void interfaz_dibujar(Planificador *pl, char *mensaje);

#endif
