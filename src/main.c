#include <stdio.h>
#include "proceso.h"
#include "cola.h"
#include "sistema.h"

int main() {
    Proceso procs[MAX_PROCESOS];
    Cola listos;
    Proceso *p;
    int n, i;

    n = sistema_cargar_procesos(procs, MAX_CARGA);
    printf("Se cargaron %d procesos reales\n\n", n);

    cola_iniciar(&listos);
    for (i = 0; i < n; i++) {
        procs[i].estado = LISTO;
        cola_agregar(&listos, &procs[i]);
    }

    printf("%-8s %-20s %-8s %-8s %-10s\n", "PID", "NOMBRE", "LLEGADA", "RAFAGA", "ESTADO");
    for (i = 0; i < listos.tam; i++) {
        p = cola_obtener(&listos, i);
        printf("%-8d %-20s %-8d %-8d %-10s\n", p->pid, p->nombre, p->llegada,
               p->rafaga, proceso_estado_texto(p->estado));
    }
    return 0;
}
