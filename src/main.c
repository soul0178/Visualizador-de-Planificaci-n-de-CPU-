#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include "proceso.h"
#include "planificador.h"
#include "sistema.h"
#include "interfaz.h"

Proceso procs[MAX_PROCESOS];
Planificador pl;

/* Pide un numero por teclado. Si el usuario solo da Enter, devuelve 'defecto' */
int leer_numero(char *pregunta, int defecto) {
    char linea[64];
    int n;

    printf("%s [%d]: ", pregunta, defecto);
    fflush(stdout);
    if (fgets(linea, sizeof(linea), stdin) == NULL) return defecto;
    if (sscanf(linea, "%d", &n) != 1 || n <= 0) return defecto;
    return n;
}

/* Procesos fijos para probar sin depender de /proc (se usa con: ./visualizador demo) */
int cargar_demo() {
    int rafagas[7] = {5, 3, 8, 2, 6, 4, 4};
    int llegadas[7] = {0, 0, 0, 0, 0, 0, 3};
    int i;

    for (i = 0; i < 7; i++) {
        proceso_iniciar(&procs[i], i + 1, "demo", llegadas[i], rafagas[i]);
    }
    return 7;
}

/* Si un proceso de prueba termino en la simulacion, se termina tambien su sleep real */
void cerrar_terminados() {
    int i;

    for (i = 0; i < pl.total; i++) {
        if (pl.procs[i]->estado == TERMINADO) sistema_terminar(pl.procs[i]->pid);
    }
}

/* Ctrl+C: no dejar procesos sleep huerfanos */
void al_interrumpir(int senal) {
    sistema_limpiar();
    _exit(0);
}

/* Comando k: saca el proceso de la simulacion. Solo mata el proceso real si es de prueba */
void comando_matar(char *linea, char *mensaje) {
    int pid;

    if (sscanf(linea, "k %d", &pid) != 1) {
        strcpy(mensaje, "Uso: k PID");
    } else if (!planificador_finalizar(&pl, pid)) {
        sprintf(mensaje, "No existe el pid %d en la simulacion (o ya termino)", pid);
    } else if (sistema_terminar(pid)) {
        sprintf(mensaje, "Proceso %d finalizado y su sleep real fue terminado", pid);
    } else {
        sprintf(mensaje, "Proceso %d finalizado SOLO en la simulacion (no es de prueba, no se toca en el SO)", pid);
    }
}

/* Comando n: lanza un sleep real y lo agrega a la simulacion */
void comando_nuevo(char *linea, char *mensaje) {
    int rafaga = 5, pid;
    Proceso *nuevo;

    sscanf(linea, "n %d", &rafaga);
    if (rafaga < 1 || rafaga > 30) rafaga = 5;

    if (pl.total >= MAX_PROCESOS) {
        strcpy(mensaje, "No caben mas procesos.");
        return;
    }
    pid = sistema_lanzar_prueba();
    if (pid < 0) {
        strcpy(mensaje, "No se pudo lanzar el proceso de prueba.");
        return;
    }
    nuevo = &procs[pl.total];
    proceso_iniciar(nuevo, pid, "prueba-sleep", pl.tiempo, rafaga);
    planificador_agregar(&pl, nuevo);
    sprintf(mensaje, "Proceso de prueba creado: pid %d, rafaga %d (entra en el proximo tick)", pid, rafaga);
}

int main(int argc, char *argv[]) {
    char linea[100];
    char mensaje[200] = "";
    int n, i, k, pid, ticks, alg, quantum = 2;

    signal(SIGINT, al_interrumpir);

    alg = leer_numero("Algoritmo (1 = Round Robin, 2 = SJF)", 1);
    if (alg != ALG_SJF) {
        alg = ALG_RR;
        quantum = leer_numero("Quantum", 2);
    }

    if (argc > 1 && strcmp(argv[1], "demo") == 0) n = cargar_demo();
    else n = sistema_cargar_procesos(procs, MAX_CARGA);

    if (n == 0) {
        printf("No se cargo ningun proceso. Se pudo leer /proc?\n");
        return 1;
    }

    planificador_iniciar(&pl, alg, quantum);
    for (i = 0; i < n; i++) {
        planificador_agregar(&pl, &procs[i]);
    }

    while (1) {
        interfaz_dibujar(&pl, mensaje);
        strcpy(mensaje, "");
        printf("[Enter] tick | a: 10 ticks | n [rafaga]: nuevo | k PID: finalizar | b PID [N]: bloquear | q: salir > ");
        fflush(stdout);
        if (fgets(linea, sizeof(linea), stdin) == NULL) break;

        if (linea[0] == 'q') {
            break;
        } else if (linea[0] == 'n') {
            comando_nuevo(linea, mensaje);
        } else if (linea[0] == 'k') {
            comando_matar(linea, mensaje);
        } else if (linea[0] == 'b') {
            k = sscanf(linea, "b %d %d", &pid, &ticks);
            if (k < 1) {
                strcpy(mensaje, "Uso: b PID [ticks]");
            } else {
                if (k < 2) ticks = 3;
                if (planificador_bloquear(&pl, pid, ticks)) sprintf(mensaje, "Proceso %d bloqueado %d ticks", pid, ticks);
                else sprintf(mensaje, "No se pudo bloquear el pid %d", pid);
            }
        } else if (planificador_terminado(&pl)) {
            strcpy(mensaje, "Todos los procesos terminaron. Usa q para salir.");
        } else if (pl.tiempo >= MAX_TICKS) {
            strcpy(mensaje, "Se alcanzo el limite de ticks.");
        } else if (linea[0] == 'a') {
            for (k = 0; k < 10 && !planificador_terminado(&pl); k++) {
                planificador_tick(&pl);
                cerrar_terminados();
                interfaz_dibujar(&pl, "Avanzando...");
                usleep(300000);
            }
        } else {
            planificador_tick(&pl);
            cerrar_terminados();
        }
    }
    sistema_limpiar();   /* no dejar procesos sleep vivos al salir */
    return 0;
}
