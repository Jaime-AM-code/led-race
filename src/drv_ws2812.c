/* *****************************************************************************
 * Fecha: 24/11/2026
 * Capa driver
 * drv_ws2812.c
 */
 
 
#include <stdint.h>
#include <stdbool.h>
#include "drv_ws2812.h"
#include "board.h"
#include "rgb_pixel.h"
#include "drv_concurrencia.h"


#define NUM_COLORES 3u
#define BYTES_SPI_POR_COLOR 4u
#define BYTES_POR_LED (BYTES_SPI_POR_COLOR * NUM_COLORES)

#define MASCARA_BIT_IZQ 0x80u // Nos permite solo evaluar el bit izquierdo (1000 0000)

#define BIT_1_IZQUIERDA 0xE0u // (1110 0000)
#define BIT_0_IZQUIERDA 0x80u // (1000 0000)
#define BIT_1_DERECHA 0x0Eu 
#define BIT_0_DERECHA 0x08u 


#define PRIMER_COLOR_INICIO 0u 
#define SEGUNDO_COLOR_INICIO 4u
#define TERCER_COLOR_INICIO (SEGUNDO_COLOR_INICIO * 2u) 

#define SIGUIENTE_COLOR 1u 


#ifdef WS2812_SPI_DMA
 #include "hal_spi_easydma.h"
 
 static hal_spi_easydma_t spi = {0};
 static uint8_t buffer_transferencia[BYTES_POR_LED * NUM_LEDS_TIRA];
 
 
 
 // AUXILIARES ------------------------------------------------------------------------------------------
 
 static void callback_terminar_transmision(void){
	 
 }
 
 static void configurar_spi(void){
	 spi.frecuencia_hz = BOARD_SPI_DMA_FRECUENCIA;
	 spi.mosi_pin = BOARD_SPI_DMA_PIN_MOSI;
	 spi.mosi_puerto = BOARD_SPI_DMA_PUERTO_MOSI;
	 spi.numero_spim = BOARD_SPI_DMA_NUM_SPI;
	 spi.sck_pin = BOARD_SPI_DMA_PIN_SCK;
	 spi.sck_puerto = BOARD_SPI_DMA_PUERTO_SCK;
 }
 
 
 
/* Los bits de izq y der, se refieren a los bits
 * del led. Son los dos bits de led que vamos a mandar. Que
 * ya sabemos que equivalen, cada uno, a 4 bits del SPI.
 */
 static void codificar_byte(uint8_t subcolor, uint8_t *buffer_spi_a_led){
	 uint8_t bit_izq_spi = 0;  // Realmente son de 4bits cada uno, pero no existe ese tipo de int.
	 uint8_t bit_der_spi = 0;
	 for(uint8_t byte_spi = 0; byte_spi < BYTES_SPI_POR_COLOR; byte_spi++){
     if((subcolor & MASCARA_BIT_IZQ) != 0){
			 bit_izq_spi = BIT_1_IZQUIERDA;
		 }else{
			 bit_izq_spi = BIT_0_IZQUIERDA;
		 }
     subcolor = subcolor << 1u;
		 
		 if((subcolor & MASCARA_BIT_IZQ) != 0){
			 bit_der_spi = BIT_1_DERECHA;
		 }else{
		   bit_der_spi = BIT_0_DERECHA;
		 }
		 subcolor = subcolor << 1u;
		 buffer_spi_a_led[byte_spi] = bit_izq_spi | bit_der_spi;  
	 }
 }
 
 static void codificar_led(rgb_pixel_t pixel, uint8_t *buffer_spi_a_led){
	 codificar_byte(pixel.g, &buffer_spi_a_led[PRIMER_COLOR_INICIO]);
	 codificar_byte(pixel.r, &buffer_spi_a_led[SEGUNDO_COLOR_INICIO]);
	 codificar_byte(pixel.b, &buffer_spi_a_led[TERCER_COLOR_INICIO]);
 }
 
 static bool puedo_transferir(const rgb_pixel_t *leds, NUMERO_LEDS_TIRA_t num_leds){
	 return ((num_leds != 0) && (leds != 0) && (num_leds <= NUM_LEDS_TIRA) && 
		        (! hal_spi_easydma_ocupado()));
 }

 // DRV ---------------------------------------------------------------------------------
 
 bool drv_ws2812_ocupado(void){
	 return hal_spi_easydma_ocupado();
 }
 
 bool drv_ws2812_iniciar(void){
	 configurar_spi();
	 return hal_spi_easydma_iniciar(&spi, callback_terminar_transmision);
 }
 
 bool drv_ws2812_transferir(const rgb_pixel_t *leds, NUMERO_LEDS_TIRA_t num_leds){
	 uint16_t total_bytes_mandados = 0;
	 uint16_t inicio_buffer_led = 0;
	 
	 if(! puedo_transferir(leds, num_leds)){
		 return false;
	 }
	 
	 for(uint16_t led_actual = 0; led_actual < num_leds; led_actual++){
		 inicio_buffer_led = BYTES_POR_LED * led_actual;
		 codificar_led(leds[led_actual], &buffer_transferencia[inicio_buffer_led]);
	 }
	 total_bytes_mandados = num_leds * BYTES_POR_LED;
	 
	 return hal_spi_easydma_transferir(buffer_transferencia, total_bytes_mandados);
 }
 
#else
 #include "hal_bit_banging.h"
 
  static uint8_t buffer_transferencia[NUM_COLORES * NUM_LEDS_TIRA];
 
 // AUXILIARES ---------------------------------------------------------
 static bool puedo_transferir(const rgb_pixel_t *leds, NUMERO_LEDS_TIRA_t num_leds){
	 return ((num_leds != 0) && (leds != 0) && (num_leds <= NUM_LEDS_TIRA));
 }
 
 // DRV-----------------------------------------------------------------
 
 bool drv_ws2812_ocupado(void){
	 return false;
 }
 
 bool drv_ws2812_iniciar(void){
	 return hal_bit_banging_iniciar(BOARD_WS2812_BIT_BANGING);
 }
 
 bool drv_ws2812_transferir(const rgb_pixel_t *leds, NUMERO_LEDS_TIRA_t num_leds){
	 uint16_t inicio_led = 0;
	 uint16_t total_bytes_mandados = 0;
	 bool transferencia_realizada = false;
	 
	 if(! puedo_transferir(leds, num_leds)){
		 return false;
	 }
	 
	 for(uint16_t led_actual = 0; led_actual < num_leds; led_actual++){
		 inicio_led = led_actual * NUM_COLORES;
		 buffer_transferencia[inicio_led] = leds[led_actual].g;
		 buffer_transferencia[inicio_led + SIGUIENTE_COLOR] = leds[led_actual].r;
		 buffer_transferencia[inicio_led + (2u * SIGUIENTE_COLOR)] = leds[led_actual].b;
	 }
	 total_bytes_mandados = num_leds * NUM_COLORES;
	 
	 drv_concurrencia_entrar();
	 transferencia_realizada = hal_bit_banging_transferir(buffer_transferencia, total_bytes_mandados);
	 drv_concurrencia_salir();
	 
	 return transferencia_realizada;
 }

#endif
