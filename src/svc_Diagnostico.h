/* *****************************************************************************
 * Fecha: 14/10/2026
 * Servicio, capa run-time
 * svc_Diagnostico.c
 *
 * Este módulo sirve para monitorear recursos relacionados con la gestión
 * no lo usaremos para reservar elementos del juego.
 */
 
 
 #ifndef SVC_DIAGNOSTICO_H
 #define SVC_DIAGNOSTICO_H
 
 #include <stdint.h>
 
 #define CANAL_NO_VALIDO 1000 // No vamos a tener 1000 canales.
 
typedef uint32_t CANAL_T;
 
 typedef enum{
	 err_OK = 0,
	 err_INVALIDO = 1,
	 err_SIN_CANALES = 2,
 }err_t;
 
 /**
 * Iniciamos los canales, y reservamos el de error
 */
 err_t svc_DIAGNOSTICO_iniciar(void);
 
 /**
 * Otorgamos un canal disponible. Si no hay libres
 * devolvemos el de error
 */
 CANAL_T svc_DIAGNOSTICO_reservar(void);
 
 
 /**
 * Es el flanco de subida. Equivalente al marcar.
 */
 err_t svc_DIAGNOSTICO_senyalar(CANAL_T canal);
 
 
 /**
 * Es el flanco de bajada. Equivalente al desmarcar.
 */
 err_t svc_DIAGNOSTICO_limpiar(CANAL_T canal);
 
 
 /**
 * Marca permanentemente el canal compartido de error
 */
 void svc_DIAGNOSTICO_error(void);
 
 
#endif // SVC_DIAGNOSTICO_H
