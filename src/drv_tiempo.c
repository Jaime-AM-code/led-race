/* *****************************************************************************
 * Driver/Manejador de los temporizadores
 * drv_tiempo.c
 * usa los servicos de hal_tiempo.h: 
 */
 
#include "drv_tiempo.h"
#include "hal_tiempo.h"
#include <stddef.h>

#define TICKS_POR_MS   1000u // 1ms --> 1000 ticks
#define TICKS_POR_US   1u // 1us --> 1 ticks

static hal_tiempo_info_t hardware_tiempo_info;

static uint32_t id_evento_guardado = 0;
static uint32_t ms_guardados = 0;
static void (*s_cb_app)(uint32_t, uint32_t) = NULL;

/**
 * Inicializa el reloj y empieza a contar
 */
bool drv_tiempo_iniciar(void){
	hal_tiempo_iniciar_tick(&hardware_tiempo_info);
	if(hardware_tiempo_info.ticks_per_us == 0){
	  return false;
	}
	
	return true;
}

/**
 * Tiempo desde que se inicio el temporizador en microsegundos
 */
Tiempo_us_t drv_tiempo_actual_us(void){
	Tiempo_us_t tiempo_acual = hal_tiempo_actual_tick64() / TICKS_POR_US;
	
	return tiempo_acual;
}

/**
 * tiempo desde que se inicio el temporizador en milisegundos
 */
Tiempo_ms_t drv_tiempo_actual_ms(void){
	Tiempo_us_t tiempo_acual = hal_tiempo_actual_tick64() / TICKS_POR_MS;
	
	return (Tiempo_ms_t)tiempo_acual;
}

/**
 * retardo: esperar un cierto tiempo en milisegundos
 */
void drv_tiempo_esperar_ms(Tiempo_ms_t ms){
  Tiempo_ms_t tiempo_inicial = drv_tiempo_actual_ms();
	while((drv_tiempo_actual_ms() - tiempo_inicial) < ms){
	
	}
}

/**
 * esperar hasta un determinado tiempo (en ms), devuelve el tiempo actual
 */
Tiempo_ms_t drv_tiempo_esperar_hasta_ms(Tiempo_ms_t ms){
	while((int32_t)(ms - drv_tiempo_actual_ms()) > 0){
	
	}
	return drv_tiempo_actual_ms();
}


static void drv_tiempo_cb_interno(void) {
    if (s_cb_app != NULL) {
        s_cb_app(id_evento_guardado, ms_guardados);
    }
}

void drv_tiempo_periodico_ms(Tiempo_ms_t ms, void(*funcion_callback_app)(), uint32_t ID_evento){
	 s_cb_app = (void(*)(uint32_t, uint32_t))funcion_callback_app;
	 id_evento_guardado = ID_evento;
	 ms_guardados = ms;
	
	 Ticks ticks = ms * TICKS_POR_MS * hardware_tiempo_info.ticks_per_us;
	 if(ticks == 0 || funcion_callback_app == NULL){
	   hal_tiempo_reloj_periodico_tick(0, NULL);
	 }else{
	   hal_tiempo_reloj_periodico_tick(ticks, drv_tiempo_cb_interno);
	 }	
}
