#include <stdio.h>
#include "proceso.h"
#include "cola.h"
#include "planificador.h"

/* Corre n procesos iguales (llegada 0) durante 'ticks' ticks */
void correr(int n, int rafaga, int quantum, int ticks) {
    Proceso procs[MAX_PROCESOS];
    Planificador pl;
    char nombre[2];
    int i, j;

    for (i = 0; i < n; i++) {
        nombre[0] = 'A' + i;
        nombre[1] = '\0';
        proceso_iniciar(&procs[i], i + 1, nombre, 0, rafaga);
    }

    planificador_iniciar(&pl, quantum);
    for (i = 0; i < n; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    printf("--- %d procesos, rafaga %d, quantum %d ---\n", n, rafaga, quantum);
    for (i = 0; i < ticks; i++) {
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

    printf("ticks ocupada por CPU: %d %d %d %d\n",
           pl.ocupada[0], pl.ocupada[1], pl.ocupada[2], pl.ocupada[3]);
    printf("cambios de contexto:   %d %d %d %d\n\n",
           pl.cambios[0], pl.cambios[1], pl.cambios[2], pl.cambios[3]);

    printf("linea de tiempo (pid por tick, . = libre):\n");
    for (i = 0; i < NUM_CPUS; i++) {
        printf("CPU%d |", i);
        for (j = 0; j < pl.tiempo; j++) {
            if (pl.linea[i][j] == 0) printf("  .");
            else printf("%3d", pl.linea[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    printf("%-4s %-7s %-4s %-7s %-8s %-8s\n", "PROC", "RAFAGA", "FIN", "ESPERA", "RETORNO", "ESP+RAF");
    for (i = 0; i < n; i++) {
        printf("%-4s %-7d %-4d %-7d %-8d %-8d %s\n", procs[i].nombre, procs[i].rafaga,
               procs[i].fin, procs[i].espera, procs[i].fin - procs[i].llegada,
               procs[i].espera + procs[i].rafaga,
               procs[i].fin - procs[i].llegada == procs[i].espera + procs[i].rafaga ? "ok" : "MAL");
    }
    printf("\n");
}

/* Prueba del limite: un solo proceso de rafaga 600 con una linea de tiempo de 500 */
void prueba_limite() {
    Proceso procs[1];
    Planificador pl;
    int i;

    proceso_iniciar(&procs[0], 1, "largo", 0, 600);
    planificador_iniciar(&pl, 2);
    planificador_agregar(&pl, &procs[0]);

    for (i = 0; i < 600; i++) {
        planificador_tick(&pl);
    }

    printf("--- prueba del limite (600 ticks, MAX_TICKS=%d) ---\n", MAX_TICKS);
    printf("ticks ocupada por CPU: %d %d %d %d\n",
           pl.ocupada[0], pl.ocupada[1], pl.ocupada[2], pl.ocupada[3]);
    printf("CPU1 nunca trabajo, sus primeros 5 ticks en la linea de tiempo: ");
    for (i = 0; i < 5; i++) {
        printf("%d ", pl.linea[1][i]);
    }
    printf("\n\n");
}

int main() {
    correr(6, 4, 2, 6);
    correr(2, 5, 2, 5);
    prueba_limite();
    return 0;
}
