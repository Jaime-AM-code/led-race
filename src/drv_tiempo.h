/* *****************************************************************************
 * Driver/Manejador de los temporizadores
 * drv_tiempo.h
 * Exporta las funciones del driver de tiempo
 * Fundamental para programar alarmas.
 */
 
#ifndef DRV_TIEMPO_H
#define DRV_TIEMPO_H

#include <stdint.h>
#include <stdbool.h>

typedef uint64_t Tiempo_us_t;
typedef uint32_t Tiempo_ms_t;
typedef uint32_t Ticks;

/* Arranca el reloj; devuelve true si ok */
bool drv_tiempo_iniciar(void);

/* Tiempo desde inicio en micro/mili segundos */
Tiempo_us_t drv_tiempo_actual_us(void);
Tiempo_ms_t drv_tiempo_actual_ms(void);

/* Esperas bloqueantes */
void drv_tiempo_esperar_ms(Tiempo_ms_t ms);

/* Esperar hasta (deadline en ms). Devuelve el tiempo actual tras la espera. */
Tiempo_ms_t drv_tiempo_esperar_hasta_ms(Tiempo_ms_t deadline_ms);

/* Convierte el periodo de tiempo de milisegundos a ticks de hardware y 
 * programa el reloj del HAL. Al vencer cada periodo, se ejecutará el 
 * callback indicado asociándolo al ID_evento. 
 */
void drv_tiempo_periodico_ms(Tiempo_ms_t ms, void(*funcion_callback_app)(), uint32_t ID_evento);

#endif // DRV_TIEMPO_H
