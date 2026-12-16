#include <stdio.h>
#include "proceso.h"
#include "cola.h"
#include "planificador.h"

int main() {
    Proceso procs[7];
    Planificador pl;
    int rafagas[7] = {5, 3, 8, 2, 6, 4, 4};
    int llegadas[7] = {0, 0, 0, 0, 0, 0, 3};
    int i, t;

    for (i = 0; i < 7; i++) {
        proceso_iniciar(&procs[i], i + 1, "demo", llegadas[i], rafagas[i]);
    }

    planificador_iniciar(&pl, 2);
    for (i = 0; i < 7; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    while (!planificador_terminado(&pl) && pl.tiempo < MAX_TICKS) {
        planificador_tick(&pl);
    }

    printf("Round Robin, quantum 2, termino en el tick %d\n\n", pl.tiempo);

    printf("linea de tiempo (pid por tick, . = libre):\n");
    for (i = 0; i < NUM_CPUS; i++) {
        printf("CPU%d |", i);
        for (t = 0; t < pl.tiempo; t++) {
            if (pl.linea[i][t] == 0) printf("  .");
            else printf("%3d", pl.linea[i][t]);
        }
        printf("  | ocupada=%d cambios=%d\n", pl.ocupada[i], pl.cambios[i]);
    }

    printf("\n%-4s %-8s %-7s %-7s %-4s %-7s %-8s\n",
           "PID", "LLEGADA", "RAFAGA", "INICIO", "FIN", "ESPERA", "RETORNO");
    for (i = 0; i < 7; i++) {
        printf("%-4d %-8d %-7d %-7d %-4d %-7d %-8d %s\n", procs[i].pid, procs[i].llegada,
               procs[i].rafaga, procs[i].inicio, procs[i].fin, procs[i].espera,
               procs[i].fin - procs[i].llegada,
               procs[i].fin - procs[i].llegada == procs[i].espera + procs[i].rafaga ? "ok" : "MAL");
    }
    return 0;
}
