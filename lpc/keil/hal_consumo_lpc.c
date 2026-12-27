/* *****************************************************************************
 * 27/10/2026
 * Capa driver
 * hal_consumo_lpc.c
 */
 
 #include <LPC210x.H>
 #include "hal_consumo.h"
 
 void hal_consumo_iniciar(void){
 
 }
 
 /**
 * Entramos en modo idle
 */
 void hal_consumo_esperar(void){
   PCON |= 0X01;
 }
 
 /**
 * Entramos en modo power-down
 */
 void hal_consumo_dormir(void){
	 EXTWAKE |= 0X07; 
   PCON |= 0x02; // Power-down
 }
