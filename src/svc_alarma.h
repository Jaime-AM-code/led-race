/* *****************************************************************************
 * Fecha: 14/10/2026
 * Servicio, capa run-time
 * svc_alarma.h
 * Herrameinta sofwtware para generar eventos, ya sea de forma periódica o puntual
 */
 
 #ifndef SCV_ALARMA_H
 #define SCV_ALARMA_H
 
 #include <stdint.h>
 #include <stdbool.h>
 #include "svc_GE.h"

 #define PERIODICO true
 #define NO_PERIODICO false
 
 /**
 * Iniciamos el módulo de alarmas.
 */
 void svc_alarma_iniciar(void (*cb_a_llamar)(EVENTO_T, uint32_t));
 
 /**
 * Empaquetamos la informacion pasada por parámetros en una variable de 32 bits (alarma_flags).
 * retardo_ms = 24 bits (2^24 - 1 valores)
 */
 uint32_t svc_alarma_codificar(bool periodico, uint32_t retardo_ms, uint8_t flags);
 
 /**
 * Permite programar/desprogramar una alarma, siempre que haya disponibles
 */
 void svc_alarma_activar(uint32_t alarma_flags, EVENTO_T ID_evento, uint32_t auxdata);
 
#endif // SCV_ALARMA_HS
