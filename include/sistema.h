#ifndef SISTEMA_H
#define SISTEMA_H

#include "proceso.h"

#define MAX_CARGA 15      /* maximo de procesos reales a cargar */
#define RAFAGA_MIN 3
#define RAFAGA_MAX 12

/* Lee /proc y llena el arreglo. Devuelve cuantos cargo. Solo LEE, no toca nada. */
int sistema_cargar_procesos(Proceso procs[], int max);

/* Convierte el tiempo de CPU real (utime) a una rafaga entre 3 y 12 */
int sistema_calcular_rafaga(unsigned long utime);

/* Procesos de prueba REALES (sleep). Solo se puede matar a los que lanzo este programa. */
int sistema_lanzar_prueba(void);   /* devuelve el pid real, o -1 si fallo */
int sistema_terminar(int pid);     /* mata el pid SOLO si lo lanzamos nosotros. 1 si lo mato */
void sistema_limpiar(void);        /* mata todos los que sigan vivos (al salir) */

#endif
