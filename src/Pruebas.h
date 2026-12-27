/* *****************************************************************************
 * Fecha: 27/11/2026
 * Pruebas.h
 */
 
#ifndef PRUEBAS_H
#define PRUEBAS_H
 
#include <stdint.h>
#include <stdbool.h>
#include "drv_ws2812.h"

//#define TEST

/**
 * Probamos la tira de leds. Encendido/apagado todos a la vez
 */
uint32_t prueba_verificar_tira_leds_1(void);

/**
 * Probamos la tira de leds. Encendido/apagado leds uno tras otro
 */
uint32_t prueba_verificar_tira_leds_2(void);

/**
 * Probamos los colores.  Varaiacion de brillo
 */
uint32_t prueba_verificar_servicio_colores(void);

/**
 * Probamos la cola FIFO. Como reacciona al overflow.
 * Se ve en el watch1, con la varaible: fifo
 */
void prueba_verificar_fifo(void);

/**
 * Probamos el watchdog. Hacemos que salte el watchdog
 */
void prueba_verificar_watchdog(void);

#endif // PRUEBAS_H
