/* *****************************************************************************
 * 27/10/2026
 * Capa driver
 * hal_consumo_nrf.c
 */
 
 #include <nrf.h>
 #include "hal_consumo.h"
 
 void hal_consumo_iniciar(void){
 
 }
 
 /**
 * SLEEPDEEP = 0
 */
 void hal_consumo_esperar(void){
   SCB->SCR &= ~(1UL << BIT_SLEEPDEEP);
	 __WFI(); 
 }
 
 void hal_consumo_dormir(void){
	 NRF_POWER->SYSTEMOFF = POWER_SYSTEMOFF_SYSTEMOFF_Enter;
   while(1){
		 __WFE();
	 }
 }
