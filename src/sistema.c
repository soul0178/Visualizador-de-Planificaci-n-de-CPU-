#include <stdio.h>
#include <string.h>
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

/* lee el stat de cada proceso y lo muestra */
int sistema_cargar_procesos(Proceso procs[], int max) {
    DIR *dir;
    struct dirent *entrada;
    FILE *f;
    char ruta[300];
    char linea[512];
    char nombre[32];
    char estado;
    char *ini, *fin;
    int largo;
    int pid;

    dir = opendir("/proc");
    if (dir == NULL) return 0;

    while ((entrada = readdir(dir)) != NULL) {
        if (!es_numero(entrada->d_name)) continue;
       	snprintf(ruta, sizeof(ruta), "/proc/%s/stat", entrada->d_name);
        f = fopen(ruta, "r");
        if (f == NULL) continue;    /* el proceso pudo terminar mientras tanto */
        if (fgets(linea, sizeof(linea), f) == NULL) {
            fclose(f);
            continue;
        }
        fclose(f);

        /* El nombre va entre parentesis y puede tener espacios y hasta parentesis.
           Por eso se busca el primer '(' y el ULTIMO ')' */
        ini = strchr(linea, '(');
        fin = strrchr(linea, ')');
        if (ini == NULL || fin == NULL) continue;

        largo = (int)(fin - ini) - 1;
        if (largo > 31) largo = 31;
        strncpy(nombre, ini + 1, largo);
        nombre[largo] = '\0';

        sscanf(linea, "%d", &pid);
        sscanf(fin + 2, "%c", &estado);   /* despues de ") " viene el estado */

        printf("pid=%d nombre=%s estado=%c\n", pid, nombre, estado);
    }
    closedir(dir);
    return 0;
}
