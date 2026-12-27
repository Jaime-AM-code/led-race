/* *****************************************************************************
 * Fecha: 14/10/2026
 * Capa run-time
 * rt_GE.c
 */
 
 #include <stdint.h>
 #include "svc_GE.h"
 #include "rt_GE.h"
 #include "svc_Diagnostico.h"
 #include "drv_consumo.h"
 #include "svc_alarma.h"
 #include "rt_fifo.h"
 #include "drv_botones.h"
 #include "drv_watchdog.h"
 
 #define rt_GE_MAX_SUSCRITOS 4
 #define ID_EVENTOS_MAX (ev_VOID + 16)
 #define NUM_EVENTOS (ID_EVENTOS_MAX + 1) // ID empieza en 0
 
 #define PRIORIDAD_PULSAR_BOTON (MAXIMA_PRIORIDAD + 1)
 
 #define NO_CALLBACK 0
 #define TIEMPO_INNACTIVIDAD_MS 20000 // 20 segundos sin jugar y se apaga
 #define NO_FLAGS 0 
 
 typedef void (*cb_GE)(EVENTO_T, uint32_t);
 
 typedef struct{
	 uint8_t prioridad;
	 cb_GE callback;
 }TAREA_SUSCRITA;
 
 typedef struct{
	 TAREA_SUSCRITA tareas[rt_GE_MAX_SUSCRITOS];
	 uint8_t num_suscritos;
 }LISTA_SUSCITROS;
 
 static CANAL_T canal_gestor;
 static EVENTO_T siguiente_ID_libre;
 static LISTA_SUSCITROS tabla_subscripciones[NUM_EVENTOS];
 static BOTON_id_t boton_despertar = 0;
 
 static EVENTO_T ev_INACTIVIDAD = ev_VOID;
 
 // Funciones auxiliares -------------------------------------------------------------------------------------
 
 /**
 * Vemos is los parametros son válidos
 */
 static bool parametros_validos(EVENTO_T ID_evento, void (*cb_a_llamar)(EVENTO_T, uint32_t)){
   return (ID_evento > ev_VOID && ID_evento < NUM_EVENTOS && cb_a_llamar != NO_CALLBACK);
 }
 
 
 /**
 * Actualizamos el timeout de actividad del usuario
 */
 static void rt_GE_actualizar(EVENTO_T ID_evento, uint32_t aux){
	 
	 static uint32_t reactivaciones = 0;
	 
	 if(ID_evento == ev_INACTIVIDAD){
		 drv_botones_habilitar_despertar(boton_despertar);
		 drv_consumo_dormir();
		 drv_botones_deshabilitar_despertar(boton_despertar);
	 }else{
        reactivaciones += 1;
        svc_alarma_activar(svc_alarma_codificar(NO_PERIODICO, TIEMPO_INNACTIVIDAD_MS, NO_FLAGS),
                           ev_INACTIVIDAD, reactivaciones);
    }                                                       
 }
 
 // FUNCIONES DEL GESTOR --------------------------------------------------------------------------------------
 
 // No lo podemos quitar por el uso de la prioridad, que no puede estar en el main
 void rt_GE_registrar_evento(EVENTO_T id_evento){
	 svc_GE_suscribir(id_evento, PRIORIDAD_PULSAR_BOTON, rt_GE_actualizar);
 }
 
 void svc_GE_suscribir(EVENTO_T ID_evento, uint8_t prioridad , void (*cb_a_llamar)(EVENTO_T, uint32_t)){
	 uint8_t posicion_tarea = 0;
	 
	 if (! parametros_validos(ID_evento, cb_a_llamar)) {
        return;
    }
	 
	 if(tabla_subscripciones[ID_evento].num_suscritos >= rt_GE_MAX_SUSCRITOS){
		 svc_DIAGNOSTICO_error();
	   while(1){}
	 }
	 while((posicion_tarea < tabla_subscripciones[ID_evento].num_suscritos) && 
		     (tabla_subscripciones[ID_evento].tareas[posicion_tarea].prioridad <= prioridad)){
					 posicion_tarea += 1;
	 }
	 for(uint8_t i = tabla_subscripciones[ID_evento].num_suscritos; i > posicion_tarea; i--){
		 tabla_subscripciones[ID_evento].tareas[i] = tabla_subscripciones[ID_evento].tareas[i - 1];
	 }
	 
	 tabla_subscripciones[ID_evento].tareas[posicion_tarea].prioridad = prioridad;
	 tabla_subscripciones[ID_evento].tareas[posicion_tarea].callback = cb_a_llamar;
	 tabla_subscripciones[ID_evento].num_suscritos += 1;
 }
 
 
 
 void svc_GE_cancelar(EVENTO_T ID_evento, void (*cb_a_llamar)(EVENTO_T, uint32_t)){	 
	 if (! parametros_validos(ID_evento, cb_a_llamar)) {
        return;
   }
	 uint8_t maximas_tareas = tabla_subscripciones[ID_evento].num_suscritos;
	 
   for(uint8_t i = 0; i < maximas_tareas; i++){
		 if(tabla_subscripciones[ID_evento].tareas[i].callback == cb_a_llamar){
			 for(uint8_t j = i; j < (maximas_tareas - 1); j++) {
           tabla_subscripciones[ID_evento].tareas[j] = tabla_subscripciones[ID_evento].tareas[j + 1];
       }
			 tabla_subscripciones[ID_evento].tareas[maximas_tareas - 1].prioridad = MINIMA_PRIORIDAD;
       tabla_subscripciones[ID_evento].tareas[maximas_tareas - 1].callback = NO_CALLBACK;
       tabla_subscripciones[ID_evento].num_suscritos -= 1;
			 break;
		 }
	 }
 }
 
 void rt_GE_iniciar(BOTON_id_t boton__para_despertar){
	 canal_gestor = svc_DIAGNOSTICO_reservar();
	 if (canal_gestor == CANAL_NO_VALIDO) {
      svc_DIAGNOSTICO_error();
	    while(1){}
    }
	  boton_despertar = boton__para_despertar;
	 
	 siguiente_ID_libre = ev_VOID + 1;
	 for(uint8_t i = 0; i < NUM_EVENTOS; i++){
		 tabla_subscripciones[i].num_suscritos = 0;
		 for(uint8_t j = 0; j < rt_GE_MAX_SUSCRITOS; j++){
		    tabla_subscripciones[i].tareas[j].prioridad = MINIMA_PRIORIDAD;
			  tabla_subscripciones[i].tareas[j].callback = NO_CALLBACK;
		 }
	 }
	 ev_INACTIVIDAD = svc_GE_reservar_ID();
	 svc_GE_suscribir(ev_INACTIVIDAD, MAXIMA_PRIORIDAD, rt_GE_actualizar);
 }
 
 
 void rt_GE_lanzador(void){
	 EVENTO_T ID_evento;
	 uint32_t auxData;
	 Tiempo_us_t TS;
	 
	 svc_alarma_activar(svc_alarma_codificar(NO_PERIODICO, TIEMPO_INNACTIVIDAD_MS, NO_FLAGS), ev_INACTIVIDAD, NO_FLAGS);	
   while(1){
		 if(rt_FIFO_extraer(&ID_evento, &auxData, &TS)){
			 drv_wd_alimentar();
			 if((ID_evento > ev_VOID) && (ID_evento < NUM_EVENTOS)){
				 svc_DIAGNOSTICO_senyalar(canal_gestor);
				 for(uint8_t i = 0; i < tabla_subscripciones[ID_evento].num_suscritos; i++){
					 if(tabla_subscripciones[ID_evento].tareas[i].callback != NO_CALLBACK){
						 tabla_subscripciones[ID_evento].tareas[i].callback(ID_evento, auxData);
					 }
				 }
				 svc_DIAGNOSTICO_limpiar(canal_gestor);
			 }
		 }else{
			 drv_consumo_esperar();
		 }
	 }
 }
 
 
 EVENTO_T svc_GE_reservar_ID(void){
	 EVENTO_T evento_reservado = siguiente_ID_libre;
	 if(siguiente_ID_libre > ID_EVENTOS_MAX){
		 svc_DIAGNOSTICO_error();
	   while(1){}
	 }
	 siguiente_ID_libre += 1;
	 return evento_reservado;
 }

 
 
 EVENTO_T obtener_ID_INACTIVIDAD(){
	return ev_INACTIVIDAD;
}
