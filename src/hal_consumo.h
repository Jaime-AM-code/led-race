/* *****************************************************************************
 * 27/10/2026
 * Capa driver
 * hal_consumo.h
 * Común a cualquier máquina
 */
 
 
#ifndef HAl_CONSUMO_H
#define HAl_CONSUMO_H
 
#include <stdint.h>

#define BIT_SLEEPDEEP 2


/**
 * Inciamos la gestion del cosnumo. No devolvemos nada. 
 * No realiza ninguna operación, es mera legibilidad y para
 * mantener el patrón de trabajo con cada módulo del proyecto
 */
void hal_consumo_iniciar(void);

/**
 * Pone el procesador en modo espera, reposo ligero. 
 * No devolvemos nada. 
 */
void hal_consumo_esperar(void);

/**
 * Pone el procesador en modo dormir (consumo mínimo) 
 * No devolvemos nada. 
 */
void hal_consumo_dormir(void);

#endif // HAL_CONSUMO
