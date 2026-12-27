/* *****************************************************************************
 * Fecha: 29/10/2026
 * Capa run-time
 * fifo.h
 * Cola de eventos generados para ser tratados
 * Interrupcion hal --> evento generado
 */
 
#ifndef RT_FIFO_H
#define RT_FIFO_H

#include <stdint.h>
#include "drv_tiempo.h"
#include "svc_GE.h" 

typedef struct {
EVENTO_T ID_EVENTO;
uint32_t auxData;
Tiempo_us_t TS;
} EVENTO;

typedef uint8_t indice_cola_t;

/**
 * Iniciamos la cola circular. 
 * 
 */
void rt_FIFO_inicializar(void);

/**
 * Encolamos un evento. Si esta llena la cola, marcamos 
 * overflow, y se queda en bucle infinito. 
 * Asignamos Time Stamp (TS) internamente
 */
void rt_FIFO_encolar(EVENTO_T ID_evento, uint32_t auxData);

/**
 * Sacamos un evento de la cola. Devolvemos 0 si no hay evento, y 1 en caso 
 * de que sí había evento. Realmente no extraer u evento, solo lo deja como tratdo, 
 * pero dentro de la cola.
 */
uint8_t rt_FIFO_extraer(EVENTO_T *ID_evento, uint32_t* auxData, Tiempo_us_t *TS);

/**
 * Nos devuelve el número de veces que se ha ENCOLADO
 * Si buscamos ev_VOID nos devuelve el número total de elementos de la cola (ALCTUALMENTE los no tratados)
 */
uint32_t rt_FIFO_estadisticas(EVENTO_T ID_evento);

#endif // DRV_TIEMPO_H

