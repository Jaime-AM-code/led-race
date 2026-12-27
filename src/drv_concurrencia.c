/* *****************************************************************************
 * Fecha: 14/10/2026
 * Capa driver
 * drv_concurrencia.c
 */
 
 #include <stdint.h>
 #include "drv_concurrencia.h"
 #include "hal_concurrencia.h"
 
 void drv_concurrencia_entrar(void){
	 hal_concurrencia_entrar();
 }
 
 void drv_concurrencia_salir(void){
	 hal_concurrencia_salir();
}
