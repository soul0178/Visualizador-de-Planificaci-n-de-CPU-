#include <stdio.h>
#include "proceso.h"
#include "cola.h"
#include "planificador.h"

int main() {
    Proceso procs[4];
    Planificador pl;
    int i, j;

    proceso_iniciar(&procs[0], 1, "A", 0, 3);
    proceso_iniciar(&procs[1], 2, "B", 0, 3);
    proceso_iniciar(&procs[2], 3, "C", 2, 3);
    proceso_iniciar(&procs[3], 4, "D", 3, 3);

    planificador_iniciar(&pl, 2);
    for (i = 0; i < 4; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    for (i = 0; i < 5; i++) {
        printf("tick %d: ", pl.tiempo);
        planificador_tick(&pl);
        printf("cola=[");
        for (j = 0; j < pl.listos.tam; j++) {
            printf("%s%s", j > 0 ? " " : "", cola_obtener(&pl.listos, j)->nombre);
        }
        printf("]\n");
    }

    printf("\nestados finales:\n");
    for (i = 0; i < 4; i++) {
        printf("  %s llegada=%d estado=%s\n", procs[i].nombre, procs[i].llegada,
               proceso_estado_texto(procs[i].estado));
    }
    return 0;
}
