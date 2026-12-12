#include <stdio.h>
#include "proceso.h"

int main() {
    Proceso p;

    proceso_iniciar(&p, 1234, "bash", 0, 5);

    printf("pid=%d nombre=%s estado=%s llegada=%d rafaga=%d restante=%d\n",
           p.pid, p.nombre, proceso_estado_texto(p.estado), p.llegada, p.rafaga, p.restante);

    p.estado = LISTO;
    printf("ahora el estado es %s\n", proceso_estado_texto(p.estado));
    return 0;
}

