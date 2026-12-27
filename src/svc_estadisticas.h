/* *****************************************************************************
 * Fecha: 7/12/2026
 * Servicio de estadísticas
 * svc_estadisticas.h
 */
 
 
#ifndef SVC_ESTADISTICAS_H
#define SVC_ESTADISTICAS_H

#include <stdint.h>

#define DEBUG

/**
 * Iniciamos las estadísticas
 */
void svc_estadisticas_iniciar(void);

/**
 * Obtenemos las estadísticas de la fifo
 */
void svc_estadisticas_fifo(uint32_t ocupacion_actual);

/**
 * Obtenemos las estadísticas de las alarmas
 */
void svc_estadisticas_alarmas(uint32_t alarmas_activas);

#endif // SVC_ESTADISTICAS_H
