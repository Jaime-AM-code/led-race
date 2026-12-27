/* *****************************************************************************
 * Fecha: 14/10/2026
 * hal_watchdog_lpc.c
 */
 
 #include <LPC210x.H> 
 #include <stdint.h>
 #include <stdbool.h>
 #include "hal_watchdog.h"
 
 #define PREESCALADO 4u
 #define PCLK_MHz 15u
 #define KILO_Hz 1000u
 #define HABILITAR_CONFIGURAR_REINICIO 0x03
 #define ALIMENTAR_WD1 0xAA
 #define ALIMENTAR_WD2 0x55
 
 #define WDTOF_MSK (1u << 2)
 #define MAYOR_TICKS_EN_ESPERA 2u
 
 static uint32_t ticks_normal = 0;
 static uint32_t ticks_espera = 0;
 static bool esperando = false;
 
 void hal_wd_iniciar(uint32_t mili_seg){
	 if(mili_seg == 0){
		 mili_seg = 1;
	 }
	 ticks_normal = mili_seg* ((PCLK_MHz * KILO_Hz) / PREESCALADO); 
	 ticks_espera = ticks_normal * MAYOR_TICKS_EN_ESPERA;
	 esperando = false;
	 WDTC = ticks_normal;
   WDMOD = HABILITAR_CONFIGURAR_REINICIO; 
   hal_wd_alimentar();
 }
 
 
 void hal_wd_alimentar(void){
   if(esperando){
		 WDTC = ticks_normal;
	   esperando = false;
	 }	 
	 WDFEED = ALIMENTAR_WD1; 
   WDFEED = ALIMENTAR_WD2;
}
 
bool hal_wd_ultimo_reset(void){
	bool hay_reset = (WDMOD & WDTOF_MSK) != 0;
	if(hay_reset){
		WDMOD &= ~WDTOF_MSK;
	}
	return hay_reset;
}


void hal_wd_poner_en_espera(void){
	if(! esperando){
		WDTC = ticks_espera;
		esperando = true;
		WDFEED = ALIMENTAR_WD1; 
    WDFEED = ALIMENTAR_WD2;
	}
}
