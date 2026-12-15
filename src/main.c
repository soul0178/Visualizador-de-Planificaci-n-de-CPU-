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
            printf("%s%s", j > 0 ? " " : "", pl.cpu[j] == NULL ? "-" : pl.cpu[j]->nombre);
        }
        printf("] cola=[");
        for (j = 0; j < pl.listos.tam; j++) {
            printf("%s%s", j > 0 ? " " : "", cola_obtener(&pl.listos, j)->nombre);
        }
        printf("]\n");
    }

    printf("\ncambios de contexto por CPU: %d %d %d %d\n",
           pl.cambios[0], pl.cambios[1], pl.cambios[2], pl.cambios[3]);
    for (i = 0; i < 6; i++) {
        printf("  %s estado=%s cpu=%d inicio=%d\n", procs[i].nombre,
               proceso_estado_texto(procs[i].estado), procs[i].cpu, procs[i].inicio);
    }
    return 0;
}
