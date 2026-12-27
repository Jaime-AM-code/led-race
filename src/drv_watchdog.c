/* *****************************************************************************
 * Fecha: 14/11/2026
 * Capa driver
 * drv_watchdog.c
 * wd = watch dog
 */
 
 #include <stdint.h>
 #include "drv_watchdog.h"
 #include "hal_watchdog.h"
 #include "drv_concurrencia.h"
 
 void drv_wd_iniciar(uint32_t mili_seg){
	 drv_concurrencia_entrar();
	 hal_wd_iniciar(mili_seg);
	 drv_concurrencia_salir();
 }
 
 void drv_wd_alimentar(void){
	 drv_concurrencia_entrar();
	 hal_wd_alimentar();
	 drv_concurrencia_salir();
 }
 
 bool drv_wd_ultimo_reset(void){
	 return hal_wd_ultimo_reset();
 }
 
 void drv_wd_poner_en_espera(void){
	 drv_concurrencia_entrar();
	 hal_wd_poner_en_espera();
	 drv_concurrencia_salir();
}
