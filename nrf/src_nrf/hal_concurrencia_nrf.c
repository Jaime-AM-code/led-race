/* *****************************************************************************
 * Fecha: 14/10/2026
 * hal_concurrencia_nrf.c
 */
 
 #include <stdint.h>
 #include "hal_concurrencia.h"
 #include <nrf.h>
 
 #define NO_SC_ANTERIOR 0
 #define NO_SC_RESTANTE 0
 
 static uint32_t estado_previo = 0;
 static uint32_t nesting = 0;
 
 void hal_concurrencia_entrar(void){
	 uint32_t estado = __get_PRIMASK();
	 __disable_irq();
	 if(nesting == NO_SC_ANTERIOR){
	    estado_previo = estado;
	 }
	 nesting += 1;
 }
 
 
 void hal_concurrencia_salir(void){
	 if(nesting > NO_SC_RESTANTE){
		  nesting -= 1;
	    if(nesting == NO_SC_RESTANTE){
		    __set_PRIMASK(estado_previo);
	    }
	 }
}
