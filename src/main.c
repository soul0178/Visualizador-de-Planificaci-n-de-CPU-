#include <stdio.h>
#include "proceso.h"
#include "cola.h"
#include "planificador.h"

/* Comprueba las igualdades que deben cumplirse siempre.
   Devuelve cuantas fallan (0 = todo bien) */
int verificar(Planificador *pl, Proceso procs[], int n) {
    int i, t, celdas;
    int suma_ocupada = 0, suma_rafagas = 0;
    int fallas = 0;

    /* 1. La CPU usada en total es igual al trabajo total pedido */
    for (i = 0; i < NUM_CPUS; i++) suma_ocupada += pl->ocupada[i];
    for (i = 0; i < n; i++) suma_rafagas += procs[i].rafaga;
    if (suma_ocupada != suma_rafagas) {
        printf("FALLA: ticks ocupados=%d pero la suma de rafagas=%d\n", suma_ocupada, suma_rafagas);
        fallas++;
    }

    /* 2. Las celdas con pid de cada fila de la linea de tiempo son los ticks ocupados */
    if (pl->tiempo <= MAX_TICKS) {
        for (i = 0; i < NUM_CPUS; i++) {
            celdas = 0;
            for (t = 0; t < pl->tiempo; t++) {
                if (pl->linea[i][t] != 0) celdas++;
            }
            if (celdas != pl->ocupada[i]) {
                printf("FALLA: CPU%d tiene %d celdas pero ocupada=%d\n", i, celdas, pl->ocupada[i]);
                fallas++;
            }
        }
    }

    /* 3 y 4. Cada proceso termino y cumple retorno = espera + rafaga */
    for (i = 0; i < n; i++) {
        if (procs[i].estado != TERMINADO) {
            printf("FALLA: el proceso %d no termino\n", procs[i].pid);
            fallas++;
        } else if (procs[i].fin - procs[i].llegada != procs[i].espera + procs[i].rafaga) {
            printf("FALLA: proceso %d, retorno != espera + rafaga\n", procs[i].pid);
            fallas++;
        }
    }
    return fallas;
}

/* Corre los 7 procesos de prueba con el algoritmo pedido */
void correr(int algoritmo, int quantum) {
    Proceso procs[7];
    Planificador pl;
    int rafagas[7] = {5, 3, 8, 2, 6, 4, 4};
    int llegadas[7] = {0, 0, 0, 0, 0, 0, 3};
    int i, t, fallas;

    for (i = 0; i < 7; i++) {
        proceso_iniciar(&procs[i], i + 1, "demo", llegadas[i], rafagas[i]);
    }

    planificador_iniciar(&pl, algoritmo, quantum);
    for (i = 0; i < 7; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    while (!planificador_terminado(&pl) && pl.tiempo < MAX_TICKS) {
        planificador_tick(&pl);
    }

    printf("%s, quantum %d, termino en el tick %d\n\n",
           pl.algoritmo == ALG_RR ? "Round Robin" : "SJF", pl.quantum, pl.tiempo);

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
        printf("%-4d %-8d %-7d %-7d %-4d %-7d %-8d\n", procs[i].pid, procs[i].llegada,
               procs[i].rafaga, procs[i].inicio, procs[i].fin, procs[i].espera,
               procs[i].fin - procs[i].llegada);
    }

    printf("\n");
    fallas = verificar(&pl, procs, 7);
    if (fallas == 0) printf("verificacion: OK\n\n");
    else printf("verificacion: %d fallas\n\n", fallas);
}

/* 5 procesos con la misma rafaga y la misma llegada, registrados en orden de pid
   descendente: asi el empate se tiene que resolver con una regla explicita */
void prueba_desempate() {
    Proceso procs[5];
    Planificador pl;
    int pids[5] = {50, 40, 30, 20, 10};
    int i;

    for (i = 0; i < 5; i++) {
        proceso_iniciar(&procs[i], pids[i], "empate", 0, 3);
    }
    planificador_iniciar(&pl, ALG_SJF, 2);
    for (i = 0; i < 5; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    planificador_tick(&pl);

    printf("--- prueba de desempate (SJF, 5 procesos iguales, tick 0) ---\n");
    for (i = 0; i < NUM_CPUS; i++) {
        printf("CPU%d ejecuta el pid %d\n", i, pl.linea[i][0]);
    }
    printf("\n");
}

/* Un proceso que vuelve a la cola con trabajo hecho: el pid 1 tiene rafaga 6 pero
   ya ejecuto 2 ticks (le quedan 4). El pid 6 tiene rafaga 5 y llega en el tick 2.
   En el tick 2 el pid 1 y el pid 6 compiten por la ultima CPU */
void prueba_restante() {
    Proceso procs[6];
    Planificador pl;
    int pids[6] = {1, 2, 3, 4, 5, 6};
    int rafagas[6] = {6, 3, 3, 3, 9, 5};
    int llegadas[6] = {0, 0, 0, 0, 0, 2};
    int i;

    for (i = 0; i < 6; i++) {
        proceso_iniciar(&procs[i], pids[i], "x", llegadas[i], rafagas[i]);
    }
    planificador_iniciar(&pl, ALG_SJF, 2);
    for (i = 0; i < 6; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    for (i = 0; i < 3; i++) {
        planificador_tick(&pl);
    }

    printf("--- prueba rafaga contra restante (SJF, tick 2) ---\n");
    for (i = 0; i < NUM_CPUS; i++) {
        printf("CPU%d ejecuta el pid %d\n", i, pl.linea[i][2]);
    }
    printf("\n");
}

int main() {
    correr(ALG_RR, 2);
    correr(ALG_SJF, 2);
    prueba_desempate();
    prueba_restante();
    return 0;
}
