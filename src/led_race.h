/* *****************************************************************************
 * Fecha: 01/12/2026
 * Capa Aplicación
 * leds_race.h
 */
 
 #ifndef LED_RACE_H
 #define LED_RACE_H
 
 #include <stdint.h>
 #include "rt_GE.h"
 #include "drv_ws2812.h"
 
 /** 
 * Incimiamos el juego led race
 */
 void app_iniciar_led_race(EVENTO_T evento_pulsar_boton, NUMERO_LEDS_TIRA_t numero_leds_circuito,
	                         uint8_t numero_botones_inicio);
 
#endif // LED_RACE_H
