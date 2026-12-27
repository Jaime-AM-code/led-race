/* *****************************************************************************
 * Fecha: 7/12/2026
 * Servicio de estadísticas
 * svc_estadisticas.c
 */
 
 #include "svc_estadisticas.h"
 
 typedef struct{
	uint32_t maxima_ocupacion_fifo;
	uint32_t total_eventos_encolados_partida;
	uint32_t maximas_alarmas_simultaneas;
	uint32_t total_alarmas_partida;
}ESTADISTICAS_T;

 
 volatile ESTADISTICAS_T estadisticas;
 
 
 void svc_estadisticas_iniciar(void){
	 estadisticas.maxima_ocupacion_fifo = 0;
	 estadisticas.total_eventos_encolados_partida = 0;
	 estadisticas.maximas_alarmas_simultaneas = 0;
	 estadisticas.total_alarmas_partida = 0;
 }

#ifdef DEBUG
 
 void svc_estadisticas_fifo(uint32_t ocupacion_actual){
	 if(ocupacion_actual > estadisticas.maxima_ocupacion_fifo){
	   estadisticas.maxima_ocupacion_fifo = ocupacion_actual;
	 }
   estadisticas.total_eventos_encolados_partida++;   
 }
 
 void svc_estadisticas_alarmas(uint32_t alarmas_activas){
	 if(alarmas_activas > estadisticas.maximas_alarmas_simultaneas){
		 estadisticas.maximas_alarmas_simultaneas = alarmas_activas;
	 }
	 estadisticas.total_alarmas_partida++;
 }
#else
 void svc_estadisticas_fifo(uint32_t ocupacion_actual){
  (void)ocupacion_actual;
 }
 
 void svc_estadisticas_alarmas(uint32_t alarmas_activas){
   (void)alarmas_activas;
 }
 
#endif
