#include <stdio.h>
#include "proceso.h"
#include "cola.h"
#include "sistema.h"
#include "planificador.h"

int main() {
    Proceso procs[MAX_PROCESOS];
    Planificador pl;
    int n, i;

    n = sistema_cargar_procesos(procs, MAX_CARGA);

    planificador_iniciar(&pl, 2);
    for (i = 0; i < n; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    printf("cargados=%d registrados=%d\n", n, pl.total);
    printf("tiempo=%d quantum=%d cola vacia? %d\n", pl.tiempo, pl.quantum, cola_vacia(&pl.listos));
    for (i = 0; i < NUM_CPUS; i++) {
        printf("CPU%d: %s\n", i, pl.cpu[i] == NULL ? "libre" : "ocupada");
    }

    printf("\nRegistrados (estado inicial):\n");
    for (i = 0; i < pl.total; i++) {
        printf("  pid=%d %s estado=%s\n", pl.procs[i]->pid, pl.procs[i]->nombre,
               proceso_estado_texto(pl.procs[i]->estado));
    }
    return 0;
}
