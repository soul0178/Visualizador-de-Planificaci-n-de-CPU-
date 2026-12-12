#include <stdio.h>
#include "proceso.h"
#include "cola.h"

int main() {
    Proceso procs[3];
    Cola listos;
    Proceso *p;
    int i;

    proceso_iniciar(&procs[0], 100, "firefox", 0, 5);
    proceso_iniciar(&procs[1], 101, "bash", 1, 2);
    proceso_iniciar(&procs[2], 102, "gcc", 2, 8);

    cola_iniciar(&listos);
    for (i = 0; i < 3; i++) {
        procs[i].estado = LISTO;
        cola_agregar(&listos, &procs[i]);
    }

    printf("tamano %d\n", listos.tam);
    while (!cola_vacia(&listos)) {
        p = cola_sacar(&listos);
        printf("saque %s, quedan %d\n", p->nombre, listos.tam);
    }

    p = cola_sacar(&listos);
    printf("sacar de cola vacia devuelve NULL? %d\n", p == NULL);
    return 0;
}

