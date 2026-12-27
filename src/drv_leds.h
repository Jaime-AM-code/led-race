/* *****************************************************************************
 * Codigo de la Práctica2. NO USADO
 * NO es la tira de leds, hace referencia a los leds de la placa.
 */

#ifndef DRV_LEDS_H
#define DRV_LEDS_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint8_t LED_id_t;
#define LED_ID_INVALID ((LED_id_t)0xFF)

typedef enum {
    LED_OFF = 0,
    LED_ON  = 1,
} LED_status_t;

/**
 * @brief Inicializa el subsistema de LEDs.
 *
 * Configura los GPIO como salida, apaga todos los LEDs y devuelve
 * el número de LEDs disponibles en la plataforma.
 */
unsigned int drv_leds_iniciar(void);

/**
 * @brief Establece el estado de un LED (idempotente).
 *
 * @param id     Identificador del LED (1..N).
 * @param estado LED_ON o LED_OFF.
 * @return 1 si ok, 0 si id fuera de rango.
 */
int drv_led_establecer(LED_id_t id, LED_status_t estado);

/**
 * @brief Obtiene el estado lógico de un LED.
 *
 * @param id         Identificador del LED (1..N).
 * @param out_estado Puntero de salida: se escribe LED_ON o LED_OFF.
 * @return 1 si ok (out_estado válido), 0 si id fuera de rango.
 */
int drv_led_estado(LED_id_t id, LED_status_t *out_estado);

/**
 * @brief Conmuta el estado de un LED (ON <-> OFF).
 *
 * @param id Identificador del LED (1..N).
 * @return 1 si ok, 0 si id fuera de rango.
 */
int drv_led_conmutar(LED_id_t id);

#if 0
/* ---- Funciones opcionales de alto nivel ---- */

/** Devuelve de nuevo el número total de LEDs disponibles */
unsigned int drv_leds_cantidad(void);

/** Enciende todos los LEDs disponibles */
void drv_leds_encender_todos(void);

/** Apaga todos los LEDs disponibles */
void drv_leds_apagar_todos(void);

#endif /* opcionales */

#ifdef __cplusplus
}
#endif

#endif /* DRV_LEDS_H */
