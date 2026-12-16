#include <stdio.h>
#include "interfaz.h"
#include "metricas.h"

/* Colores ANSI */
#define RESET    "\033[0m"
#define NEGRITA  "\033[1m"
#define GRIS     "\033[90m"
#define ROJO     "\033[31m"
#define VERDE    "\033[32m"
#define AMARILLO "\033[33m"
#define CYAN     "\033[36m"

#define COLUMNAS_LINEA 12   /* cuantos ticks se ven en la linea de tiempo */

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

static void dibujar_cola(Planificador *pl) {
    int i;
    Proceso *p;

    printf(NEGRITA "Cola de listos (global)" RESET " pid(restante)\n  ");
    if (cola_vacia(&pl->listos)) printf(GRIS "(vacia)" RESET);
    for (i = 0; i < pl->listos.tam; i++) {
        p = cola_obtener(&pl->listos, i);
        printf(AMARILLO "%d(%d)" RESET, p->pid, p->restante);
        if (i < pl->listos.tam - 1) printf(" -> ");
    }
    printf("\n");
}

/* Muestra los ultimos ticks. Cada pid tiene un color fijo para seguirlo con la vista */
static void dibujar_linea(Planificador *pl) {
    int i, t;
    int fin = pl->tiempo;
    int inicio;
    int pid;

    if (fin > MAX_TICKS) fin = MAX_TICKS;      /* la tabla solo guarda MAX_TICKS columnas */
    inicio = fin - COLUMNAS_LINEA;
    if (inicio < 0) inicio = 0;

    printf(NEGRITA "Linea de tiempo" RESET " (ultimos %d ticks)\n", COLUMNAS_LINEA);
    printf("  tick ");
    for (t = inicio; t < fin; t++) printf(GRIS "%-8d" RESET, t);
    printf("\n");

    for (i = 0; i < NUM_CPUS; i++) {
        printf("  CPU%d ", i);
        for (t = inicio; t < fin; t++) {
            pid = pl->linea[i][t];
            if (pid == 0) printf(GRIS "%-8s" RESET, ".");
            else printf("\033[%dm%-8d" RESET, 31 + pid % 6, pid);
        }
        printf("\n");
    }
}

/* Cada estado tiene su color */
static char *color_estado(Estado e) {
    if (e == NUEVO) return GRIS;
    if (e == LISTO) return AMARILLO;
    if (e == EJECUCION) return VERDE;
    if (e == BLOQUEADO) return ROJO;
    return CYAN;
}

static void dibujar_metricas(Planificador *pl) {
    int i, j, barras;
    float u;

    printf(NEGRITA "Metricas" RESET " (promedios sobre %d procesos terminados)\n",
           metricas_terminados(pl));
    printf("  Espera promedio:  %.2f ticks\n", metricas_espera_promedio(pl));
    printf("  Retorno promedio: %.2f ticks\n", metricas_retorno_promedio(pl));
    for (i = 0; i < NUM_CPUS; i++) {
        u = metricas_utilizacion(pl, i);
        barras = (int)(u / 10);                 /* una # por cada 10 % */
        printf("  CPU%d %5.1f%% [", i, u);
        for (j = 0; j < 10; j++) putchar(j < barras ? '#' : ' ');
        printf("]  cambios de contexto: %d\n", pl->cambios[i]);
    }
}

/* Dibuja todo: titulo, CPUs, cola, linea de tiempo, tabla de procesos y metricas.
   'mensaje' es una linea de aviso al final (puede ser "") */
static void dibujar_procesos(Planificador *pl) {
    int i;
    Proceso *p;

    printf(NEGRITA "Procesos\n" RESET);
    printf("  %-8s %-18s %-10s %-7s %-7s %-9s %-6s\n",
           "PID", "NOMBRE", "ESTADO", "LLEGADA", "RAFAGA", "RESTANTE", "ESPERA");
    for (i = 0; i < pl->total; i++) {
        p = pl->procs[i];
        printf("  %-8d %-18s %s%-10s" RESET " %-7d %-7d %-9d %-6d\n",
               p->pid, p->nombre, color_estado(p->estado), proceso_estado_texto(p->estado),
               p->llegada, p->rafaga, p->restante, p->espera);
    }

}

void interfaz_dibujar(Planificador *pl, char *mensaje) {
    printf("\033[2J\033[H");   /* limpiar pantalla y volver arriba */
    printf(NEGRITA "=== Visualizador de planificacion ===" RESET "  tick %d  |  ", pl->tiempo);
    if (pl->algoritmo == ALG_RR) printf("Round Robin (quantum %d)\n\n", pl->quantum);
    else printf("SJF no apropiativo\n\n");

    dibujar_cpus(pl);
    printf("\n");
    dibujar_cola(pl);
    printf("\n");
    dibujar_linea(pl);
    printf("\n");
    dibujar_procesos(pl);
    printf("\n");
    dibujar_metricas(pl);
    printf("\n%s\n", mensaje);
}
