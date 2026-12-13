#include <stdio.h>
#include <dirent.h>
#include "sistema.h"

/*  solo muestra todo lo que hay en /proc */
int sistema_cargar_procesos(Proceso procs[], int max) {
    DIR *dir;
    struct dirent *entrada;

    dir = opendir("/proc");
    if (dir == NULL) return 0;

    while ((entrada = readdir(dir)) != NULL) {
        printf("%s\n", entrada->d_name);
    }
    closedir(dir);
    return 0;
}
