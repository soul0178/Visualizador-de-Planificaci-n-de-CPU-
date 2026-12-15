#ifndef PLANIFICADOR_H
#define PLANIFICADOR_H

#include "proceso.h"
#include "cola.h"

#define NUM_CPUS 4

typedef struct {
    Proceso *procs[MAX_PROCESOS];   /* todos los procesos del sistema */
    int total;                      /* cuantos hay en procs */
    Cola listos;                    /* cola global compartida por las 4 CPUs */
    Proceso *cpu[NUM_CPUS];         /* proceso en cada CPU (NULL = libre) */
    int tiempo;                     /* tick actual */
    int quantum;                    /* quantum de Round Robin */
    int ocupada[NUM_CPUS];          /* ticks que cada CPU estuvo trabajando */
    int cambios[NUM_CPUS];          /* cambios de contexto por CPU */
} Planificador;

void planificador_iniciar(Planificador *pl, int quantum);
int planificador_agregar(Planificador *pl, Proceso *p);   /* 0 si ya no caben */
void planificador_tick(Planificador *pl);                 /* avanza 1 tick */

#endif
