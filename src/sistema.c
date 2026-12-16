#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "sistema.h"

/* Rafaga = 3 + cuantas veces se puede dividir utime entre 2 (aprox. log2), maximo 12.
   Se usa escala logaritmica porque utime varia en ordenes de magnitud:
   un proceso puede tener 0 y otro 100000. Asi las rafagas quedan repartidas. */
int sistema_calcular_rafaga(unsigned long utime) {
    int rafaga = RAFAGA_MIN;

    while (utime > 0 && rafaga < RAFAGA_MAX) {
        utime = utime / 2;
        rafaga++;
    }
    return rafaga;
}

/* 1 si el texto son solo digitos (las carpetas de procesos en /proc) */
static int es_numero(char *s) {
    int i;

    if (s[0] == '\0') return 0;
    for (i = 0; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) return 0;
    }
    return 1;
}

/* Lee /proc/<pid>/stat de cada proceso y llena el arreglo. Devuelve cuantos cargo */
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
    int pid, ppid;
    int n = 0;
    unsigned long utime;

    dir = opendir("/proc");
    if (dir == NULL) return 0;

    while ((entrada = readdir(dir)) != NULL && n < max) {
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
        if (fin[1] != ' ') continue;      /* despues del ')' debe venir un espacio */

        largo = (int)(fin - ini) - 1;
        if (largo > 31) largo = 31;
        strncpy(nombre, ini + 1, largo);
        nombre[largo] = '\0';

        if (sscanf(linea, "%d", &pid) != 1) continue;

        /* Despues de ") ": estado, ppid, 9 campos que se saltan, utime */
        if (sscanf(fin + 2, "%c %d %*s %*s %*s %*s %*s %*s %*s %*s %*s %lu",
                   &estado, &ppid, &utime) != 3) continue;

        /* Se saltan hilos del kernel (el pid 2 y sus hijos) y zombies:
           no tienen codigo propio que planificar */
        if (pid == 2 || ppid == 2 || estado == 'Z') continue;

        /* Todos llegan en el tick 0 como base inicial */
        proceso_iniciar(&procs[n], pid, nombre, 0, sistema_calcular_rafaga(utime));
        n++;
    }
    closedir(dir);
    return n;
}

/* Lista de los pids que lanzamos nosotros. Es la unica lista de la que se puede matar */
static int lanzados[MAX_PROCESOS];
static int num_lanzados = 0;

int sistema_lanzar_prueba(void) {
    pid_t pid;

    if (num_lanzados >= MAX_PROCESOS) return -1;

    pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        /* hijo: un proceso inofensivo que solo duerme */
        execlp("sleep", "sleep", "600", (char *)NULL);
        _exit(1);
    }
    lanzados[num_lanzados] = pid;
    num_lanzados++;
    return pid;
}

int sistema_terminar(int pid) {
    int i, j;

    for (i = 0; i < num_lanzados; i++) {
        if (lanzados[i] != pid) continue;

        kill(pid, SIGTERM);
        waitpid(pid, NULL, 0);   /* recoger al hijo para que no quede zombie */

        for (j = i; j < num_lanzados - 1; j++) lanzados[j] = lanzados[j + 1];
        num_lanzados--;
        return 1;
    }
    return 0;   /* no lo lanzamos nosotros: no se toca */
}

void sistema_limpiar(void) {
    while (num_lanzados > 0) sistema_terminar(lanzados[0]);
}
