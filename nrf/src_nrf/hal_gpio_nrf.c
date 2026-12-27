/* *****************************************************************************
 * Implementación de hal_gpio.h en nrf
 * Jaime Aranada Y Adrián Almerge
 * Dirección de un pin: 0 --> entrada, 1 --> salida
 */
 
 #include <nrf.h>
 #include "hal_gpio.h"
 
 void hal_gpio_iniciar(void){
    NRF_GPIO->DIR = 0x0;
 }
 
 void hal_gpio_sentido(HAL_GPIO_PIN_T gpio, hal_gpio_pin_dir_t direccion){
	 if (direccion == HAL_GPIO_PIN_DIR_INPUT){
			NRF_GPIO->PIN_CNF[gpio] = (GPIO_PIN_CNF_DIR_Input << GPIO_PIN_CNF_DIR_Pos) |
                                (GPIO_PIN_CNF_DRIVE_S0S1 << GPIO_PIN_CNF_DRIVE_Pos) |
                                (GPIO_PIN_CNF_INPUT_Connect << GPIO_PIN_CNF_INPUT_Pos) |
                                (GPIO_PIN_CNF_PULL_Disabled << GPIO_PIN_CNF_PULL_Pos) |
                                (GPIO_PIN_CNF_SENSE_Disabled << GPIO_PIN_CNF_SENSE_Pos);
	}
	else if (direccion == HAL_GPIO_PIN_DIR_OUTPUT){
			NRF_GPIO->PIN_CNF[gpio] = (GPIO_PIN_CNF_DIR_Output << GPIO_PIN_CNF_DIR_Pos) |
                                (GPIO_PIN_CNF_DRIVE_S0S1 << GPIO_PIN_CNF_DRIVE_Pos) |
                                (GPIO_PIN_CNF_INPUT_Connect << GPIO_PIN_CNF_INPUT_Pos) |
                                (GPIO_PIN_CNF_PULL_Disabled << GPIO_PIN_CNF_PULL_Pos) |
                                (GPIO_PIN_CNF_SENSE_Disabled << GPIO_PIN_CNF_SENSE_Pos);
	}	
 }

uint32_t hal_gpio_leer(HAL_GPIO_PIN_T gpio){
  uint32_t masc = (1UL << gpio);
	return ((NRF_GPIO->IN & masc)!=0);
}


void hal_gpio_escribir(HAL_GPIO_PIN_T gpio, uint32_t valor){
  uint32_t masc = (1UL << gpio);
	
	if ((valor & 0x01) == 0){
		NRF_GPIO->OUTCLR = masc;
	}		
	else{
		NRF_GPIO->OUTSET = masc;
	}
}
