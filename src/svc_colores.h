/* *****************************************************************************
 * Fecha: 24/11/2026
 * Servicio, capa run-time
 * svc_colores.h 
 */
 
 
 
#ifndef SVC_COLORES_H
#define SVC_COLORES_H

 #include <stdint.h>
 #include <stdbool.h>
 #include "rgb_pixel.h"
 #include "drv_ws2812.h"
 
 #define INDICE_COLOR_NEGRO 0u
 #define INDICE_COLOR_BLANCO 255u
 
 /**
 * Iniciamos la paleta de colores
 */
 bool svc_color_iniciar(NUMERO_LEDS_TIRA_t num_leds, uint8_t brillo_inicial);
 
 
 /**
 * Se expresa que color y dónde va en la paleta (LUT)
 * Si un color ya estaba configurado permite poder volver cambiarlo
 */
 bool svc_color_configurar(uint8_t posicion_paleta, rgb_pixel_t color);
 
 
 /**
 * Cambia el brillo con el que se ve el color actual
 * Si se quiere cambiar el brillo al que ya hay vigente, no hace nada
 */
 bool svc_color_cambiar_brillo(uint8_t brillo_nuevo);
 
 
 /**
 * Actualiza todos los leds a los valores vigentes
 * Es útil tanto para la capa de aplicación, como
 * para otras funciones svc_color
 */
 bool svc_color_actualizar_leds(void);
 
 /**
 * Asignamos un color de la paleta a un solo led dentro de la tira
 */
 bool svc_color_pintar_led(NUMERO_LEDS_TIRA_t posicion_tira, uint8_t posicion_color);
 
 /**
 * Limpia el estado actual antes de pasar al siguiente
 */
 void svc_color_limpiar_tira(void);
 
 /**
 * Vemos si la transferencia sigue ocupada
 */
 bool svc_colores_ocupado(void);
 
 
#endif // SVC_COLORES_H
