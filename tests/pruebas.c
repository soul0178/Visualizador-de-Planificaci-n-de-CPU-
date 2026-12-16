/* Pruebas automaticas del visualizador. Se corren con: make pruebas
   Cada prueba imprime "ok" o "FALLA"; al final se avisa si hubo alguna falla. */
#include <stdio.h>
#include "proceso.h"
#include "cola.h"
#include "planificador.h"
#include "metricas.h"
#include "sistema.h"

/* La rafaga estimada a partir de utime: 3 + log2(utime), maximo 12 */
void prueba_rafaga() {
    unsigned long utimes[6] = {0, 1, 3, 101, 255, 1000000};
    int esperadas[6] = {3, 4, 5, 10, 11, 12};
    int i, r;

    printf("--- prueba de la rafaga estimada (3 + log2 de utime, maximo 12) ---\n");
    for (i = 0; i < 6; i++) {
        r = sistema_calcular_rafaga(utimes[i]);
        printf("utime=%-8lu -> rafaga %-2d %s\n", utimes[i], r, r == esperadas[i] ? "ok" : "FALLA");
    }
    printf("\n");
}

/* La lectura real de /proc: debe cargar procesos validos */
void prueba_proc() {
    Proceso procs[MAX_PROCESOS];
    int n, i, mal = 0;

    n = sistema_cargar_procesos(procs, MAX_CARGA);
    for (i = 0; i < n; i++) {
        if (procs[i].pid <= 0 || procs[i].estado != NUEVO || procs[i].llegada != 0 ||
            procs[i].rafaga < RAFAGA_MIN || procs[i].rafaga > RAFAGA_MAX) mal++;
    }
    printf("--- lectura de /proc ---\n");
    printf("cargados %d procesos, con datos invalidos: %d %s\n\n", n, mal,
           n > 0 && mal == 0 ? "ok" : "FALLA");
}

/* Comprueba las igualdades que deben cumplirse siempre.
   Devuelve cuantas fallan (0 = todo bien) */
int verificar(Planificador *pl, Proceso procs[], int n) {
    int i, t, celdas;
    int suma_ocupada = 0, suma_rafagas = 0, suma_cambios = 0;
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

    /* 5. SJF no apropiativo: sin bloqueos, cada proceso toma una CPU una sola vez */
    if (pl->algoritmo == ALG_SJF) {
        for (i = 0; i < NUM_CPUS; i++) suma_cambios += pl->cambios[i];
        if (suma_cambios != n) {
            printf("FALLA: SJF hizo %d cambios de contexto para %d procesos\n", suma_cambios, n);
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
        if (pl.linea[i][0] != 10 * (i + 1)) printf("FALLA: se esperaba el pid %d\n", 10 * (i + 1));
    }
    printf("\n");
}

/* 12 procesos, todos llegan en el tick 0, mas procesos que CPUs: aqui se nota la diferencia
   entre algoritmos. Imprime los promedios de espera y retorno */
void comparar(int algoritmo, int quantum) {
    Proceso procs[12];
    Planificador pl;
    int rafagas[12] = {12, 3, 9, 2, 7, 11, 4, 8, 3, 10, 5, 6};
    int i, cambios = 0;
    float suma_respuesta = 0;

    for (i = 0; i < 12; i++) {
        proceso_iniciar(&procs[i], i + 1, "carga", 0, rafagas[i]);
    }
    planificador_iniciar(&pl, algoritmo, quantum);
    for (i = 0; i < 12; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    while (!planificador_terminado(&pl) && pl.tiempo < MAX_TICKS) {
        planificador_tick(&pl);
    }

    for (i = 0; i < 12; i++) {
        suma_respuesta += procs[i].inicio - procs[i].llegada;
    }
    for (i = 0; i < NUM_CPUS; i++) {
        cambios += pl.cambios[i];
    }

    if (algoritmo == ALG_RR) printf("RR  quantum %-2d ", quantum);
    else printf("SJF            ");
    printf("espera %5.2f  retorno %5.2f  respuesta %5.2f  cambios %3d  fin %2d  verificacion %s\n",
           metricas_espera_promedio(&pl), metricas_retorno_promedio(&pl),
           suma_respuesta / 12, cambios, pl.tiempo,
           verificar(&pl, procs, 12) == 0 ? "OK" : "FALLA");
}

/* Ticks que un proceso paso bloqueado: lo que sobra del retorno despues de restar
   la espera en la cola y la rafaga (la igualdad ampliada para procesos con bloqueo) */
int bloqueado_de(Proceso *p) {
    return p->fin - p->llegada - p->espera - p->rafaga;
}

/* Bloqueo de un proceso que esta en CPU */
void prueba_bloqueo() {
    Proceso procs[2];
    Planificador pl;
    int i, t;

    proceso_iniciar(&procs[0], 1, "A", 0, 6);
    proceso_iniciar(&procs[1], 2, "B", 0, 4);
    planificador_iniciar(&pl, ALG_RR, 2);
    planificador_agregar(&pl, &procs[0]);
    planificador_agregar(&pl, &procs[1]);

    planificador_tick(&pl);
    planificador_tick(&pl);

    printf("--- prueba de bloqueo (RR, A=pid 1 rafaga 6, B=pid 2 rafaga 4) ---\n");
    printf("tick 2: bloquear pid 1 por 3 ticks -> %d\n", planificador_bloquear(&pl, 1, 3));
    printf("        bloquear pid 99 (no existe) -> %d\n", planificador_bloquear(&pl, 99, 3));

    while (!planificador_terminado(&pl) && pl.tiempo < 30) {
        planificador_tick(&pl);
    }

    for (i = 0; i < NUM_CPUS; i++) {
        printf("CPU%d |", i);
        for (t = 0; t < pl.tiempo; t++) {
            if (pl.linea[i][t] == 0) printf("  .");
            else printf("%3d", pl.linea[i][t]);
        }
        printf("\n");
    }
    printf("        bloquear pid 2 (ya termino) -> %d\n", planificador_bloquear(&pl, 2, 3));
    printf("A: fin=%d espera=%d rafaga=%d -> ticks bloqueado = %d (pedi 3) %s\n\n",
           procs[0].fin, procs[0].espera, procs[0].rafaga, bloqueado_de(&procs[0]),
           bloqueado_de(&procs[0]) == 3 ? "ok" : "FALLA");
}

/* Bloqueo de un proceso que esta esperando en la cola de listos */
void prueba_bloqueo_cola() {
    Proceso procs[7];
    Planificador pl;
    int llegadas[7] = {0, 0, 0, 0, 0, 0, 10};
    int i, t, r;

    for (i = 0; i < 7; i++) {
        proceso_iniciar(&procs[i], i + 1, "p", llegadas[i], 4);
    }
    planificador_iniciar(&pl, ALG_RR, 2);
    for (i = 0; i < 7; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    planificador_tick(&pl);

    printf("--- bloqueo desde la cola (RR, 6 procesos de rafaga 4; el pid 7 llega en el tick 10) ---\n");
    printf("tick 1: cola de listos con %d procesos (pids 5 y 6)\n", pl.listos.tam);
    r = planificador_bloquear(&pl, 5, 3);
    printf("        bloquear pid 5 (en la cola)  -> %d, ahora la cola tiene %d\n", r, pl.listos.tam);
    printf("        bloquear pid 5 otra vez      -> %d\n", planificador_bloquear(&pl, 5, 3));
    printf("        bloquear pid 7 (aun no llego) -> %d\n", planificador_bloquear(&pl, 7, 3));

    while (!planificador_terminado(&pl) && pl.tiempo < 30) {
        planificador_tick(&pl);
    }
    for (i = 0; i < NUM_CPUS; i++) {
        printf("CPU%d |", i);
        for (t = 0; t < pl.tiempo; t++) {
            if (pl.linea[i][t] == 0) printf("  .");
            else printf("%3d", pl.linea[i][t]);
        }
        printf("\n");
    }
    printf("pid 5: fin=%d espera=%d rafaga=%d -> ticks bloqueado = %d (pedi 3) %s\n\n",
           procs[4].fin, procs[4].espera, procs[4].rafaga, bloqueado_de(&procs[4]),
           bloqueado_de(&procs[4]) == 3 ? "ok" : "FALLA");
}

/* SJF con un proceso que vuelve de un bloqueo con trabajo hecho.
   pid 1: rafaga 6, ejecuta 2 ticks y se bloquea 1 tick (le quedan 4).
   pid 5: rafaga 5, llega en el tick 3. Los dos compiten por la unica CPU libre */
void prueba_restante_bloqueo() {
    Proceso procs[5];
    Planificador pl;
    int rafagas[5] = {6, 20, 20, 20, 5};
    int llegadas[5] = {0, 0, 0, 0, 3};
    int pids[5] = {1, 2, 3, 4, 5};
    int i;

    for (i = 0; i < 5; i++) {
        proceso_iniciar(&procs[i], pids[i], "x", llegadas[i], rafagas[i]);
    }
    planificador_iniciar(&pl, ALG_SJF, 0);
    for (i = 0; i < 5; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    planificador_tick(&pl);
    planificador_tick(&pl);
    planificador_bloquear(&pl, 1, 1);
    planificador_tick(&pl);
    planificador_tick(&pl);

    printf("--- SJF: rafaga contra restante con un bloqueo ---\n");
    printf("pid 1 (restante 4) y pid 5 (restante 5) compiten en el tick 3\n");
    printf("CPU0 ejecuta el pid %d en el tick 3 (debe ser el 1)\n", pl.linea[0][3]);
    if (pl.linea[0][3] != 1) printf("FALLA: SJF debia elegir el pid 1 (menor restante)\n");
    printf("\n");
}

/* Muestra las metricas en tres momentos: al inicio, a mitad y al final */
void imprimir_metricas(Planificador *pl) {
    int i;

    printf("tick %2d: terminados=%d  espera=%.2f  retorno=%.2f  utilizacion=",
           pl->tiempo, metricas_terminados(pl),
           metricas_espera_promedio(pl), metricas_retorno_promedio(pl));
    for (i = 0; i < NUM_CPUS; i++) {
        printf("%.1f%s", metricas_utilizacion(pl, i), i < NUM_CPUS - 1 ? " " : "");
    }
    printf("\n");
}

void prueba_metricas() {
    Proceso procs[7];
    Planificador pl;
    int rafagas[7] = {5, 3, 8, 2, 6, 4, 4};
    int llegadas[7] = {0, 0, 0, 0, 0, 0, 3};
    int i;

    for (i = 0; i < 7; i++) {
        proceso_iniciar(&procs[i], i + 1, "demo", llegadas[i], rafagas[i]);
    }
    planificador_iniciar(&pl, ALG_RR, 2);
    for (i = 0; i < 7; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    printf("--- metricas (RR, quantum 2, los 7 procesos de siempre) ---\n");
    imprimir_metricas(&pl);
    while (pl.tiempo < 3) {
        planificador_tick(&pl);
    }
    imprimir_metricas(&pl);
    while (!planificador_terminado(&pl)) {
        planificador_tick(&pl);
    }
    imprimir_metricas(&pl);
    printf("\n");
}

int main() {
    int quantums[5] = {1, 2, 4, 8, 20};
    int i;

    prueba_rafaga();
    prueba_proc();
    prueba_bloqueo();
    prueba_bloqueo_cola();
    prueba_restante_bloqueo();
    prueba_metricas();
    correr(ALG_RR, 2);
    correr(ALG_SJF, 2);
    prueba_desempate();

    printf("--- 12 procesos, todos llegan en el tick 0 ---\n");
    for (i = 0; i < 5; i++) {
        comparar(ALG_RR, quantums[i]);
    }
    comparar(ALG_SJF, 0);
    return 0;
}
