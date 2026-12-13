#ifndef SISTEMA_H
#define SISTEMA_H

#include "proceso.h"

/* Lee /proc y llena el arreglo. Devuelve cuantos cargo. Solo LEE, no toca nada. */
int sistema_cargar_procesos(Proceso procs[], int max);

#endif
