/* *****************************************************************************
 * Fecha: 24/11/2026
 * bit-ganging_nrf.c
 * El nrf va a 64MHz, lo que quiere decir que 1 ciclo acaban siendo 15,62ns.
 * Esto nos influye para saber la cantidad de nops que debemos poner en cada caso.
 */


#include <nrf.h>
#include <stdint.h>
#include "hal_bit_banging.h"

#define PINES_PUERTO 32u
#define TOTAL_PINES (PINES_PUERTO + 16u)

#define NO_PUNTERO_RAM 0u
#define NO_DATOS_TRANSFERIR 0u

#define BITS_EN_BYTE 8u
#define MASCARA_BIT 1u
#define ES_BIT_UNO 1u
#define INDICE_BYTE 7u

static uint32_t mascara_pin = 0u;
static bool pin_iniciado = false;
static NRF_GPIO_Type *gpio = 0;


// MACROS -----------------------------------------------------------------------

// Marco que envía 1.
// Bit 1: ~640ns (41 nops) en alto, ~375ns (24 nops) en bajo
#define SEND_ONE()                                                          \
   gpio->OUTSET = mascara_pin;                                            \
	 __ASM volatile(                                                          \
		 " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t"                                                             \
	 );								                                                        \
	 gpio->OUTCLR = mascara_pin;								                            \
	 __ASM volatile (                                                         \
		 " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
	 );								                                                        


// Macro que envía 0.
// Bit 0: ~220ns (14 nops) en alto, ~625 (40 nops) en bajo 
#define SEND_CERO()                                                         \
	gpio->OUTSET = mascara_pin;						                                  \
	__ASM volatile(                                                           \
		 " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"                     \
	);	                                                                      \
	gpio->OUTCLR = mascara_pin;								                    \
	__ASM volatile(                                                           \
		" NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"      \
    " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"      \
    " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"      \
    " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"      \
    " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"      \
	);								                                                        

	
	// AUXILIARES --------------------------------------------------------------------
	static bool pin_valido(uint32_t pin){
	  return (pin < TOTAL_PINES);
	}
	
	static void configurar_gpio(uint32_t puerto, uint32_t pin_puerto){
	 gpio = (puerto == 0u) ? NRF_P0 : NRF_P1;
   gpio->PIN_CNF[pin_puerto] =
        (GPIO_PIN_CNF_DIR_Output      << GPIO_PIN_CNF_DIR_Pos)   |
        (GPIO_PIN_CNF_INPUT_Disconnect  << GPIO_PIN_CNF_INPUT_Pos) |
        (GPIO_PIN_CNF_PULL_Disabled    << GPIO_PIN_CNF_PULL_Pos)  |
        (GPIO_PIN_CNF_DRIVE_S0S1     << GPIO_PIN_CNF_DRIVE_Pos) |
        (GPIO_PIN_CNF_SENSE_Disabled << GPIO_PIN_CNF_SENSE_Pos);
		
		mascara_pin = (1u << pin_puerto);
		gpio->OUTCLR = mascara_pin;
 }

 static bool puedo_transmitir(const uint8_t *buffer, uint16_t bytes){
	 return ((pin_iniciado) && (buffer != NO_PUNTERO_RAM) &&
		       (bytes != NO_DATOS_TRANSFERIR));
 }
 
 // Enviamos todos los bits de un byte, uno a uno.
 static void enviar_byte(uint8_t byte){
	 for(uint8_t j = 0; j < BITS_EN_BYTE; j++){
		 uint8_t bit = (byte >> (INDICE_BYTE - j)) & MASCARA_BIT; // Avanza en el propio bite, va seleccionando cada bit del byte
		 if(bit == ES_BIT_UNO){
			 SEND_ONE();
		 }else{
			 SEND_CERO();
		 }
	 }
 } 
	
	// HAL ----------------------------------------------------------------------------
	
  bool hal_bit_banging_iniciar(HAL_GPIO_PIN_T pin){
		uint32_t puerto = (pin >= PINES_PUERTO) ? 1u : 0u;
		uint32_t pin_puerto = pin & 0x1Fu;
		if(! pin_valido(pin)){
			return false;
		}
		configurar_gpio(puerto, pin_puerto);
		pin_iniciado = true;
		return true;
	}

	
	bool hal_bit_banging_transferir(const uint8_t *buffer, uint16_t bytes){
	  if(! puedo_transmitir(buffer, bytes)){
			return false;
		}
		for(uint16_t i = 0; i < bytes; i++){
			enviar_byte(buffer[i]);
		}
	  return true;
	}
