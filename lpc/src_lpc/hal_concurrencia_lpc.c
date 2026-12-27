/* *****************************************************************************
 * Fecha: 14/10/2026
 * hal_concurrencia_lpc.c
 */
 
 
 #include <stdint.h>
 #include <LPC210x.H> 
 #include "hal_concurrencia.h"
 
 #define NO_SC_ANTERIOR 0
 #define NO_SC_RESTANTE 0
 #define IRQ_HABILITADAS 0
 
 static uint32_t estado_previo = 0;
 static uint32_t nesting = 0;
 
  void hal_concurrencia_entrar(void){
	 uint32_t estado = __disable_irq();
	 if(nesting == NO_SC_ANTERIOR){
	    estado_previo = estado;
	 }
	 nesting += 1;
 }
	
 
 void hal_concurrencia_salir(void){
	 if(nesting > NO_SC_RESTANTE){
		  nesting -= 1;
	    if((nesting == NO_SC_RESTANTE) && 
				 (estado_previo == IRQ_HABILITADAS)){
		    __enable_irq();
	    }
	 }
}
