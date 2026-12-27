/* *****************************************************************************
 * Fecha: 24/11/2026
 * Capa driver
 * drv_ws2812.h
 */
 
 
#ifndef DRV_WS2812_H
#define DRV_WS2812_H


#include <stdint.h>
#include <stdbool.h>
#include "rgb_pixel.h"

#define NUM_LEDS_TIRA 80u //

typedef uint16_t NUMERO_LEDS_TIRA_t; 

/**
 * Inicamos los la tira de leds 
 */
bool drv_ws2812_iniciar(void);


/**
 * Realizamos la tranferencia de datos para encender/apgar los leds 
 */
bool drv_ws2812_transferir(const rgb_pixel_t *leds, NUMERO_LEDS_TIRA_t num_leds);

/**
 * Nos dice si hardware se encuentra ocupado
 */
bool drv_ws2812_ocupado(void);

#endif // DRV_WS2812_H
