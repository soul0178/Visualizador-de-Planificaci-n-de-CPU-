#ifndef METRICAS_H
#define METRICAS_H

#include "planificador.h"

/* Cuantos procesos han terminado */
int metricas_terminados(Planificador *pl);

/* Promedios sobre los procesos TERMINADOS (0 si aun no termino ninguno) */
float metricas_espera_promedio(Planificador *pl);
float metricas_retorno_promedio(Planificador *pl);   /* retorno = fin - llegada */

/* Porcentaje del tiempo transcurrido que la CPU estuvo ocupada */
float metricas_utilizacion(Planificador *pl, int cpu);

#endif
