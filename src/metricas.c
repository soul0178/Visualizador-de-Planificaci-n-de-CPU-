#include "metricas.h"

int metricas_terminados(Planificador *pl) {
    int i, n = 0;

    for (i = 0; i < pl->total; i++) {
        if (pl->procs[i]->estado == TERMINADO) n++;
    }
    return n;
}

float metricas_espera_promedio(Planificador *pl) {
    int i, n = 0;
    float suma = 0;

    for (i = 0; i < pl->total; i++) {
        if (pl->procs[i]->estado == TERMINADO) {
            suma += pl->procs[i]->espera;
            n++;
        }
    }
    if (n == 0) return 0;        /* evita dividir entre 0 */
    return suma / n;
}

float metricas_retorno_promedio(Planificador *pl) {
    int i, n = 0;
    float suma = 0;

    for (i = 0; i < pl->total; i++) {
        if (pl->procs[i]->estado == TERMINADO) {
            suma += pl->procs[i]->fin - pl->procs[i]->llegada;
            n++;
        }
    }
    if (n == 0) return 0;        /* evita dividir entre 0 */
    return suma / n;
}

float metricas_utilizacion(Planificador *pl, int cpu) {
    if (pl->tiempo == 0) return 0;   /* aun no paso ningun tick */
    return 100.0 * pl->ocupada[cpu] / pl->tiempo;
}
