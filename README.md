# Visualizador de planificación de CPU

Link del repositorio: <https://github.com/soul0178/Visualizador-de-Planificaci-n-de-CPU->

Es un visualizador de planificación de CPU con una arquitectura de 4 CPU's. Usa dos algoritmos de planificación: Round Robin (apropiativo, con quantum configurable) y SJF (no apropiativo). Carga procesos activos del sistema operativo y muestra dinámicamente el estado de cada uno.

Es una simulación: el programa lee los procesos reales de Linux, pero la planificación la hace él mismo sobre 4 CPU's simuladas. No cambia la forma en que Linux planifica nada.

## Cómo usarlo

```
make                  # compila
./visualizador        # usa los procesos reales del sistema (/proc)
./visualizador demo   # usa 7 procesos fijos de ejemplo
make pruebas          # corre las pruebas automáticas
```

Al empezar pregunta el algoritmo (1 = Round Robin, 2 = SJF) y el quantum. Si se da Enter, usa el valor que sale entre corchetes.

## Comandos

| Comando | Qué hace |
| --- | --- |
| Enter | avanza 1 tick |
| `a` | avanza 10 ticks seguidos |
| `n [ráfaga]` | crea un proceso de prueba (un `sleep` real) |
| `k PID` | finaliza un proceso |
| `b PID [N]` | bloquea un proceso N ticks (simula una espera de E/S) |
| `q` | salir |

## Qué se ve en pantalla

- Las 4 CPU's y qué proceso tiene cada una.
- La cola de listos.
- La línea de tiempo: qué proceso usó cada CPU en los últimos ticks.
- La tabla de procesos con su estado, cada estado de un color distinto.
- Las métricas.

## Flujo&#32;

El tiempo avanza de a un **tick**. En cada tick el planificador hace estos pasos, en orden:

1. **Llegadas:** los procesos nuevos cuyo tiempo de llegada ya pasó entran a la cola de listos.
2. **Bloqueados:** a los bloqueados se les resta 1 a su espera. Al llegar a 0 vuelven a la cola.
3. **Asignar:** cada CPU libre toma un proceso de la cola. En Round Robin toma el primero. En SJF toma el que tiene menos tiempo restante.
4. **Espera:** los procesos que siguen en la cola suman 1 de espera.
5. **Ejecutar:** cada CPU ocupada ejecuta 1 unidad de su proceso.
6. **Liberar:** si un proceso terminó, deja la CPU. En Round Robin, si se acabó el quantum y hay alguien esperando, el proceso vuelve al final de la cola.

Los estados de un proceso son Nuevo, Listo, En ejecución, Bloqueado y Terminado:

```
Nuevo -> Listo -> Ejecución -> Terminado
             ^        |
             |        v
             +---- Bloqueado
```

## Decisiones de diseño

- Se definió una variable global que admite 100 procesos como máximo, al igual que ticks (500)
- **Una cola global:** las 4 CPU's comparten una sola cola. La CPU que queda libre toma al siguiente.
- **Round Robin:** cada proceso usa la CPU hasta que se acaba el quantum. Si nadie espera en la cola, el proceso sigue sin cambio de contexto.
- **SJF no apropiativo:** se elige el proceso con menor tiempo restante y nadie le quita la CPU hasta que termina. Si hay empate gana el que llegó primero, y si sigue el empate, el de menor PID.
- **Procesos reales:** un proceso real no tiene tiempo de llegada ni ráfaga, así que se completan. La llegada es el tick 0. La ráfaga es `3 + log2(utime)` con máximo 12, donde `utime` es el tiempo de CPU que el proceso ya usó (se lee de `/proc/<pid>/stat`). Se cargan como máximo 15 procesos y se saltan los hilos del kernel y los zombies.
- **Bloqueo:** se hace a mano con el comando `b`. El proceso sale de la CPU o de la cola, espera N ticks y vuelve a la cola de listos.
- **Cambio de contexto:** solo se cuenta, no consume ticks.

## Métricas

- **Espera promedio:** ticks que los procesos pasaron en la cola de listos.
- **Retorno promedio:** fin menos llegada.
- **Utilización por CPU:** ticks ocupada dividido entre ticks transcurridos, en porcentaje.
- Los promedios se calculan solo con los procesos que ya terminaron.
- También se muestran los cambios de contexto de cada CPU.

## Procesos de prueba

- `n` lanza un `sleep` de verdad con `fork` y `exec`, y su PID real entra a la simulación.
- `k` saca un proceso de la simulación. Solo mata el proceso real si lo creó este programa. Con un proceso del sistema solo lo finaliza en la simulación y no lo toca.
- Si un proceso de prueba termina en la simulación, su `sleep` también se cierra.
- Al salir con `q` o con Ctrl+C se cierran los `sleep` que queden vivos.

## Módulos

Los archivos `.h` están en `include/` y los `.c` en `src/`.

| Módulo | Qué hace |
| --- | --- |
| `proceso` | Define qué datos tiene un proceso (pid, nombre, estado, llegada, ráfaga, restante, espera...) y sus 5 estados. |
| `cola` | Una cola simple de procesos. Se puede agregar, sacar el primero o sacar uno de cualquier posición. |
| `sistema` | Habla con el sistema operativo. Lee `/proc` para cargar procesos, calcula la ráfaga, y crea y mata los procesos de prueba. |
| `planificador` | Es el centro del programa. Tiene las 4 CPU's, la cola global, Round Robin, SJF, el tick, el bloqueo y la finalización. |
| `metricas` | Calcula la espera promedio, el retorno promedio y la utilización de cada CPU. |
| `interfaz` | Dibuja la pantalla en la terminal con colores. Solo muestra, no cambia nada. |
| `main` | Pregunta el algoritmo, carga los procesos y repite: dibujar, leer un comando y ejecutarlo. |
| `tests/pruebas.c` | Pruebas automáticas, se corren con `make pruebas`. |

## 
