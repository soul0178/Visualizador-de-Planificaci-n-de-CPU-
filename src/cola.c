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

/* Devuelve el de la posicion pos sin sacarlo. NULL si no existe */
Proceso *cola_obtener(Cola *c, int pos) {
    if (pos < 0 || pos >= c->tam) return NULL;
    return c->items[pos];
}

/* Saca el de la posicion pos y corre los demas una casilla */
Proceso *cola_sacar_pos(Cola *c, int pos) {
    int i;
    Proceso *p;

    if (pos < 0 || pos >= c->tam) return NULL;

    p = c->items[pos];
    for (i = pos; i < c->tam - 1; i++) {
        c->items[i] = c->items[i + 1];
    }
    c->tam--;
    return p;
}

/* Sacar el primero es sacar la posicion 0 */
Proceso *cola_sacar(Cola *c) {
    return cola_sacar_pos(c, 0);
}
