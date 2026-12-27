/* *****************************************************************************
 * Fecha: 24/11/2026
 * hal_spi_easydma.h
 */

#ifndef HAL_SPI_EASYDMA_H
#define HAL_SPI_EASYDMA_H

#include <stdint.h>
#include <stdbool.h>

typedef struct{
	uint8_t numero_spim;
	uint8_t mosi_puerto;
	uint8_t mosi_pin;
	uint32_t frecuencia_hz;
	uint8_t sck_puerto;
	uint8_t sck_pin;
}hal_spi_easydma_t;


/**
 * Inicia el periférico de SPI (actualmente el SPIM0)
 */
bool hal_spi_easydma_iniciar(hal_spi_easydma_t *spi, 
	                           void((*callback)(void)));

/**
 * Sabemos si el SPI esta ocupado (transmitiendo) o no
 */
bool hal_spi_easydma_ocupado(void);


/**
 * Transferimos datos de la RAM a los leds.
 * El buffer es desde donde se empiezan a contar los datos
 * Los bytes son la cantidad de datos a enviar.
 * Devuelve si ha podido o no ejecutar la operación.
 */
bool hal_spi_easydma_transferir(const uint8_t *buffer_ram, uint16_t bytes);

#endif // HAL_SPI_EASYDMA_H
