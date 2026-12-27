/* *****************************************************************************
 * 27/10/pp2026
 * Capa driver
 * drv_consumo.h 
 * Trabaja usando el módulo de Diagnostico
 */

#include <stdint.h>

 
 #ifndef DRV_CONSUMO
 #define DRV_CONSUMO

/**
 * Inciamos la gestion del cosnumo. No devolvemos nada.
 */
void drv_consumo_iniciar(void);

/**
 * Pone el procesador en modo. No devolvemos nada. 
 * espera
 */
void drv_consumo_esperar(void);

/**
 * Pone el procesador en modo. No devolvemos nada. 
 * dormir
 */
void drv_consumo_dormir(void);
 
#endif // DRV_CONSUMO
