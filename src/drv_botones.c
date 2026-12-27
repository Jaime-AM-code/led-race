/* *****************************************************************************
 * Fecha: 14/10/2026
 * Capa drvier
 * drv_botones.c
 */
 
 
#include <stdint.h>
#include <stdbool.h>
#include "drv_botones.h"
#include "hal_ext_int.h"
#include "board.h"
#include "hal_gpio.h"
#include "svc_alarma.h"
#include "svc_GE.h"

#define RETARDO_TRP 20
#define RETARDO_TEP 40
#define RETARDO_TRD 20


typedef HAL_GPIO_PIN_T PIN_T;

typedef enum estados{
	e_esperando = 0,
	e_rebotes = 1,
	e_muestreo = 2,
	e_salida = 3
}estado_boton;

typedef struct{
	estado_boton estado;
	PIN_T pin;
	EVENTO_T id_alarma;
}BOTON_T;


static const PIN_T pines_botones[BUTTONS_NUMBER] = BUTTONS_LIST;
static BOTON_T botones[BUTTONS_NUMBER];
static void (*f_cb)(EVENTO_T, uint32_t) = 0;
static EVENTO_T ev_PULSAR_BOTON = ev_VOID;


// AUXILIARES ----------------------------------------------------------

/**
 * Buscamos y devolvemos y boton determinado 
 */
static uint32_t buscar_boton(PIN_T pin_buscado){
	for(uint8_t i = 0; i < BUTTONS_NUMBER; i++){
		if(botones[i].pin == pin_buscado){
			return i;
		}
	}
	return BUTTONS_NUMBER;
}

/**
 * Deshabilitamos más interrupciones y pasamos a 
 * estado rebotes. Lanzamos alarma
 */
static void callback_hal(PIN_T pin){
	uint32_t id_boton = buscar_boton(pin);
	if(id_boton == BUTTONS_NUMBER){
		return;
	}
	if(f_cb != 0){
		f_cb(ev_PULSAR_BOTON, id_boton);
	}
	hal_ext_int_deshabilitar_int(pin);
	
	botones[id_boton].estado = e_rebotes;
	uint32_t alarma = svc_alarma_codificar(NO_PERIODICO, RETARDO_TRP, NO_FLAGS);
	svc_alarma_activar(alarma, botones[id_boton].id_alarma, id_boton);
}


// Driver -------------------------------------------------------------

bool drv_botones_boton_pulsado(BOTON_id_t id_boton){
	return (hal_ext_int_leer(botones[id_boton].pin) == BUTTONS_ACTIVE_STATE);
} 

// Es el autómata
// aux = id_boton
void drv_botones_actualizar(EVENTO_T evento, uint32_t aux){
	(void)evento;
	if(aux >= BUTTONS_NUMBER){
		return;
	}
	uint32_t alarma;
	switch(botones[aux].estado){
		case e_rebotes:
			botones[aux].estado = e_muestreo;
		  alarma = svc_alarma_codificar(NO_PERIODICO, RETARDO_TEP, NO_FLAGS);
	    svc_alarma_activar(alarma, botones[aux].id_alarma, aux);
		  break;
		
		case e_muestreo:
			if(drv_botones_boton_pulsado(aux)){
				alarma = svc_alarma_codificar(NO_PERIODICO, RETARDO_TEP, NO_FLAGS);
				svc_alarma_activar(alarma, botones[aux].id_alarma, aux);
			}else{
				botones[aux].estado = e_salida;
			  alarma = svc_alarma_codificar(NO_PERIODICO, RETARDO_TRD, NO_FLAGS);
				svc_alarma_activar(alarma, botones[aux].id_alarma, aux);
			}
		  break;
			
		case e_salida:
			botones[aux].estado = e_esperando;
		  hal_ext_int_habilitar_int(botones[aux].pin);
		  break;
		
		case e_esperando:
			break;
	}
}


uint32_t drv_botones_iniciar(void (*cb_a_llamar)(EVENTO_T, uint32_t), EVENTO_T ev_pulsar){
	ev_PULSAR_BOTON = ev_pulsar;
	f_cb = cb_a_llamar;
	
	for(uint8_t i = 0; i < BUTTONS_NUMBER; i++){
		botones[i].pin = pines_botones[i];
		botones[i].estado = e_esperando;
		botones[i].id_alarma = svc_GE_reservar_ID();
		
		svc_GE_suscribir(botones[i].id_alarma, MAXIMA_PRIORIDAD, drv_botones_actualizar);
		hal_ext_int_iniciar(botones[i].pin, callback_hal);
	}
	return (uint32_t)BUTTONS_NUMBER;
}


void drv_botones_habilitar_despertar(BOTON_id_t boton){
	 if(boton < BUTTONS_NUMBER){
		 hal_ext_int_habilitar_despertar(botones[boton].pin);
	 }
 }

 
 void drv_botones_deshabilitar_despertar(BOTON_id_t boton){
	 if(boton < BUTTONS_NUMBER){
		 hal_ext_int_deshabilitar_despertar(botones[boton].pin);
	 }
}
