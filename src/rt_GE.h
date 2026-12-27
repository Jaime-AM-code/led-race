/* *****************************************************************************
 * Fecha: 14/10/2026
 * Capa run-time
 * rt_GE.h
 */
 
 
 #ifndef RT_GE_H
 #define RT_GE_H
 
 #include <stdint.h>
 #include "svc_Diagnostico.h"
 #include "svc_GE.h"
 #include "drv_botones.h"
 
 
 
 /**
 * Ejecuta el planificador.
 */
 void rt_GE_lanzador(void);
 
 /**
 * Iniciamos el planificador
 */
 void rt_GE_iniciar(BOTON_id_t boton__para_despertar);
 
 /**
 * Suscribirmos un evento genérico
 */
 void rt_GE_registrar_evento(EVENTO_T id_evento);
 
 
 /**
 * Obtenemos el id del evento inactividad
 */
 EVENTO_T obtener_ID_INACTIVIDAD(void);
 
 
#endif // RT_GE_H
