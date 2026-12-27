/* *****************************************************************************
 * 27/10/2026
 * Capa driver
 * drv_monitor.c
 * Debemos trabajar sobre los gpios relativos a los monitores
*/

#include "hal_gpio.h"
#include <stdint.h>
#include "board.h"
#include "drv_monitor.h"


#if MONITOR_NUMBER > 0
    static const HAL_GPIO_PIN_T lista_monitores[MONITOR_NUMBER] = MONITOR_LIST;
#endif

/* Helpers ------------------------------------------------------------------ */
 static inline int monitor_id_valido(Monitor_id_t id) { 
	                                                  
#if MONITOR_NUMBER > 0
    return (id >= 1 && id <= (Monitor_id_t)MONITOR_NUMBER);
#else
    (void)id;
    return 0;
#endif
}
 
 /* Monitores ---------------------------------------------------------------------- */

 unsigned int drv_monitor_iniciar(void){ 
   #if MONITOR_NUMBER > 0
	    for(uint32_t i = 0; i < MONITOR_NUMBER; i++){
			   hal_gpio_sentido(lista_monitores[i], HAL_GPIO_PIN_DIR_OUTPUT);
				 hal_gpio_escribir(lista_monitores[i], 0);
			}
	 #endif
	 return (unsigned int)MONITOR_NUMBER;
 }
 
 
 void drv_monitor_marcar(Monitor_id_t id){
   #if MONITOR_NUMBER > 0
    if (!monitor_id_valido(id)) return;
    hal_gpio_escribir(lista_monitores[id - 1], 1);
   #else
     (void)id; 
   #endif
 
 }
 
 void drv_monitor_desmarcar(Monitor_id_t id){
    #if MONITOR_NUMBER > 0
    if (!monitor_id_valido(id)) return;
    hal_gpio_escribir(lista_monitores[id - 1], 0);
   #else
     (void)id; 
   #endif
}
