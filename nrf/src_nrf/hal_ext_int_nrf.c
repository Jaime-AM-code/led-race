/* *****************************************************************************
 * Fecha: 14/10/2026
 * hal de interrupciones externas del nrf 
 * Debemos trabajar sobre los botones de la placa
 * hal_ext_int_nrf.c
 */
 
 #include <nrf.h>
 #include "hal_ext_int.h"
 
 #define CANALES_GPIOTE 8
 #define PINES_PUERTO 32
 
  #define BOTON_NO_PULSADO 1
 
 static void (*f_cb)(uint32_t) = 0;
 static uint32_t pines_canal[CANALES_GPIOTE]; 
 static uint32_t canales_usados = 0; 
 
 // Interrupciones -------------------------------------
 
 void GPIOTE_IRQHandler(void){
	 volatile uint32_t dummy;
	 for(uint8_t i = 0; i < canales_usados; i++){
		 if((NRF_GPIOTE->EVENTS_IN[i] != 0) && 
			  ((NRF_GPIOTE->INTENSET & (1u << i)) != 0)){
					
					NRF_GPIOTE->EVENTS_IN[i] = 0;
					dummy = NRF_GPIOTE->EVENTS_IN[i];
					(void)dummy;
					if(f_cb != 0){
						f_cb(pines_canal[i]);
					}
		 }
	 }
 }
 
 // AUXILIARES -----------------------------------------
 
 /**
 * Busca y devuelve un canal determinado
 */
 static uint32_t buscar_canal(HAL_GPIO_PIN_T pin){
	 for(uint8_t i = 0; i < canales_usados; i++){
		 if(pines_canal[i] == pin){
			 return i;
		 }
	 }
	 return CANALES_GPIOTE;
 }
 
 static bool canal_valido(HAL_GPIO_PIN_T pin){
	 return ((buscar_canal(pin) == CANALES_GPIOTE) && (canales_usados < CANALES_GPIOTE));
 }
 
 static void configurar_gpio(uint32_t puerto, uint32_t pin_puerto){
	 NRF_GPIO_Type *gpio = (puerto == 0u) ? NRF_P0 : NRF_P1;
   gpio->PIN_CNF[pin_puerto] =
        (GPIO_PIN_CNF_DIR_Input      << GPIO_PIN_CNF_DIR_Pos)   |
        (GPIO_PIN_CNF_INPUT_Connect  << GPIO_PIN_CNF_INPUT_Pos) |
        (GPIO_PIN_CNF_PULL_Pullup    << GPIO_PIN_CNF_PULL_Pos)  |
        (GPIO_PIN_CNF_DRIVE_S0S1     << GPIO_PIN_CNF_DRIVE_Pos) |
        (GPIO_PIN_CNF_SENSE_Disabled << GPIO_PIN_CNF_SENSE_Pos);
 }
 
 static void configurar_gpiote(uint32_t canal, uint32_t puerto, 
	                             uint32_t pin_puerto){
	 NRF_GPIOTE->CONFIG[canal] =
       (GPIOTE_CONFIG_MODE_Event      << GPIOTE_CONFIG_MODE_Pos) |
       (pin_puerto                    << GPIOTE_CONFIG_PSEL_Pos) |
       (puerto                          << GPIOTE_CONFIG_PORT_Pos) |
       (GPIOTE_CONFIG_POLARITY_HiToLo << GPIOTE_CONFIG_POLARITY_Pos);
 }
															 
 static void habilitar_canal_gpiote(HAL_GPIO_PIN_T canal){
	 NRF_GPIOTE->EVENTS_IN[canal] = 0;
  (void)NRF_GPIOTE->EVENTS_IN[canal]; // Esto también es una dummy wait.
   NRF_GPIOTE->INTENSET = (1u << canal);
 }
 
 // HAL -------------------------------------------------
 
 
 // En este caso definimos en que puerto se trabajará
 void hal_ext_int_iniciar(HAL_GPIO_PIN_T pin, void(*cb_ext_int)(uint32_t)){
	 HAL_GPIO_PIN_T canal_actual = canales_usados;
	 uint32_t puerto = (pin >= PINES_PUERTO) ? 1u : 0u;
	 uint32_t pin_puerto = pin & 0x1Fu;
	 
	 if(! canal_valido(pin)){
		 return;
	 }
	 f_cb = cb_ext_int;
	 
	 configurar_gpio(puerto, pin_puerto);
	 configurar_gpiote(canal_actual, puerto, pin_puerto);
	 
	 pines_canal[canal_actual] = pin;
	 canales_usados ++;
	 
	 habilitar_canal_gpiote(canal_actual);
	 
	 NVIC_EnableIRQ(GPIOTE_IRQn);
 }
 
 
 
  void hal_ext_int_habilitar_int(HAL_GPIO_PIN_T pin){
		HAL_GPIO_PIN_T canal_buscado = buscar_canal(pin);
		if(canal_buscado == CANALES_GPIOTE){
			return;
		}
		habilitar_canal_gpiote(canal_buscado);
		
	}
	
	
	void hal_ext_int_deshabilitar_int(HAL_GPIO_PIN_T pin){
		HAL_GPIO_PIN_T canal_buscado = buscar_canal(pin);
		if(canal_buscado == CANALES_GPIOTE){
			return;
		}
		NRF_GPIOTE->INTENCLR = (1u << canal_buscado);
	}

	
	void hal_ext_int_habilitar_despertar(HAL_GPIO_PIN_T pin){
		uint32_t puerto = (pin >= PINES_PUERTO) ? 1u : 0u; 
	  uint32_t pin_puerto = pin & 0x1Fu;
		NRF_GPIO_Type *gpio = (puerto == 0u) ? NRF_P0 : NRF_P1;
		HAL_GPIO_PIN_T canal_buscado = buscar_canal(pin);
		
		if(canal_buscado == CANALES_GPIOTE){
			return;
		}
		gpio->PIN_CNF[pin_puerto] &= ~GPIO_PIN_CNF_SENSE_Msk;
		gpio->PIN_CNF[pin_puerto] |= (GPIO_PIN_CNF_SENSE_Low << GPIO_PIN_CNF_SENSE_Pos);
	}
	
	
	void hal_ext_int_deshabilitar_despertar(HAL_GPIO_PIN_T pin){
		uint32_t puerto = (pin >= PINES_PUERTO) ? 1u : 0u; 
	  uint32_t pin_puerto = pin & 0x1Fu;
		NRF_GPIO_Type *gpio = (puerto == 0u) ? NRF_P0 : NRF_P1;
		HAL_GPIO_PIN_T canal_buscado = buscar_canal(pin);
		
		if(canal_buscado == CANALES_GPIOTE){
			return;
		}
		gpio->PIN_CNF[pin_puerto] &= ~GPIO_PIN_CNF_SENSE_Msk;
		gpio->PIN_CNF[pin_puerto] |= (GPIO_PIN_CNF_SENSE_Disabled << GPIO_PIN_CNF_SENSE_Pos);
		
}
	

uint32_t hal_ext_int_leer(HAL_GPIO_PIN_T pin){
	uint32_t nivel = BOTON_NO_PULSADO;
	if(pin < PINES_PUERTO){
		uint32_t masc = (1u << pin);
		nivel = ((NRF_P0->IN & masc) != 0);
	}else if(pin < (2u * PINES_PUERTO)){
		uint32_t masc = (1u << (pin - PINES_PUERTO));
		nivel = ((NRF_P1->IN & masc) != 0);
	}
	return nivel;
}
