#ifndef PROCESO_H
#define PROCESO_H

typedef enum { NUEVO, LISTO, EJECUCION, BLOQUEADO, TERMINADO } Estado;

typedef struct {
    int pid;
    char nombre[32];
    Estado estado;
    int llegada;    /* tick en que llega */
    int rafaga;     /* tiempo total de CPU necesario */
    int restante;   /* lo que le falta por ejecutar */
} Proceso;

void proceso_iniciar(Proceso *p, int pid, char *nombre, int llegada, int rafaga);
char *proceso_estado_texto(Estado e);

#endif
