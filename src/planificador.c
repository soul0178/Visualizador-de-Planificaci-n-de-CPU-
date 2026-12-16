#include <stdio.h>
#include "planificador.h"

/* Deja el planificador listo para empezar en el tick 0 */
void planificador_iniciar(Planificador *pl, int algoritmo, int quantum) {
    int i, t;

    pl->total = 0;
    pl->tiempo = 0;
    pl->algoritmo = algoritmo;
    pl->quantum = quantum;
    cola_iniciar(&pl->listos);
    for (i = 0; i < NUM_CPUS; i++) {
        pl->cpu[i] = NULL;
        pl->ocupada[i] = 0;
        pl->cambios[i] = 0;
        for (t = 0; t < MAX_TICKS; t++) {
            pl->linea[i][t] = 0;
        }
    }
}

/* Registra un proceso en el sistema. Todavia no entra a la cola de listos:
   eso pasa en su tick de llegada */
int planificador_agregar(Planificador *pl, Proceso *p) {
    if (pl->total >= MAX_PROCESOS) return 0;
    pl->procs[pl->total] = p;
    pl->total++;
    return 1;
}

/* 1 si todos los procesos registrados ya terminaron */
int planificador_terminado(Planificador *pl) {
    int i;

    for (i = 0; i < pl->total; i++) {
        if (pl->procs[i]->estado != TERMINADO) return 0;
    }
    return 1;
}

/* Paso 1: los procesos NUEVOS cuyo tiempo de llegada ya paso pasan a LISTO */
static void paso_llegadas(Planificador *pl) {
    int i;
    Proceso *p;

    for (i = 0; i < pl->total; i++) {
        p = pl->procs[i];
        if (p->estado == NUEVO && p->llegada <= pl->tiempo) {
            p->estado = LISTO;
            cola_agregar(&pl->listos, p);
        }
    }
}

/* Paso 2: cuenta regresiva de los bloqueados. Al llegar a 0 vuelven a la cola de listos */
static void paso_bloqueados(Planificador *pl) {
    int i;
    Proceso *p;

    for (i = 0; i < pl->total; i++) {
        p = pl->procs[i];
        if (p->estado != BLOQUEADO) continue;

        if (p->bloqueo == 0) {
            p->estado = LISTO;
            cola_agregar(&pl->listos, p);
        } else {
            p->bloqueo--;
        }
    }
}

/* SJF: devuelve 1 si el proceso a debe ir antes que el proceso b.
   Criterio: menor tiempo restante, luego menor llegada, luego menor pid */
static int va_antes(Proceso *a, Proceso *b) {
    if (a->restante != b->restante) return a->restante < b->restante;
    if (a->llegada != b->llegada) return a->llegada < b->llegada;
    return a->pid < b->pid;
}

/* Decide a quien le toca la CPU:
   Round Robin -> el primero de la cola
   SJF         -> el mejor segun va_antes */
static Proceso *elegir_siguiente(Planificador *pl) {
    int i;
    int mejor = 0;

    if (pl->algoritmo == ALG_RR) return cola_sacar(&pl->listos); /* RR */

    for (i = 1; i < pl->listos.tam; i++) { 
        if (va_antes(cola_obtener(&pl->listos, i), cola_obtener(&pl->listos, mejor))) { /* SJF */
            mejor = i;
        }
    }
    return cola_sacar_pos(&pl->listos, mejor);
}

/* Paso 3: cada CPU libre toma al primero de la cola global */
static void paso_asignar(Planificador *pl) {
    int i;
    Proceso *p;

    for (i = 0; i < NUM_CPUS; i++) {
        if (pl->cpu[i] != NULL) continue;      /* esta CPU ya tiene proceso */
        if (cola_vacia(&pl->listos)) break;    /* no queda nadie por asignar */

        p = elegir_siguiente(pl);
	p->estado = EJECUCION;
        p->cpu = i;
        p->quantum_usado = 0;                  /* empieza un quantum nuevo */
        if (p->inicio == -1) p->inicio = pl->tiempo;   /* solo la primera vez */
        pl->cpu[i] = p;
        pl->cambios[i]++;
    }
}

/* Paso 4: los que siguen en la cola de listos (sin CPU) esperan 1 tick.
   Se cuenta DESPUES de asignar: quien consiguio CPU en este tick no espero */
static void paso_espera(Planificador *pl) {
    int i;

    for (i = 0; i < pl->listos.tam; i++) {
        cola_obtener(&pl->listos, i)->espera++;
    }
}

/* Paso 5: cada CPU ocupada ejecuta 1 unidad de su proceso */
static void paso_ejecutar(Planificador *pl) {
    int i;
    Proceso *p;

    for (i = 0; i < NUM_CPUS; i++) {
        p = pl->cpu[i];
        if (p == NULL) continue;       /* CPU libre: no hace nada */

        p->restante--;
        p->quantum_usado++;
        pl->ocupada[i]++;
        if (pl->tiempo < MAX_TICKS) {          /* la tabla tiene MAX_TICKS columnas */
            pl->linea[i][pl->tiempo] = p->pid; /* anota quien uso la CPU en este tick */
        }
    }
}

/* Paso 6: liberar las CPUs de los que terminaron. Solo Round Robin ademas expulsa
   por quantum: SJF es no apropiativo, nadie le quita la CPU a un proceso hasta que termina */
static void paso_liberar(Planificador *pl) {
    int i;
    Proceso *p;

    for (i = 0; i < NUM_CPUS; i++) {
        p = pl->cpu[i];
        if (p == NULL) continue;

        if (p->restante == 0) {
            p->estado = TERMINADO;
            p->fin = pl->tiempo + 1;   /* termina al final de este tick */
            p->cpu = -1;
            pl->cpu[i] = NULL;
       	} else if (pl->algoritmo == ALG_RR && p->quantum_usado >= pl->quantum) {
            if (cola_vacia(&pl->listos)) {
                /* nadie espera: sigue en su CPU, sin cambio de contexto */
                p->quantum_usado = 0;
            } else {
                /* Round Robin: se acabo el quantum, vuelve al final de la cola */
                p->estado = LISTO;
                p->cpu = -1;
                p->quantum_usado = 0;
                cola_agregar(&pl->listos, p);
                pl->cpu[i] = NULL;
            }
        }
    }
}

/* Un tick: llegadas, bloqueados, asignar, espera, ejecutar y liberar */
void planificador_tick(Planificador *pl) {
    paso_llegadas(pl);
    paso_bloqueados(pl);
    paso_asignar(pl);
    paso_espera(pl);
    paso_ejecutar(pl);
    paso_liberar(pl);
    pl->tiempo++;
}

/* Busca un proceso por pid. NULL si no esta */
static Proceso *buscar(Planificador *pl, int pid) {
    int i;

    for (i = 0; i < pl->total; i++) {
        if (pl->procs[i]->pid == pid) return pl->procs[i];
    }
    return NULL;
}

/* Si el proceso esta en una CPU la libera; si esta en la cola de listos lo saca */
static void sacar_de_cpu_o_cola(Planificador *pl, Proceso *p) {
    int i;

    if (p->estado == EJECUCION) {
        pl->cpu[p->cpu] = NULL;
        p->cpu = -1;
    } else if (p->estado == LISTO) {
        for (i = 0; i < pl->listos.tam; i++) {
            if (cola_obtener(&pl->listos, i) == p) {
                cola_sacar_pos(&pl->listos, i);
                break;
            }
        }
    }
}

/* Bloqueo manual: simula una espera de E/S de 'ticks' ticks.
   Se puede bloquear a un proceso que esta en una CPU o esperando en la cola de listos */
int planificador_bloquear(Planificador *pl, int pid, int ticks) {
    Proceso *p = buscar(pl, pid);

    if (p == NULL) return 0;                 /* no existe */
    if (p->estado != EJECUCION && p->estado != LISTO) {
        return 0;   /* Nuevo, Bloqueado o Terminado: no se puede bloquear */
    }

    sacar_de_cpu_o_cola(pl, p);
    p->estado = BLOQUEADO;
    p->bloqueo = ticks;
    p->quantum_usado = 0;
    return 1;
}

/* Finalizar a la fuerza (comando k): el proceso pasa a Terminado y sale de CPU o cola */
int planificador_finalizar(Planificador *pl, int pid) {
    Proceso *p = buscar(pl, pid);

    if (p == NULL || p->estado == TERMINADO) return 0;

    sacar_de_cpu_o_cola(pl, p);
    p->estado = TERMINADO;
    p->fin = pl->tiempo;
    if (p->fin < p->llegada) p->fin = p->llegada;   /* aun no habia llegado */
    p->restante = 0;
    p->bloqueo = 0;
    p->cpu = -1;
    return 1;
}
