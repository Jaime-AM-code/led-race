/* *****************************************************************************
 * Fecha: 24/11/2026
 * Servicio, capa run-time
 * svc_colores.c 
 */
 
 #include <stdint.h>
 #include "svc_colores.h"
 #include "rgb_pixel.h"
 #include "drv_ws2812.h"
 
 
 #define NUM_COLORES_PALETA 256u
 
 #define NO_COLOR 0u
 #define NO_LEDS 0u
 
 #define MAXIMO_BRILLO 255u
 
 static rgb_pixel_t paleta[NUM_COLORES_PALETA];
 static uint8_t estado_actual[NUM_LEDS_TIRA];
 static rgb_pixel_t colores_finales[NUM_LEDS_TIRA];
 static uint8_t brillo_actual = MAXIMO_BRILLO;
 static uint16_t numero_leds = NO_LEDS;
 
 // AUXILIARES ---------------------------------------------------------------
 
 static bool puedo_iniciar(NUMERO_LEDS_TIRA_t num_leds, uint8_t brillo_inicial){
   return ((num_leds <= NUM_LEDS_TIRA) && (num_leds > NO_LEDS) && (brillo_inicial != 0));
 }
 
 static bool puedo_configurar(uint8_t posicion_paleta){
	 return ((posicion_paleta != INDICE_COLOR_NEGRO) && 
		       (posicion_paleta != INDICE_COLOR_BLANCO));
 }
 
 static bool puedo_pintar(uint16_t posicion_tira, uint8_t posicion_color){
	 return ((posicion_tira < numero_leds) && (posicion_color <= INDICE_COLOR_BLANCO));
 }
 
 
 static void iniciar_paleta(void){
	 for(uint16_t i = 0; i < NUM_COLORES_PALETA; i++){
		 paleta[i].g = NO_COLOR;
		 paleta[i].r = NO_COLOR;
		 paleta[i].b = NO_COLOR;
	 }
	 paleta[INDICE_COLOR_NEGRO] = (rgb_pixel_t){.r = 0u, .g = 0u, .b = 0u};
	 paleta[INDICE_COLOR_BLANCO] = (rgb_pixel_t){.r = 255u, .g = 255u, .b = 255u};
 }
 
 static rgb_pixel_t calcular_brillo(rgb_pixel_t color_deseado){
	 rgb_pixel_t color_final = {.r = 0, .g = 0, .b = 0};
	 color_final.r = (color_deseado.r * brillo_actual) / MAXIMO_BRILLO;
	 color_final.g = (color_deseado.g * brillo_actual) / MAXIMO_BRILLO;
	 color_final.b = (color_deseado.b * brillo_actual) / MAXIMO_BRILLO;
	 
	 return color_final;
 }
 
 
 // SVC ----------------------------------------------------------------------
 
 bool svc_color_iniciar(NUMERO_LEDS_TIRA_t num_leds, uint8_t brillo_inicial){
	 if(! puedo_iniciar(num_leds, brillo_inicial)){
		 return false;
	 }
	 if(! drv_ws2812_iniciar()){
		 return false;
	 }
	 
	 iniciar_paleta();
	 
	 for(uint16_t i = 0; i < NUM_LEDS_TIRA; i++){
		 estado_actual[i] = INDICE_COLOR_NEGRO;
		 colores_finales[i] = paleta[INDICE_COLOR_NEGRO];
	 }
	 
	 brillo_actual = brillo_inicial;
	 numero_leds = num_leds;
	 
	 if(! drv_ws2812_transferir(colores_finales, numero_leds)){
		return false;
	}

	while(drv_ws2812_ocupado()){ // Como es al iniciarlo podemos permitirnos ponerlo (no tenemos alarma, así que no se como afrontarlo)
		
	}
	 return true;
 }
 
 
 bool svc_color_configurar(uint8_t posicion_paleta, rgb_pixel_t color){
	 if(! puedo_configurar(posicion_paleta)){
		 return false;
	 }
	 paleta[posicion_paleta].r = color.r;
	 paleta[posicion_paleta].g = color.g;
	 paleta[posicion_paleta].b = color.b;
	 
	 return true;
 }
 
 
  bool svc_color_actualizar_leds(void){
		if(numero_leds == NO_LEDS){
			return false;
		}
		for(uint16_t i = 0; i < numero_leds; i++){
		  uint8_t cada_color = estado_actual[i];
		  colores_finales[i] = calcular_brillo(paleta[cada_color]);
	 }
		
	 bool transferido = drv_ws2812_transferir(colores_finales, numero_leds);
	 
	 return transferido;
	}
 
 
 bool svc_color_cambiar_brillo(uint8_t brillo_nuevo){
	 if(brillo_actual == brillo_nuevo){
		 return true;
	 } 
	 brillo_actual = brillo_nuevo;
	
	 return svc_color_actualizar_leds();
 }
 
 
  bool svc_color_pintar_led(NUMERO_LEDS_TIRA_t posicion_tira, uint8_t posicion_color){
		if(! puedo_pintar(posicion_tira, posicion_color)){
			return false;
		}
		estado_actual[posicion_tira] = posicion_color;
		return true;
 }
	
 
 void svc_color_limpiar_tira(void){
	 for(uint16_t i = 0; i < numero_leds; i++){
		 estado_actual[i] = INDICE_COLOR_NEGRO;
	 }
 }
 
 bool svc_colores_ocupado(void){
	 return drv_ws2812_ocupado();
 }
 
