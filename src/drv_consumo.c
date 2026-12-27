/* *****************************************************************************
 * 27/10/2026
 * Capa driver
 * drv_consumo.c 
 */
 
 
#include "drv_consumo.h"
#include "hal_consumo.h"
#include "svc_Diagnostico.h"
#include "drv_watchdog.h"

static volatile CANAL_T canal_esperando = CANAL_NO_VALIDO;
static volatile CANAL_T canal_durmiendo = CANAL_NO_VALIDO;

void drv_consumo_iniciar(void){
	 canal_esperando = svc_DIAGNOSTICO_reservar();
	 canal_durmiendo = svc_DIAGNOSTICO_reservar();
	
	 if (canal_esperando == CANAL_NO_VALIDO || canal_durmiendo == CANAL_NO_VALIDO) {
       svc_DIAGNOSTICO_error();
   }
	 svc_DIAGNOSTICO_senyalar(canal_esperando);
	 svc_DIAGNOSTICO_senyalar(canal_durmiendo);
   hal_consumo_iniciar();
}

void drv_consumo_esperar(void){
	 svc_DIAGNOSTICO_limpiar(canal_esperando);
	 drv_wd_poner_en_espera();
   hal_consumo_esperar();
	 svc_DIAGNOSTICO_senyalar(canal_esperando);
}

void drv_consumo_dormir(void){
	svc_DIAGNOSTICO_limpiar(canal_durmiendo);
  hal_consumo_dormir();
}

