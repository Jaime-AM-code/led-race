/* *****************************************************************************
 * Temporizadores en nRF, Timer 0 y Timer 1
 * Implementacion para cumplir el hal_tiempo.h
 */
 
 
#include <nrf.h>
#include "hal_tiempo.h"

#include <stdbool.h>
#include <stddef.h>  

#define PCLK_MHZ          16u
#define TICKS_PER_US      1u
#define COUNTER_BITS      32u
#define COUNTER_MAX       (0xFFFFFFFFu)

// Reloj de máxima precisión, sobre TIMER1 ------------------------------------------------
static volatile uint32_t s_overflows_t1 = 0;

//Trabajamos sobre el TIMER1, pero canal 0
void TIMER1_IRQHandler(void){
	 volatile uint32_t dummy;
   NRF_TIMER1->EVENTS_COMPARE[0] = 0;
	 s_overflows_t1++;
	 dummy = NRF_TIMER1->EVENTS_COMPARE[0];
}

void hal_tiempo_iniciar_tick(hal_tiempo_info_t *out_info) {
  NRF_TIMER1->TASKS_STOP = 1;
	
	NRF_TIMER1->MODE = TIMER_MODE_MODE_Timer;
	NRF_TIMER1->BITMODE = TIMER_BITMODE_BITMODE_32Bit;
	NRF_TIMER1->PRESCALER = 4;
	NRF_TIMER1->CC[0] = COUNTER_MAX;
	NRF_TIMER1->SHORTS = TIMER_SHORTS_COMPARE0_CLEAR_Msk;
	NRF_TIMER1->INTENSET = TIMER_INTENSET_COMPARE0_Msk;
	s_overflows_t1 = 0;
	
	NVIC_EnableIRQ(TIMER1_IRQn);
	
	NRF_TIMER1->TASKS_CLEAR = 1;
	NRF_TIMER1->TASKS_START = 1;
	
	out_info->ticks_per_us = TICKS_PER_US;
	out_info->counter_bits = COUNTER_BITS;
	out_info->counter_max = COUNTER_MAX;

}

// Contar los desbordamientos
uint64_t hal_tiempo_actual_tick64(void) {
   uint32_t hi1, lo1, hi2, lo2;
	 
	 NRF_TIMER1->TASKS_CAPTURE[1] = 1;
	 lo1 = NRF_TIMER1->CC[1];
   hi1 = s_overflows_t1;
	 NRF_TIMER1->TASKS_CAPTURE[1] = 1;
	 lo2 = NRF_TIMER1->CC[1];
	
	 if(lo2 < lo1){
	   hi2 = s_overflows_t1;
		 return (((uint64_t)hi2) * ((uint64_t)COUNTER_MAX + 1u)) + lo2;
	 }
	 return (((uint64_t)hi1) * ((uint64_t)COUNTER_MAX + 1u)) + lo2;
}

// Reloj periódico, sobre TIMER0 -----------------------------------------------------------

static void (*s_cb)() = 0;

/**
* Manejador de interrupciones del timer 0.
* 
**/
void TIMER0_IRQHandler(void){
	volatile uint32_t dummy;
	if(NRF_TIMER0->EVENTS_COMPARE[0] != 0){
	    NRF_TIMER0->EVENTS_COMPARE[0] = 0;
	    if(s_cb != 0){
			  s_cb();
			}
			dummy = NRF_TIMER0->EVENTS_COMPARE[0];
	}
}

static void hal_tiempo_periodico_set_callback(void (*cb)(void)) {
    s_cb = cb;
}

static void hal_tiempo_periodico_config_tick(uint32_t periodo_en_tick) {
    NRF_TIMER0->TASKS_STOP = 1;
    if (periodo_en_tick == 0) return;
    NRF_TIMER0->MODE = TIMER_MODE_MODE_Timer;
	  NRF_TIMER0->BITMODE = TIMER_BITMODE_BITMODE_32Bit;
	  NRF_TIMER0->PRESCALER = 4;
	  NRF_TIMER0->CC[0] = periodo_en_tick;
	  NRF_TIMER0->SHORTS = TIMER_SHORTS_COMPARE0_CLEAR_Msk; 
	  NRF_TIMER0->INTENSET = TIMER_INTENSET_COMPARE0_Msk;
}


static void hal_tiempo_periodico_enable(bool enable) {
    if (enable) {
        NRF_TIMER0->TASKS_CLEAR = 1;
			  NVIC_EnableIRQ(TIMER0_IRQn);
			  NRF_TIMER0->TASKS_START = 1;
    } else {
        NRF_TIMER0->TASKS_STOP = 1;
        NVIC_DisableIRQ(TIMER0_IRQn);
    }
}


void hal_tiempo_reloj_periodico_tick(uint32_t periodo_en_tick, void (*funcion_callback_drv)(void)){
    /* Así se evita ISR en mitad de cambios) */
    hal_tiempo_periodico_enable(false);

    hal_tiempo_periodico_set_callback(funcion_callback_drv);

    hal_tiempo_periodico_config_tick(periodo_en_tick);

    if (periodo_en_tick != 0u && funcion_callback_drv != NULL) {
        hal_tiempo_periodico_enable(true);
    } else {
        hal_tiempo_periodico_enable(false);
    }
}

