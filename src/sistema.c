#include <stdio.h>
#include <ctype.h>
#include <dirent.h>
#include "sistema.h"

/* 1 si el texto son solo digitos (las carpetas de procesos en /proc) */
static int es_numero(char *s) {
    int i;

    if (s[0] == '\0') return 0;
    for (i = 0; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) return 0;
    }
    return 1;
}

/*  solo muestra los pids de /proc */
int sistema_cargar_procesos(Proceso procs[], int max) {
    DIR *dir;
    struct dirent *entrada;

    dir = opendir("/proc");
    if (dir == NULL) return 0;

    while ((entrada = readdir(dir)) != NULL) {
        if (!es_numero(entrada->d_name)) continue;
        printf("%s\n", entrada->d_name);
    }
    closedir(dir);
    return 0;
}
