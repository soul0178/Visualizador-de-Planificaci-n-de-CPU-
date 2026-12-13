#ifndef SISTEMA_H
#define SISTEMA_H

#include "proceso.h"

#define RAFAGA_MIN 3
#define RAFAGA_MAX 12
#define MAX_CARGA 15      /* maximo de procesos reales a cargar */

/* Lee /proc y llena el arreglo. Devuelve cuantos cargo. Solo LEE, no toca nada. */
int sistema_cargar_procesos(Proceso procs[], int max);

/* Convierte el tiempo de CPU real (utime) a una rafaga entre 3 y 12 */
int sistema_calcular_rafaga(unsigned long utime);

#endif
