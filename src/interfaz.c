#include <stdio.h>
#include "interfaz.h"

/* Colores ANSI */
#define RESET    "\033[0m"
#define NEGRITA  "\033[1m"
#define GRIS     "\033[90m"
#define VERDE    "\033[32m"

static void dibujar_cpus(Planificador *pl) {
    int i;
    Proceso *p;

    printf(NEGRITA "CPUs\n" RESET);
    for (i = 0; i < NUM_CPUS; i++) {
        p = pl->cpu[i];
        printf("  CPU%d ", i);
        if (p == NULL) {
            printf(GRIS "[ libre ]\n" RESET);
        } else if (pl->algoritmo == ALG_RR) {
            printf(VERDE "[ pid %d %s | restante %d | quantum %d/%d ]\n" RESET,
                   p->pid, p->nombre, p->restante, p->quantum_usado, pl->quantum);
        } else {
            printf(VERDE "[ pid %d %s | restante %d ]\n" RESET,
                   p->pid, p->nombre, p->restante);
        }
    }
}

/* WIP: por ahora solo dibuja el titulo y las CPUs */
void interfaz_dibujar(Planificador *pl, char *mensaje) {
    printf("\033[2J\033[H");   /* limpiar pantalla y volver arriba */
    printf(NEGRITA "=== Visualizador de planificacion ===" RESET "  tick %d  |  ", pl->tiempo);
    if (pl->algoritmo == ALG_RR) printf("Round Robin (quantum %d)\n\n", pl->quantum);
    else printf("SJF no apropiativo\n\n");

    dibujar_cpus(pl);
    printf("\n%s\n", mensaje);
}
