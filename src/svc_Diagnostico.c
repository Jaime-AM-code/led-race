/* *****************************************************************************
 * Fecha: 14/10/2026
 * Servicio, capa run-time
 * svc_Diagnostico.c
 *
 * Se apoya en el driver de monitores
 */
 
 
 #include <stdint.h>
 #include <stdbool.h>
 #include "drv_monitor.h"
 #include "svc_Diagnostico.h"
 
 #define MAX_CANALES 4 // MONITOR_NUMBER = 4
 #define CANAL_ERRORES 0
  
 typedef struct{
  Monitor_id_t monitor;
	bool ocupado;
 }CANAL_INFO_T;
 
 static CANAL_INFO_T canales[MAX_CANALES];
 
 // AUXILIARES -----------------------------------------
 
 static bool canal_ocupado(CANAL_T canal){
   return ((canal < MAX_CANALES) && (canal != CANAL_ERRORES) && (canales[canal].ocupado));
 }
 
 // DIAGNOSTICO -----------------------------------------
 
  err_t svc_DIAGNOSTICO_iniciar(void){
		drv_monitor_iniciar();
		for(CANAL_T i = 0; i < MAX_CANALES; i++){
			canales[i].monitor = (Monitor_id_t)(i + 1); 
			if(i == CANAL_ERRORES){ // Monitor 1 = Canal 0
				canales[i].ocupado = true;	
			}else{
				canales[i].ocupado = false;
			}
		}
		return err_OK;
	}
 
	CANAL_T svc_DIAGNOSTICO_reservar(void){
	   for(CANAL_T i = 0; i < MAX_CANALES; i++){
			 if(!canales[i].ocupado){
				 canales[i].ocupado = true;
				 return i;
			 }
		 }
		 return CANAL_NO_VALIDO;
	}
	
	
	err_t svc_DIAGNOSTICO_senyalar(CANAL_T canal){
		if(! canal_ocupado(canal)){
		  return err_INVALIDO;
		}
		drv_monitor_marcar(canales[canal].monitor);
		return err_OK;
	}
 
	
	err_t svc_DIAGNOSTICO_limpiar(CANAL_T canal){
		if(! canal_ocupado(canal)){
		  return err_INVALIDO;
		}
		drv_monitor_desmarcar(canales[canal].monitor);
		return err_OK;
	}
	
	
void svc_DIAGNOSTICO_error(void){
	drv_monitor_marcar(canales[CANAL_ERRORES].monitor);
}
