/* *****************************************************************************
 * Fecha: 29/10/2026
 * Capa run-time
 * fifo.c
 */
 #include "rt_fifo.h"
 #include <stdint.h>
 #include "svc_GE.h"
 #include "svc_Diagnostico.h"
 #include "drv_tiempo.h"
 #include "drv_concurrencia.h"
 #include "svc_estadisticas.h"
 
 #define INICIO_FIFO 0
 #define MAX_NUM_EVENTOS 128
 
typedef struct{
  EVENTO cola_eventos[MAX_NUM_EVENTOS];
	uint8_t numero_eventos_actuales;
	indice_cola_t siguiente_a_encolar; 
  indice_cola_t sigiente_a_extraer;
}FIFO;

static FIFO fifo;
 
 
// API --------------------------------------------------------------------------------------

 /**
 * Iniciamos todos los valores al inicio.
 * Hacemos que cada hueco este vacio al iniciar la cola.
 */
 void rt_FIFO_inicializar(void){
	 
	 fifo.numero_eventos_actuales = 0;
	 fifo.siguiente_a_encolar = INICIO_FIFO;
	 fifo.sigiente_a_extraer = INICIO_FIFO;
	 
	 for(uint8_t i = 0; i < MAX_NUM_EVENTOS; i++){
	     fifo.cola_eventos[i].ID_EVENTO = ev_VOID;
		   fifo.cola_eventos[i].auxData = 0;
		   fifo.cola_eventos[i].TS = 0;
	 }
 }
 
 
 
 void rt_FIFO_encolar(EVENTO_T ID_evento, uint32_t auxData){
	 drv_concurrencia_entrar();
	 if(fifo.numero_eventos_actuales >= MAX_NUM_EVENTOS){
		 drv_concurrencia_salir();
		 svc_DIAGNOSTICO_error();
		 while(1);
		  
	 }else{
	   fifo.cola_eventos[fifo.siguiente_a_encolar].TS = drv_tiempo_actual_us();
		 fifo.cola_eventos[fifo.siguiente_a_encolar].ID_EVENTO = ID_evento;
		 fifo.cola_eventos[fifo.siguiente_a_encolar].auxData = auxData;
		 fifo.siguiente_a_encolar ++;
		 if(fifo.siguiente_a_encolar >= MAX_NUM_EVENTOS){
		    fifo.siguiente_a_encolar = 0;
		 }
		 fifo.numero_eventos_actuales++;
		 svc_estadisticas_fifo(fifo.numero_eventos_actuales);
	 }
	 drv_concurrencia_salir();
 }
 
 
 uint8_t rt_FIFO_extraer(EVENTO_T *ID_evento, uint32_t* auxData, Tiempo_us_t *TS){
	 drv_concurrencia_entrar();
   if(fifo.numero_eventos_actuales == 0){
		 drv_concurrencia_salir();
	   return 0;
	 }else{
		 *ID_evento = fifo.cola_eventos[fifo.sigiente_a_extraer].ID_EVENTO;
		 *auxData = fifo.cola_eventos[fifo.sigiente_a_extraer].auxData;
		 *TS = fifo.cola_eventos[fifo.sigiente_a_extraer].TS;
		 fifo.sigiente_a_extraer++ ;
     if(fifo.sigiente_a_extraer >= MAX_NUM_EVENTOS){
		    fifo.sigiente_a_extraer = 0;
		 }
		 fifo.numero_eventos_actuales--;
		 drv_concurrencia_salir();
	   return 1;
	 }
 }
 
 
 uint32_t rt_FIFO_estadisticas(EVENTO_T ID_evento){
	  drv_concurrencia_entrar();
	  uint32_t numero_evento_encolado = 0;
	  if(ID_evento == ev_VOID){
			numero_evento_encolado = fifo.numero_eventos_actuales;
			drv_concurrencia_salir();
			return numero_evento_encolado;
		}
		for(uint32_t i = 0; i < MAX_NUM_EVENTOS; i++){
	    if(fifo.cola_eventos[i].ID_EVENTO == ID_evento){
	 	    numero_evento_encolado++;
	   	}
		}
	  drv_concurrencia_salir();
		return numero_evento_encolado;
}
