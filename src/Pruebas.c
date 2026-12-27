/* *****************************************************************************
 * Fecha: 27/11/2026
 * Pruebas.c
 */
 
 #include <stdint.h>
 #include "Pruebas.h"
 #include "drv_ws2812.h"
 #include "svc_colores.h"
 #include "rt_fifo.h"
 #include "svc_alarma.h"
 #include "rt_GE.h"
 #include "drv_watchdog.h"
 
 // PRUEBA LEDS -------------------------------------------------------------------------------------
 //--------------------------------------------------------------------------------------------------
  
 #define NUM_LEDS_PRUEBA 5u
 
 
 static const rgb_pixel_t colores[NUM_LEDS_PRUEBA] = {
    { .r = 64u, .g = 0u,  .b = 0u  }, 
    { .r = 64u, .g = 28u, .b = 0u  }, 
    { .r = 28u, .g = 28u, .b = 0u  }, 
    { .r = 0u,  .g = 64u, .b = 0u  }, 
    { .r = 0u,  .g = 0u,  .b = 64u }  
};

static const rgb_pixel_t apagado[NUM_LEDS_PRUEBA] = {0};
 
 // AUXILIARES ------------------------------------------------
 
 static void pausa_sisguiente_transmision(void){
    volatile unsigned int i = 8000000;
    while (i--);
 }
 
 // PRUEBAS ----------------------------------------------------
 
 
 uint32_t prueba_verificar_tira_leds_1(void){
	 if(! drv_ws2812_iniciar()){
		 return 1u;
	 }
	 while(1){
		if(! drv_ws2812_transferir(colores, NUM_LEDS_PRUEBA)){
			 return 2u;
		 }
		 pausa_sisguiente_transmision();
		 

			if(! drv_ws2812_transferir(apagado, NUM_LEDS_PRUEBA)){
			  return 3u;
		  }
		  pausa_sisguiente_transmision();
	 }
}
 
uint32_t prueba_verificar_tira_leds_2(void){
    rgb_pixel_t tira_actual[NUM_LEDS_PRUEBA] = {0};

    if(! drv_ws2812_iniciar()){
        return 1u;
    }

    while(1){
        for(uint8_t i = 0; i < NUM_LEDS_PRUEBA; i++){
					tira_actual[i] = colores[i];
            if(! drv_ws2812_transferir(tira_actual, NUM_LEDS_PRUEBA)){
                return 2u;
            }
            pausa_sisguiente_transmision();
            tira_actual[i] = (rgb_pixel_t){0};
            if(! drv_ws2812_transferir(apagado, NUM_LEDS_PRUEBA)){
                return 3u;
            }
            pausa_sisguiente_transmision();
        }
    }
}
 


 // PRUEBA COLORES ---------------------------------------------------------------------------------------
 // ------------------------------------------------------------------------------------------------------

#define INDICE_ROJO      1u
#define INDICE_VERDE     2u
#define INDICE_AZUL      3u
#define INDICE_AMARILLO  4u
#define INDICE_BLANCO    255u

#define BRILLO_BAJO      50u
#define BRILLO_MEDIO     130u
#define BRILLO_ALTO      255u

// AUXILIARES ------------------------------

static void iniciar_configurar(void){
	svc_color_iniciar(NUM_LEDS_PRUEBA, BRILLO_MEDIO);
  svc_color_configurar(INDICE_ROJO,     (rgb_pixel_t){.r = 255u, .g = 0u,   .b = 0u}); 
  svc_color_configurar(INDICE_VERDE,    (rgb_pixel_t){.r = 0u,   .g = 255u, .b = 0u}); 
  svc_color_configurar(INDICE_AZUL,     (rgb_pixel_t){.r = 0u,   .g = 0u,   .b = 255u}); 
  svc_color_configurar(INDICE_AMARILLO, (rgb_pixel_t){.r = 255u, .g = 200u, .b = 0u});
	
	pausa_sisguiente_transmision();
}

// PRUEBAS ----------------------------------

uint32_t prueba_verificar_servicio_colores(void) {
  iniciar_configurar();
  while (1){
      svc_color_limpiar_tira();
		  for(uint8_t i = 0; i < NUM_LEDS_PRUEBA; i++){
				svc_color_pintar_led(i, INDICE_ROJO);
        svc_color_pintar_led(i, INDICE_VERDE);
        svc_color_pintar_led(i, INDICE_AZUL);
        svc_color_pintar_led(i, INDICE_AMARILLO);
        svc_color_pintar_led(i, INDICE_BLANCO);
		  }
      
      if (!svc_color_actualizar_leds()) {
          return 1u;
      }
      pausa_sisguiente_transmision();

      if (!svc_color_cambiar_brillo(BRILLO_BAJO)) {
          return 2u;
      }
      pausa_sisguiente_transmision();

      if (!svc_color_cambiar_brillo(BRILLO_ALTO)) {
          return 3u;
      }
      pausa_sisguiente_transmision();

      if (!svc_color_cambiar_brillo(BRILLO_MEDIO)) {
          return 4u;
      }
      pausa_sisguiente_transmision();
  }
}

// PRUEBAS FIFO ----------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------

#define MAX_NUM_EVENTOS_PRUEBA 32

void prueba_verificar_fifo(void){
   static volatile uint32_t total_pendientes;
	 EVENTO_T evento_pulsar_boton = svc_GE_reservar_ID(); 
	 EVENTO ev_test = {.ID_EVENTO = evento_pulsar_boton, .auxData = 0xAA};
	 
	 rt_FIFO_inicializar();
	 for (uint32_t i = 0; i <= MAX_NUM_EVENTOS_PRUEBA; i++) {
        rt_FIFO_encolar(ev_test.ID_EVENTO, i); 
    }
	  rt_FIFO_encolar(ev_test.ID_EVENTO, 0xFF);
		total_pendientes = rt_FIFO_estadisticas(ev_VOID); 
}

// PRUEBAS WATCHDOG ----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------

#define TIEMPO_WD_MS 10000u

void prueba_verificar_watchdog(void){
	EVENTO ev_extraido;

	drv_wd_iniciar(TIEMPO_WD_MS);
	uint64_t ultimo_alimento = drv_tiempo_actual_ms();
	while(1){
		if (rt_FIFO_estadisticas(ev_VOID) > 0) {
        rt_FIFO_extraer(&ev_extraido.ID_EVENTO, &ev_extraido.auxData, &ev_extraido.TS);
    }
	}
}
