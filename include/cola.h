#ifndef COLA_H
#define COLA_H

#include "proceso.h"

/* Cola simple: arreglo de punteros a procesos */
typedef struct {
    Proceso *items[MAX_PROCESOS];
    int tam;
} Cola;

void cola_iniciar(Cola *c);
int cola_vacia(Cola *c);
int cola_agregar(Cola *c, Proceso *p);   /* al final. Devuelve 0 si esta llena */
Proceso *cola_sacar(Cola *c);            /* el primero (FIFO). NULL si esta vacia */
Proceso *cola_obtener(Cola *c, int pos);    /* mirar sin sacar */
Proceso *cola_sacar_pos(Cola *c, int pos);  /* sacar uno en medio (para SJF) */

#endif
