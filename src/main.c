#include <stdio.h>
#include "proceso.h"
#include "cola.h"
#include "planificador.h"

int main() {
    Proceso procs[6];
    Planificador pl;
    char *nombres[6] = {"A", "B", "C", "D", "E", "F"};
    int llegadas[6] = {0, 0, 0, 0, 0, 2};
    int i, j;

    for (i = 0; i < 6; i++) {
        proceso_iniciar(&procs[i], i + 1, nombres[i], llegadas[i], 3);
    }

    planificador_iniciar(&pl, 2);
    for (i = 0; i < 6; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    for (i = 0; i < 4; i++) {
        printf("tick %d: ", pl.tiempo);
        planificador_tick(&pl);

        printf("CPU=[");
        for (j = 0; j < NUM_CPUS; j++) {
            if (j > 0) printf(" ");
            if (pl.cpu[j] == NULL) printf("-");
            else printf("%s(%d)", pl.cpu[j]->nombre, pl.cpu[j]->restante);
        }
        printf("] cola=[");
        for (j = 0; j < pl.listos.tam; j++) {
            printf("%s%s", j > 0 ? " " : "", cola_obtener(&pl.listos, j)->nombre);
        }
        printf("]\n");
    }

    printf("\nticks ocupada por CPU: %d %d %d %d\n",
           pl.ocupada[0], pl.ocupada[1], pl.ocupada[2], pl.ocupada[3]);
    return 0;
}
