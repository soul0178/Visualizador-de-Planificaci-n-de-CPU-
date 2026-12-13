#ifndef PLANIFICADOR_H
#define PLANIFICADOR_H

#include "proceso.h"
#include "cola.h"

#define NUM_CPUS 4

typedef struct {
    Cola listos;               /* cola global compartida por las 4 CPUs */
    Proceso *cpu[NUM_CPUS];    /* proceso en cada CPU (NULL = libre) */
    int tiempo;                /* tick actual */
    int quantum;               /* quantum de Round Robin */
} Planificador;

#endif
