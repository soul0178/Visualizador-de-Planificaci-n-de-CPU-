#include <stdio.h>
#include "proceso.h"
#include "sistema.h"

int main() {
    Proceso procs[MAX_PROCESOS];
    int n;

    n = sistema_cargar_procesos(procs, 15);
    printf("se cargaron %d procesos\n", n);
    return 0;
}
