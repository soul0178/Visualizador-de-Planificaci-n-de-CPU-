#ifndef PROCESO_H
#define PROCESO_H
#define MAX_PROCESOS 100

typedef enum { NUEVO, LISTO, EJECUCION, BLOQUEADO, TERMINADO } Estado;

typedef struct {
    int pid;
    char nombre[32];
    Estado estado;
    int llegada;    /* tick en que llega */
    int rafaga;     /* tiempo total de CPU necesario */
    int restante;   /* lo que le falta por ejecutar */
    int inicio;     /* primer tick en CPU (-1 si aun no corre) */
    int fin;        /* tick en que termina (-1 si no termino) */
    int espera;     /* ticks que paso en la cola de listos */
    int cpu;        /* CPU donde corre (-1 si no esta en ninguna) */
} Proceso;

void proceso_iniciar(Proceso *p, int pid, char *nombre, int llegada, int rafaga);
char *proceso_estado_texto(Estado e);

#endif
