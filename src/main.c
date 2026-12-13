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

    printf("Cola con %d procesos:\n", listos.tam);
    for (i = 0; i < listos.tam; i++) {
        p = cola_obtener(&listos, i);
        printf("  pos %d: pid=%d %s rafaga=%d\n", i, p->pid, p->nombre, p->rafaga);
    }

    p = cola_sacar_pos(&listos, 1);
    printf("saque la posicion 1: %s\n", p->nombre);

    p = cola_obtener(&listos, 5);
    printf("cola_obtener(5) es NULL? %d\n", p == NULL);

    p = cola_sacar(&listos);
    printf("saque el primero: %s\n", p->nombre);

    p = cola_obtener(&listos, 0);
    printf("quedan %d, el que queda es %s\n", listos.tam, p->nombre);
    return 0;
}
