#include <string.h>
#include "proceso.h"

/* Deja un proceso con valores iniciales */
void proceso_iniciar(Proceso *p, int pid, char *nombre, int llegada, int rafaga) {
    p->pid = pid;
    strncpy(p->nombre, nombre, 31);
    p->nombre[31] = '\0';
    p->estado = NUEVO;
    p->llegada = llegada;
    p->rafaga = rafaga;
    p->restante = rafaga;
    p->inicio = -1;
    p->fin = -1;
    p->espera = 0;
    p->cpu = -1;
    p->quantum_usado = 0;
    p->bloqueo = 0;
}

/* Devuelve el nombre del estado para imprimirlo */
char *proceso_estado_texto(Estado e) {
    if (e == NUEVO) return "Nuevo";
    if (e == LISTO) return "Listo";
    if (e == EJECUCION) return "Ejecucion";
    if (e == BLOQUEADO) return "Bloqueado";
    return "Terminado";
}
