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
