/* *****************************************************************************
 * Fecha: 14/10/2026
 * Capa drvier
 * drv_botones.h
 */
 
 #ifndef DVR_BOTONES_H
 #define DVR_BOTONES_H
 
 #include <stdint.h>
 #include <stdbool.h>
 #include "svc_GE.h"
 
 
 #define NO_FLAGS 0
 
 typedef uint8_t BOTON_id_t;
 
 /**
 * Inicamos los botones. Devuelve el numero de botones 
 */
 uint32_t drv_botones_iniciar(void (*cb_a_llamar)(EVENTO_T, uint32_t), EVENTO_T ev_pulsar);
 
 
 /**
 * Actualizar avanza en el autómata
 */
 void drv_botones_actualizar(EVENTO_T evento, uint32_t aux);
 
 
 /**
 * Habilita leer del boton dado para despertar el sistema
 */
 void drv_botones_habilitar_despertar(BOTON_id_t boton);
 
 
 /**
 * Deshabilita leer del boton dado para despertar el sistema
 */
 void drv_botones_deshabilitar_despertar(BOTON_id_t boton);
 
 /**
 * Podemos saber su un boton está pulsado o no
 */
 bool drv_botones_boton_pulsado(BOTON_id_t id_boton);
 
#endif //DRV_BOTONES_H
