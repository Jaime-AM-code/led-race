/* *****************************************************************************
 * Fecha: 14/10/2026
 * Capa del hal
 * hal_watchdog.h
 * Común a cualquier máquina
 * Soporta el drvier
 */
 
#ifndef HAL_WATCHDOG_H
#define HAL_WATCHDOG_H

#include <stdint.h>
#include <stdbool.h>

/**
 * Iniciamos el watchdog
 */
void hal_wd_iniciar(uint32_t mili_seg);

/**
 * Alimentamos al perro, así su contador (timeout) se reincia
 * y no termina. Detecta activdad.
 */
void hal_wd_alimentar(void);

/**
 * Nos dice si ha habido reset por WD o no.
 */
bool hal_wd_ultimo_reset(void);


/**
 * Adaptamos el watchdog al modo de espera.
 */
void hal_wd_poner_en_espera(void);


#endif // HAL_WATCHDOG_H
