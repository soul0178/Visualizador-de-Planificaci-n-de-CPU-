#include <stdio.h>
#include <string.h>
#include "proceso.h"

int main() {
    Proceso p;

    p.pid = 1234;
    strcpy(p.nombre, "bash");
    p.estado = LISTO;
    p.llegada = 0;
    p.rafaga = 5;
    p.restante = 5;

    printf("pid=%d nombre=%s estado=%d llegada=%d rafaga=%d restante=%d\n",
           p.pid, p.nombre, p.estado, p.llegada, p.rafaga, p.restante);
    return 0;
}

