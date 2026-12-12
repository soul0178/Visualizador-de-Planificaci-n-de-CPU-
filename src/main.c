#include <stdio.h>
#include "proceso.h"
#include "cola.h"

int main() {
    Proceso procs[3];
    Cola listos;
    int i;

    proceso_iniciar(&procs[0], 100, "firefox", 0, 5);
    proceso_iniciar(&procs[1], 101, "bash", 1, 2);
    proceso_iniciar(&procs[2], 102, "gcc", 2, 8);

    cola_iniciar(&listos);
    printf("cola vacia? %d\n", cola_vacia(&listos));

    for (i = 0; i < 3; i++) {
        procs[i].estado = LISTO;
        cola_agregar(&listos, &procs[i]);
    }

    printf("cola vacia? %d, tamano %d\n", cola_vacia(&listos), listos.tam);
    for (i = 0; i < listos.tam; i++) {
        printf("  posicion %d: pid=%d %s\n", i, listos.items[i]->pid, listos.items[i]->nombre);
    }
    return 0;
}

