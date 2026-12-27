/* *****************************************************************************
 * Fecha: 14/10/2026
 * Hal.h de los botones. Común a cualquier máquina
 * Debemos trabajar sobre los botones de la placa
 */
 
 #ifndef HAL_EXT_INT_H
 #define HAL_EXT_INT_H
 
 #include <stdint.h>
 #include <stdbool.h>
 #include "hal_gpio.h"
	
 /**
 * Iniciamos un pin para recibir interrupciones externas
 */	
 void hal_ext_int_iniciar(HAL_GPIO_PIN_T pin, void(*cb_ext_int)(uint32_t));
 
 /**
 * Habilita interrupciones para un pin.
 * En NRF el pin actúa como canal
 */
 void hal_ext_int_habilitar_int(HAL_GPIO_PIN_T pin);
 
 /**
 * Deshabilita interrupciones para un pin 
 * En NRF el pin actúa como canal
 */
 void hal_ext_int_deshabilitar_int(HAL_GPIO_PIN_T pin);
 
 /**
 * Habilita recibir interrupciones para despertar
 * En NRF el pin actúa como canal
 */
 void hal_ext_int_habilitar_despertar(HAL_GPIO_PIN_T pin);
 
 /**
 * Deshabilita recibir interrupciones para despertar
 * En NRF el pin actúa como canal
 */
 void hal_ext_int_deshabilitar_despertar(HAL_GPIO_PIN_T pin);
 
 /**
 * Podemos leer un gpio para ver cuando cambia.
 */
 uint32_t hal_ext_int_leer(HAL_GPIO_PIN_T pin);
 
#endif //HAL_EXT_INT__H
