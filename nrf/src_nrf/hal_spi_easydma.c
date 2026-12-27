/* *****************************************************************************
 * Fecha: 24/11/2026
 * hal_spi_easydma.h
 */
 
 #include <stdint.h>
 #include "stdbool.h"
 #include <nrf.h>
 #include "hal_spi_easydma.h"
 
 #define FRECUENCIA 0x40000000u
 #define PIN_MINIMO 0u
 #define PIN_MAXIMO 31u
 #define PUERTO_MAX 1u
 #define NUM_SPIM   3u
 #define NO_CALLBACK 0u
 #define NO_SPI 0u
 
 #define SPIM_CONECTADO 7u
 #define SPIM_DESCONECTADO 0u
 #define TDX_INICIAL 0u
 #define EVENTO_NO_GENERADO 0u
 #define LIMPIAR_EVENTOS 0xFFFFFFFFu
 #define CONFIGURACION_BASICA 0u
 #define NO_PUNTERO_RAM 0u
 #define NO_DATOS_TRANSFERIR 0u
 
 #define EMPEZAR_TRANSMISION 1u
 
 
 static void (*hal_spi_easydma_callback)(void) = 0;
 static bool spi_inicializado = false;
 static volatile bool spi_ocupado = false;
 
// INTERRUPCIONES ------------------------------------------------------------------
 void SPIM3_IRQHandler(void){
    if (NRF_SPIM3->EVENTS_END != 0u) {
        NRF_SPIM3->EVENTS_END = 0u;
        spi_ocupado = false;
        if (hal_spi_easydma_callback != 0) {
            hal_spi_easydma_callback(); 
        }
    }
}

// AUXILIARES ------------------------------------------------------------------------

static bool comprobar_parametros_spi(hal_spi_easydma_t *spi, 
	                                   void(*callback)(void)){
	if((callback == NO_CALLBACK) || (spi == NO_SPI)){
		return false;
	}
	if(spi->frecuencia_hz != FRECUENCIA){
		return false;
	}
	if(spi->mosi_pin > PIN_MAXIMO){
	  return false;
	}
	if((spi->mosi_puerto > PUERTO_MAX) || (spi->sck_puerto > PUERTO_MAX)){
	  return false;
	}
	if(spi->sck_pin > PIN_MAXIMO){
		return false;
	}
	if(spi->numero_spim != NUM_SPIM){
	 return false;
	}
	if ((spi->mosi_puerto == spi->sck_puerto) && (spi->mosi_pin == spi->sck_pin)) {
    return false;
  }
  return true;
}


static void inicializar_SPIM3(hal_spi_easydma_t *spi){
	NRF_SPIM3->PSEL.SCK =((uint32_t)spi->sck_pin << SPIM_PSEL_SCK_PIN_Pos) | 
	                     ((uint32_t)spi->sck_puerto << SPIM_PSEL_SCK_PORT_Pos) |
	                     (SPIM_PSEL_SCK_CONNECT_Connected << SPIM_PSEL_SCK_CONNECT_Pos);
	NRF_SPIM3->PSEL.MOSI = ((uint32_t)spi->mosi_pin << SPIM_PSEL_MOSI_PIN_Pos) |
	                       ((uint32_t)spi->mosi_puerto << SPIM_PSEL_MOSI_PORT_Pos ) |
	                       (SPIM_PSEL_MOSI_CONNECT_Connected << SPIM_PSEL_MOSI_CONNECT_Pos);
	NRF_SPIM3->PSEL.MISO =(SPIM_PSEL_MISO_CONNECT_Disconnected << SPIM_PSEL_MISO_CONNECT_Pos);
	NRF_SPIM3->PSEL.CSN =(SPIM_PSEL_CSN_CONNECT_Disconnected << SPIM_PSEL_CSN_CONNECT_Pos);
	
	NRF_SPIM3->FREQUENCY = FRECUENCIA;
	NRF_SPIM3->TXD.PTR = TDX_INICIAL;
	NRF_SPIM3->TXD.MAXCNT = TDX_INICIAL;
	
	NRF_SPIM3->CONFIG = CONFIGURACION_BASICA;
	NRF_SPIM3->EVENTS_END = EVENTO_NO_GENERADO;
	NRF_SPIM3->INTENCLR = LIMPIAR_EVENTOS;
	NRF_SPIM3->INTENSET = SPIM_INTENSET_END_Msk;
	
	NVIC_ClearPendingIRQ(SPIM3_IRQn);
  NVIC_EnableIRQ(SPIM3_IRQn);
}

static bool puedo_transferir(const uint8_t *buffer_ram, uint16_t bytes){
	return((spi_inicializado) && (buffer_ram != NO_PUNTERO_RAM) && 
		     (bytes != NO_DATOS_TRANSFERIR) && (! spi_ocupado));
}

// SPI ---------------------------------------------------------------------------------
 
 bool hal_spi_easydma_iniciar(hal_spi_easydma_t *spi, 
	                            void(*callback)(void)){
  if(! comprobar_parametros_spi(spi, callback)){
		return false;
	}
  NRF_SPIM3->ENABLE = SPIM_DESCONECTADO;	
	inicializar_SPIM3(spi);
	hal_spi_easydma_callback = callback;
	NRF_SPIM3->ENABLE = SPIM_CONECTADO;
	spi_ocupado = false;
	spi_inicializado = true;
  return true;	
}


bool hal_spi_easydma_ocupado(void){
	return spi_ocupado;
}
 

bool hal_spi_easydma_transferir(const uint8_t *buffer_ram, uint16_t bytes){
	if(! puedo_transferir(buffer_ram, bytes)){
		return false;
	}
	NRF_SPIM3->EVENTS_END = EVENTO_NO_GENERADO;
	spi_ocupado = true;
	NRF_SPIM3->TXD.PTR = (uint32_t)(uintptr_t)buffer_ram;
	NRF_SPIM3->TXD.MAXCNT = (uint32_t)bytes;
	NRF_SPIM3->TASKS_START = EMPEZAR_TRANSMISION;
	return true;
}

