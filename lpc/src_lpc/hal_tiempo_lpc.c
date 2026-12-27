/* *****************************************************************************
 * Temporizadores en LPC2105, Timer 0 y Timer 1
 * Implementacion para cumplir el hal_tiempo.h
 */
 
#include <LPC210x.H>
#include "hal_tiempo.h"

#include <stdbool.h>
#include <stddef.h>

#define PCLK_MHZ          15u
#define TICKS_PER_US      PCLK_MHZ
#define COUNTER_BITS      32u
#define COUNTER_MAX       (0xFFFFFFFFu)

/* ---- Tick libre con T1 ------------------------------*/
static volatile uint32_t s_overflows_t1 = 0; 

void T1_ISR(void) __irq {
    T1IR = 1;
    s_overflows_t1++;
    VICVectAddr = 0;
}

/* *****************************************************************************
 * Programa un contador de tick sobre Timer1, con maxima precisión y minimas interrupciones
 */
void hal_tiempo_iniciar_tick(hal_tiempo_info_t *out_info) {
    /* Timer1 como free-running: cuenta hasta MAX y se “resetea” por match */
    T1MR0 = COUNTER_MAX;
    T1MCR = 3;
    s_overflows_t1 = 0;

    VICVectAddr1 = (unsigned long)T1_ISR;
    VICVectCntl1 = 0x20 | 5;
    VICIntEnable |= (1u << 5);

    T1TCR = 2;
    T1TCR = 1;

    out_info->ticks_per_us   = TICKS_PER_US;
    out_info->counter_bits   = COUNTER_BITS;
    out_info->counter_max    = COUNTER_MAX;

}

uint64_t hal_tiempo_actual_tick64(void) {
    uint32_t hi1, lo1, hi2, lo2;

    lo1 = T1TC;
    hi1 = s_overflows_t1;
    lo2 = T1TC;
    if (lo2 < lo1) {
        /* ocurrió wrap entre lecturas: usar hi actualizado */
        hi2 = s_overflows_t1;
        return (((uint64_t)hi2) * ((uint64_t)COUNTER_MAX + 1u)) + lo2;
    }
    return (((uint64_t)hi1) * ((uint64_t)COUNTER_MAX + 1u)) + lo2;
}


/* ---- Reloj periódico con T0 ----------------------------------------------- */
static void (*s_cb)() = 0;

/* *****************************************************************************
 * Timer Interrupt Service Routine (Tn_ISR)
 * llama a la funcion de callbak que se ejecutara en modo irq
 */

void T0_ISR(void) __irq {
    if (s_cb) s_cb();
    T0IR = 1;
    VICVectAddr = 0;
}

static void hal_tiempo_periodico_config_tick(uint32_t periodo_en_tick) {
    T0TCR = 0;
    if (periodo_en_tick == 0) return;
    T0MR0 = periodo_en_tick - 1u;
    T0MCR = 3;
    VICVectAddr0 = (unsigned long)T0_ISR;
    VICVectCntl0 = 0x20 | 4;
}

static void hal_tiempo_periodico_set_callback(void (*cb)()) {
    s_cb = cb;
}

static void hal_tiempo_periodico_enable(bool enable) {
    if (enable) {
        VICIntEnable |= (1u << 4);
        T0TCR = 2; T0TCR = 1;
    } else {
        T0TCR = 0;
        VICIntEnClr = (1u << 4);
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

