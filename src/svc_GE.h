/* *****************************************************************************
 * Fecha: 14/10/2026
 * Servicio, capa run-time
 * svc_GE.h
 */
 
 #ifndef SVC_GE_H
 #define SVC_GE_H
 
 #include <stdint.h>
 
#define MAXIMA_PRIORIDAD 0
#define MINIMA_PRIORIDAD 255 // De 8 bits, prioridad es de 8 bits.
#define ev_VOID 0

typedef uint8_t EVENTO_T;
 
/**
 * Suscribimos una tarea a un evento. Cuando salte una alarma, se realizará
 * la función de callback pasada.
 */
void svc_GE_suscribir(EVENTO_T ID_evento, uint8_t prioridad , void (*cb_a_llamar)(EVENTO_T, uint32_t));


/**
 * Cancelamos la suscripcion de una tarea a un evento
 */
void svc_GE_cancelar(EVENTO_T ID_evento, void (*cb_a_llamar)(EVENTO_T, uint32_t));


/**
 * Reservamos y devolvemos un id unico para el evento
 */
EVENTO_T svc_GE_reservar_ID(void);  
 
#endif // SVC_GE_H
