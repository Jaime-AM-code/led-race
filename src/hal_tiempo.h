/* *****************************************************************************
 * Hal de tiempo común a cualquier máquina.
 * Tenemos tick libre junto a un reloj periódico por IRQ.
 */
 
#ifndef HAL_TIEMPO
#define HAL_TIEMPO

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t ticks_per_us;
    uint8_t  counter_bits;
    uint32_t counter_max;
} hal_tiempo_info_t;

/**
 * Inicializa el contador libre (tick) y devuelve parámetros de conversión 
 * entre ellas, devuelve la constante ticks_per_us,
 * ticks_per_us permite pasar de los ticks del hardware a microsegundos
 */
void hal_tiempo_iniciar_tick(hal_tiempo_info_t *out_info);

/* Lectura del tick de 64 bits */
uint64_t hal_tiempo_actual_tick64(void);


/* --- Reloj periódico por IRQ --- */
void hal_tiempo_reloj_periodico_tick(uint32_t periodo_en_tick, 	void(*funcion_callback_drv)()); 


/* Configura el periodo en ticks (no arranca) */
void hal_tiempo_periodico_config_tick(uint32_t periodo_en_tick);

/* Registra el callback llamado desde la IRQ */
void hal_tiempo_periodico_set_callback(void (*cb)());

/* Habilita/Deshabilita el reloj periódico */
void hal_tiempo_periodico_enable(bool enable);

#endif // HAL_TIEMPO
