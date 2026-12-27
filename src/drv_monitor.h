/* *****************************************************************************
 * 27/10/2026
 * Capa driver
 * drv_monitor.h
 * Dan soporte al sercicio de Diagnostico. 
*/
 
#ifndef DRV_MONITOR_H
#define DRV_MONITOR_H

#include <stdint.h>

typedef uint8_t Monitor_id_t; 

/**
 * Al iniciar devuelve el número de monitores 
 * disponibles
 */
uint32_t drv_monitor_iniciar(void);

/**
 * Ponemos a 1 el monitor 
 *
 */
void drv_monitor_marcar(Monitor_id_t id);

/**
 * Ponemos a 0 el monitor 
 *
 */
 void drv_monitor_desmarcar(Monitor_id_t id);

#endif // DRV_MONITOR_H
