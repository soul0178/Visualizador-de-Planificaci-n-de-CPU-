#include <stdio.h>
#include "cola.h"

void cola_iniciar(Cola *c) {
    c->tam = 0;
}

int cola_vacia(Cola *c) {
    return c->tam == 0;
}

int cola_agregar(Cola *c, Proceso *p) {
    if (c->tam >= MAX_PROCESOS) return 0;
    c->items[c->tam] = p;
    c->tam++;
    return 1;
}

Proceso *cola_sacar(Cola *c) {
    int i;
    Proceso *p;

    if (c->tam == 0) return NULL;

    p = c->items[0];
    for (i = 0; i < c->tam - 1; i++) {
        c->items[i] = c->items[i + 1];
    }
    c->tam--;
    return p;
}
