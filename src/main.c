/* *****************************************************************************
 * Práctica 5
 * Fecha: 28/11/2026
 * Juego_leds_race
 * Pruebas de verificación
 * Jaime Aranda Y Adrián Almerge
 *
 * Etiqueta TEST en Pruebas.h y etiqueta DEBUG en svc_estadisticas.h
 * ****************************************************************************/

#include <stdint.h>
#include <stdbool.h>

#include "svc_Diagnostico.h"
#include "drv_consumo.h"
#include "rt_fifo.h"
#include "svc_alarma.h"
#include "rt_GE.h"
#include "drv_botones.h"
#include "drv_watchdog.h"
#include "Pruebas.h"
#include "drv_ws2812.h"
#include "led_race.h"
#include "svc_estadisticas.h"

#define BOTON_DESPERTAR 1
#define TIEMPO_WD_MS 10000 
#define EXTRA_TIEMPO_WD 200 


// MAIN -----------------------------------------------------------
//-----------------------------------------------------------------

int main(void){
	#ifdef DEBUG
	  svc_estadisticas_iniciar();
	#endif
	
#ifdef TEST
  //uint32_t verificacion_tira_leds_1 = prueba_verificar_tira_leds_1();
 	//uint32_t verificacion_tira_leds_2 = prueba_verificar_tira_leds_2();
	//int32_t verificacion_colores_leds = prueba_verificar_servicio_colores();
  //prueba_verificar_fifo();
	//prueba_verificar_watchdog();
	
#else
	uint8_t numero_botones;
	
	drv_tiempo_iniciar();
	svc_DIAGNOSTICO_iniciar();
	drv_consumo_iniciar();
	rt_FIFO_inicializar();
	rt_GE_iniciar(BOTON_DESPERTAR);
	svc_alarma_iniciar(rt_FIFO_encolar);
	EVENTO_T ev_PULSAR_BOTON = svc_GE_reservar_ID();
	numero_botones = drv_botones_iniciar(rt_FIFO_encolar, ev_PULSAR_BOTON);
	rt_GE_registrar_evento(ev_PULSAR_BOTON);
	
	app_iniciar_led_race(ev_PULSAR_BOTON, NUM_LEDS_TIRA, numero_botones);
	
	drv_wd_iniciar(TIEMPO_WD_MS + EXTRA_TIEMPO_WD);
	rt_GE_lanzador();

#endif
  while (1) { }
}
