/* *****************************************************************************
 * Fecha: 14/10/2026
 * Servicio, capa run-time
 * svc_alarma.c
 */
 
 #include "svc_alarma.h"
 #include <stdint.h>
 #include "drv_tiempo.h"
 #include "svc_GE.h"
 #include "svc_Diagnostico.h"
 #include "svc_estadisticas.h"
 
 #define svc_ALARMAS_MAX 16u
 
 #define DESPLAZAMIENTO_PERIODICO 0x1F //31 bits
 #define DESPLAZAMIENTO_FLAGS 0x18 // 24 bits
 #define MASCARA_FLAGS 0x0000007F
 #define MASCARA_RETARDO 0x00FFFFFF
 
 #define RETARDO_ALARMA_MS 10u
 
typedef struct{
	bool activa;
	bool periodico;
	uint32_t retardo;
	uint32_t restante;
	EVENTO_T evento;
	uint32_t auxdata;
}ALARMA_T;

static ALARMA_T alarmas[svc_ALARMAS_MAX];
static void (*alarma_cb)(EVENTO_T, uint32_t) = 0;

static EVENTO_T ev_T_PERIODICO = ev_VOID;

// AUXILIARES ----------------------------------------------------------------------------------

/**
 * Operacion contraria a codificar. Desempaquetamos una variable recibida
 * (alarma_flags) en valores necesarios.
 */
static void decodificar(uint32_t alarma_flags, bool *periodico, uint32_t *retardo_ms, uint8_t *flags){
	*periodico = (bool)(alarma_flags >> DESPLAZAMIENTO_PERIODICO);
	*flags = (uint8_t)((alarma_flags >> DESPLAZAMIENTO_FLAGS) & MASCARA_FLAGS);
	*retardo_ms = alarma_flags & MASCARA_RETARDO;
}


/**
 * Si una alarma ya existe la reprogramamos
 * Si se reprograma (ya existia), devolvemos true, sino false
 */
static bool reprograma_alarmas(EVENTO_T ID_evento, bool periodico, uint32_t retardo_ms, uint32_t auxdata){
	for(uint8_t i = 0; i < svc_ALARMAS_MAX; i++){
		if((alarmas[i].evento == ID_evento) && (alarmas[i].activa)){
			alarmas[i].periodico = periodico;
			alarmas[i].retardo = retardo_ms;
			alarmas[i].restante = retardo_ms;
			alarmas[i].auxdata = auxdata;
			return true;
		}
	}
	return false;
}

/**
 * Cancelamos una alarma
 */
static void cancelar_alarma(EVENTO_T ID_evento){
	for(uint8_t i = 0; i < svc_ALARMAS_MAX; i++){
		if((alarmas[i].evento == ID_evento) && (alarmas[i].activa)){
			alarmas[i].activa = false;
			return;
		}
	}
}

/**
 * Creamos una alarma en la primera que este libre
 */
static void crear_alarma(EVENTO_T ID_evento, bool periodico, uint32_t retardo_ms, uint32_t auxdata){
	for(uint8_t i = 0; i < svc_ALARMAS_MAX; i++){
		if(!alarmas[i].activa){ 
			alarmas[i].activa = true;
			alarmas[i].evento = ID_evento;
			alarmas[i].periodico = periodico;
			alarmas[i].retardo = retardo_ms;
			alarmas[i].restante = retardo_ms;
			alarmas[i].auxdata = auxdata;
			return;
		}
	}
	svc_DIAGNOSTICO_error();
	while(1){}
}


/**
 * Modifica los valores de las alarmas y las lanza cuando terminan.
 * Es el callback de las alarmas.
 */
static void svc_alarma_actualizar(EVENTO_T evento, uint32_t aux){
	 (void) evento;
	 (void) aux;
	 
	 for(uint8_t i = 0; i < svc_ALARMAS_MAX; i++){
		 if(alarmas[i].activa){
			 if(alarmas[i].restante > RETARDO_ALARMA_MS){
				 alarmas[i].restante -= RETARDO_ALARMA_MS;
			 }else{
				 if(alarma_cb != 0){
					 alarma_cb(alarmas[i].evento, alarmas[i].auxdata);
				 }
				 if(alarmas[i].periodico){
					 alarmas[i].restante = alarmas[i].retardo; 
				 }else{
					 alarmas[i].activa = false;
				 }
			 }
		 }
	 }
}


void alarma_cb_timer(uint32_t evento, uint32_t auxiliar){
	if(alarma_cb != 0){
		 alarma_cb((EVENTO_T)evento, auxiliar);
	}
}

// Porpia de la alarma --------------------------------------------------------------------------------------

uint32_t svc_alarma_codificar(bool periodico, uint32_t retardo_ms, uint8_t flags){
	uint32_t bit_periodico = (periodico ? 1u : 0) << DESPLAZAMIENTO_PERIODICO;
	uint32_t bits_flags = ((uint32_t)(flags & MASCARA_FLAGS)) << DESPLAZAMIENTO_FLAGS;
	uint32_t bits_retardo = retardo_ms & MASCARA_RETARDO;
	
	return bit_periodico | bits_flags | bits_retardo;
}


void svc_alarma_iniciar(void (*cb_a_llamar)(EVENTO_T, uint32_t)){ 
	alarma_cb = cb_a_llamar;
	ev_T_PERIODICO = svc_GE_reservar_ID();
	svc_GE_suscribir(ev_T_PERIODICO, MAXIMA_PRIORIDAD, svc_alarma_actualizar);
	for(uint8_t i = 0; i < svc_ALARMAS_MAX; i++){
	   alarmas[i].activa = false;
	}
	drv_tiempo_periodico_ms(RETARDO_ALARMA_MS, alarma_cb_timer, ev_T_PERIODICO);
}


void svc_alarma_activar(uint32_t alarma_flags, EVENTO_T ID_evento, uint32_t auxdata){
	bool periodico;
	uint32_t retardo_ms;
	uint8_t flags;
	
	decodificar(alarma_flags, &periodico, &retardo_ms, &flags);
	(void)flags;
	
	if(retardo_ms == 0){
		cancelar_alarma(ID_evento);
	}else if(! reprograma_alarmas(ID_evento, periodico, retardo_ms, auxdata)){
		crear_alarma(ID_evento, periodico, retardo_ms, auxdata);
	}

  uint32_t activas = 0;
  for (uint8_t i = 0; i < svc_ALARMAS_MAX; i++) {
      if (alarmas[i].activa) {
         activas++;
      }
  }
  svc_estadisticas_alarmas(activas);	
}


 
