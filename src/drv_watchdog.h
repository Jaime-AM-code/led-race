/* *****************************************************************************
 * Fecha: 14/11/2026
 * Capa driver
 * drv_watchdog.h
 * wd = watch dog
 */
 
#ifndef DRV_WATCHDOG_H
#define DRV_WATCHDOG_H

#include <stdint.h>
#include <stdbool.h>

/**
 * Iniciamos el watchdog
 */
 void drv_wd_iniciar(uint32_t mili_seg);
 
 
/**
 * Alimentamos al perro, así su contador (timeout) se reincia
 * y no termina. Detecta activdad.
 */
 void drv_wd_alimentar(void);
 
 
 /**
 *Nos dice si ha habido reset por WD o no
 * Usado para las estadísticas
 */
 bool drv_wd_ultimo_reset(void);
 
 
 /**
 * Adaptamos el watchdog al modo de espera.
 */
void drv_wd_poner_en_espera(void);


#endif // DRV_WATCHDOG_H
