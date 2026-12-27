/* *****************************************************************************
 * Práctica 4
 * Fecha: 14/10/2026
 * hal_watchdog_nrf.c
 */
 
 #include <nrf.h>
 #include <stdint.h>
 #include <stdbool.h>
 #include "hal_watchdog.h"
 
 
 #define LFLCK_Hz 32768u
 #define QUITAR_CICLO_EXTRA 1u
 #define MIL 1000u
 #define RESET_MSK (1u << 1)
 
 
 void hal_wd_iniciar(uint32_t mili_seg){
	 if(mili_seg == 0){
		 mili_seg = 1;
	 }
	 NRF_WDT->CONFIG = (WDT_CONFIG_SLEEP_Run  << WDT_CONFIG_SLEEP_Pos) |
                     (WDT_CONFIG_HALT_Pause << WDT_CONFIG_HALT_Pos);
	 NRF_WDT->CRV = ((mili_seg * LFLCK_Hz)/MIL) - QUITAR_CICLO_EXTRA;
	 NRF_WDT->RREN = (WDT_RREN_RR0_Enabled << WDT_RREN_RR0_Pos);
	 NRF_WDT->TASKS_START = 1;
   hal_wd_alimentar();
 }
 
 
 void hal_wd_alimentar(void){
	 NRF_WDT->RR[0] = WDT_RR_RR_Reload;
}
 
 
bool hal_wd_ultimo_reset(void){
	bool hay_reset = (NRF_POWER->RESETREAS & RESET_MSK) != 0;
	if(hay_reset){
		NRF_POWER->RESETREAS = RESET_MSK;
	}
	return hay_reset;
}


void hal_wd_poner_en_espera(void){
	// Solo podemos leer.
}
