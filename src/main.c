#include <stdio.h>
#include "proceso.h"
#include "cola.h"
#include "planificador.h"

int main() {
    Planificador pl;
    int i;

    cola_iniciar(&pl.listos);
    for (i = 0; i < NUM_CPUS; i++) {
        pl.cpu[i] = NULL;
    }
    pl.tiempo = 0;
    pl.quantum = 2;

    for (i = 0; i < NUM_CPUS; i++) {
        if (pl.cpu[i] == NULL) printf("CPU%d: libre\n", i);
        else printf("CPU%d: pid %d\n", i, pl.cpu[i]->pid);
    }
    printf("cola vacia? %d\n", cola_vacia(&pl.listos));
    printf("tiempo=%d quantum=%d\n", pl.tiempo, pl.quantum);
    return 0;
}
