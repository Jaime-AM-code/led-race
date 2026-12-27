/* *****************************************************************************
 * Fecha: 24/11/2026
 * bit-ganging_lpc.c
 * El lpc va a 60MHz, lo que quiere decir que 1 ciclo acaban siendo 16,66ns.
 * Esto nos influye para saber la cantidad de nops que debemos poner en cada caso.
 */
 
 #include <LPC210x.H> 
 #include <stdint.h>
 #include "hal_bit_banging.h"

#define PINES_PUERTO 32u
#define PINES_PINESEL 16u
#define BITS_POR_PINSEL 2u
#define MASCARA_PINSEL 3u
#define FUNCION_GPIO 0u

#define NO_PUNTERO_RAM 0u
#define NO_DATOS_TRANSFERIR 0u

#define BITS_EN_BYTE 8u
#define MASCARA_BIT 1u
#define ES_BIT_UNO 1u
#define INDICE_BYTE 7u

 static uint32_t mascara_pin = 0;
 static bool pin_iniciado = false;

// MACROS ------------------------------------------------------------------------------------

// Marco que envía 1.
// Bit 1: ~640ns (38 nops) en alto, ~375ns (23 nops) en bajo
#define SEND_ONE()                                                          \
   IOSET = mascara_pin;                                                     \
	 __asm volatile(                                                          \
		 " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"                     \
	 );                                                                       \
   IOCLR = mascara_pin;								                                      \
	 __asm volatile (                                                         \
		 " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"             \
	 );



// Macro que envía 0.
// Bit 0: ~220ns (14 nops) en alto, ~625 (38 nops) en bajo 
#define SEND_CERO()                                                         \
	IOSET = mascara_pin;						                                  \
	__asm volatile(                                                           \
		 " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"     \
     " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"                     \
	);	                                                                      \
	IOCLR = mascara_pin;								                    \
	__asm volatile(                                                           \
		" NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"      \
    " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"      \
    " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"      \
    " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"      \
    " NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t NOP\n\t"      \
	);	 
	 

// AUXILIARES --------------------------------------------------------------------------

static bool pin_valido(uint32_t pin){
  return(pin < PINES_PUERTO);
}
	
static void configurar_gpio(uint32_t pin){
	if(pin < PINES_PINESEL){
		uint32_t desplazamiento = pin * BITS_POR_PINSEL;
		PINSEL0 &= ~(MASCARA_PINSEL << desplazamiento);
		PINSEL0 |= (FUNCION_GPIO << desplazamiento);
	}else{
		uint32_t desplazamiento = (pin - PINES_PINESEL) * BITS_POR_PINSEL;
		PINSEL1 &= ~(MASCARA_PINSEL << desplazamiento);
		PINSEL1 |= (FUNCION_GPIO << desplazamiento);
	}
}

static bool puedo_transmitir(const uint8_t *buffer, uint16_t bytes){
	 return ((pin_iniciado) && (buffer != NO_PUNTERO_RAM) &&
		       (bytes != NO_DATOS_TRANSFERIR));
 }

static void enviar_byte(uint8_t byte){
	 for(uint8_t j = 0; j < BITS_EN_BYTE; j++){
		 uint8_t bit = (byte >> (INDICE_BYTE - j)) & MASCARA_BIT;
		 if(bit == ES_BIT_UNO){
			 SEND_ONE();
		 }else{
			 SEND_CERO();
		 }
	 }
 } 

// HAL ----------------------------------------------------------------------------------	
	 
	bool hal_bit_banging_iniciar(HAL_GPIO_PIN_T pin){
		if(! pin_valido(pin)){
			return false;
		}
		configurar_gpio(pin);
		mascara_pin = (1u << pin);
		IODIR |= mascara_pin;
		IOCLR = mascara_pin;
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
