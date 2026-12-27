/* *****************************************************************************
 * Fecha: 24/11/2026
 * bit-ganging.h
 * Común a cualquier máquina (nrf-lpc)
 */

#ifndef BIT_BANGING_H
#define BIT_BANGING_H

#include <stdint.h>
#include <stdbool.h>
#include "hal_gpio.h"


/**
 * Inicia el bit-banging. Le asigna el pin dado.
 * Devuelve si consigue o falla asignar el pin
 */
bool hal_bit_banging_iniciar(HAL_GPIO_PIN_T pin);


/**
 * Transmitimos los datos desde la máquina a los leds.
 * Los bytes son la cantidad de información que le pasamos.
 * El buffer es un puntero a donde se empiezan a obtener datos
 */
bool hal_bit_banging_transferir(const uint8_t *buffer, uint16_t bytes);

#endif // BIT_BANGING_H
