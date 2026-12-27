/* *****************************************************************************
 * Fecha: 01/12/2026
 * Capa Aplicación
 * leds_race.c
 */
 
 #include <stdint.h>
 #include "led_race.h"
 #include "svc_colores.h"
 #include "svc_GE.h"
 #include "drv_ws2812.h"
 #include "svc_alarma.h"
 
 #define BRILLO_INICIAL 60u
 #define JUGADORES_MAXIMOS 4u
 #define POSICION_INICIAL 0u
 #define LEDS_AVANZAR 1u 
 
 #define JUGADORES_MINIMOS_PARTIDA 2u
 #define SOLO_QUEDA_UN_JUGADOR 1u
 
 #define RETARDO_MS_PULSACION_LARGA 2000u // 2 seg
 #define RETARDO_MS_TEMPORIZADOR_JUEGO 5000u // 5 seg
 #define RETARDO_MS_RETARDO_PARA_INICIAR 1000u
 #define RETARDO_MS_PASAR_CUENTA_ATRAS 1000u  
 #define RETARDO_MS_HAY_GANADOR 3000u
 #define RETARDO_MS_MOVER_COCHES 60u
 #define RETARDO_MS_REINTENTAR_PINTAR 10u
 
 #define NO_RETARDO 0u
 #define NO_AUXDATA 0u
 
 static const rgb_pixel_t COLORES_JUGADORES[JUGADORES_MAXIMOS] = {
    {.r = 255u, .g = 0u,   .b = 0u},   
    {.r = 0u,   .g = 0u,   .b = 255u}, 
    {.r = 0u,   .g = 255u, .b = 0u},   
    {.r = 255u, .g = 255u, .b = 0u}  
 };
 
 typedef enum {
	e_inicio = 0,
	e_esperando_jugadores = 1,
	e_cuenta_atras = 2,
	e_carrera = 3,
	e_fin_partida = 4
}ESTADOS_JUEGO_t;
 
typedef enum{
	jugador_activo = 1,
	jugador_inactivo = 0
}ESTADO_JUGADOR_t;

typedef struct{
	ESTADO_JUGADOR_t estado_jugador;
	NUMERO_LEDS_TIRA_t posicion;
	uint8_t color_paleta;
}JUGADOR_t;

typedef struct{
	uint8_t posicion_paleta;
	rgb_pixel_t color;
}COLOR_JUEGO;
	

static EVENTO_T evento_boton = ev_VOID;
static EVENTO_T evento_pulsacion_larga[JUGADORES_MAXIMOS];
static EVENTO_T evento_transicion_juego = ev_VOID;
static EVENTO_T evento_mover_coches = ev_VOID;
static EVENTO_T evento_reintentar_pintar = ev_VOID;
	
static NUMERO_LEDS_TIRA_t numero_leds = 0;
static uint32_t numero_jugadores_posibles = 0; // Cada jugador es representado por un botón
static JUGADOR_t jugadores[JUGADORES_MAXIMOS];
static ESTADOS_JUEGO_t estado_global_juego = e_inicio;

 
//AUXILIARES-------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------
 static void programar_alarma(bool periodico, uint32_t retardo, uint8_t flags, 
	                          EVENTO_T ID_evento, uint32_t auxdata){
	 uint32_t alarma = svc_alarma_codificar(periodico, retardo, flags);
	 svc_alarma_activar(alarma, ID_evento, auxdata);
 }
														
 static uint8_t obtener_num_jugadores(uint8_t numero_botones_inicio){
	 if(numero_botones_inicio <= JUGADORES_MAXIMOS){
		 return numero_botones_inicio;
	 }else{
	   return JUGADORES_MAXIMOS;
	 }
 }
 
 static void iniciar_jugadores(uint8_t numero_jugadores_iniciar){
	 for(uint8_t i = 0; i < numero_jugadores_iniciar; i++){
		 uint8_t posicion_paleta = i + 1u;
		 svc_color_configurar(posicion_paleta, COLORES_JUGADORES[i]);
		 
		 jugadores[i].estado_jugador = jugador_inactivo;
     jugadores[i].posicion = POSICION_INICIAL; 
		 jugadores[i].color_paleta = posicion_paleta;
	 }
 }
 
 
 // Funciones de apoyo al autonmata ---------------------------
 
 static void pintar_tira_completa(uint8_t color_paleta){
	 if(svc_colores_ocupado()){
		 programar_alarma(NO_PERIODICO, RETARDO_MS_REINTENTAR_PINTAR, NO_FLAGS,
		                  evento_reintentar_pintar, color_paleta);
	 }else{
		 for(uint16_t i = 0; i < numero_leds; i++){
		 svc_color_pintar_led(i, color_paleta);
	   }
	   svc_color_actualizar_leds();
	 }
 }
 
static void pintar_jugador(uint32_t id_jugador, NUMERO_LEDS_TIRA_t posicion){
	if((id_jugador < numero_jugadores_posibles) && (posicion < numero_leds)){
		uint8_t color_pintar = jugadores[id_jugador].color_paleta;
		
		for(uint8_t i = 0; i < numero_jugadores_posibles; i++){
			if((i != id_jugador) && (jugadores[i].estado_jugador == jugador_activo) &&
			   (jugadores[i].posicion == posicion)){
			    	color_pintar = INDICE_COLOR_BLANCO;
			}
		}
		
		svc_color_pintar_led(posicion, color_pintar);
	}
}

static void pintar_todos_jugadores(void){
	svc_color_limpiar_tira();
	for(uint8_t i = 0; i < numero_jugadores_posibles; i++){
		if(jugadores[i].estado_jugador == jugador_activo){
			pintar_jugador(i, jugadores[i].posicion);
		}
	}
	svc_color_actualizar_leds();
}

 static void realizar_bienvenida(void){
	 svc_color_limpiar_tira();
	 svc_color_actualizar_leds();
 }

static void marcar_inicio_carrera(void){
	pintar_todos_jugadores();
	programar_alarma(PERIODICO, RETARDO_MS_MOVER_COCHES, NO_FLAGS, 
	                 evento_mover_coches, NO_AUXDATA);
}

static void celebrar_victoria(uint32_t id_jugador){
	pintar_tira_completa(jugadores[id_jugador].color_paleta);
}

static uint8_t contar_jugadores_activos(){
	uint8_t activos = 0;
   for(uint8_t i = 0; i < numero_jugadores_posibles; i++){
       if(jugadores[i].estado_jugador == jugador_activo){
           activos++;
       }
   }
   return activos;
}

static void ingresar_jugador(uint32_t id_jugador){
	for(uint32_t i = 0; i < numero_jugadores_posibles; i++){
		if((i == id_jugador) && (jugadores[i].estado_jugador == jugador_inactivo)){
			jugadores[i].estado_jugador = jugador_activo;
			pintar_jugador(id_jugador, jugadores[i].posicion);
			svc_color_actualizar_leds();
			if(contar_jugadores_activos() >= JUGADORES_MINIMOS_PARTIDA){
					programar_alarma(NO_PERIODICO, RETARDO_MS_TEMPORIZADOR_JUEGO, NO_FLAGS, 
				                   evento_transicion_juego, NO_AUXDATA);
			}
		}
	}
}

static void abandonar_jugador(uint32_t id_jugador){
	for(uint32_t i = 0; i < numero_jugadores_posibles; i++){
		if(i == id_jugador){
			jugadores[i].estado_jugador = jugador_inactivo;
			jugadores[i].posicion = POSICION_INICIAL;
		}
	}
	if(contar_jugadores_activos() == SOLO_QUEDA_UN_JUGADOR){
		uint32_t id_jugador_ganador = 0u;
		for(uint8_t j = 0; j < numero_jugadores_posibles; j++){
			if(jugadores[j].estado_jugador == jugador_activo){
			  id_jugador_ganador = j;
			}
		}
		programar_alarma(NO_PERIODICO, NO_RETARDO, NO_FLAGS, 
		                 evento_mover_coches, NO_AUXDATA);
		celebrar_victoria(id_jugador_ganador);
		estado_global_juego = e_fin_partida;
		programar_alarma(NO_PERIODICO, RETARDO_MS_HAY_GANADOR, NO_FLAGS, 
		                 evento_transicion_juego, id_jugador_ganador);
	}
}

static void avanzar_jugador(uint32_t id_jugador){
	jugadores[id_jugador].posicion = jugadores[id_jugador].posicion + LEDS_AVANZAR;
  if(jugadores[id_jugador].posicion >= numero_leds){
		programar_alarma(NO_PERIODICO, NO_RETARDO, NO_FLAGS, 
		                 evento_mover_coches, NO_AUXDATA);
		celebrar_victoria(id_jugador);
		estado_global_juego = e_fin_partida;
		programar_alarma(NO_PERIODICO, RETARDO_MS_HAY_GANADOR, NO_FLAGS, 
		                 evento_transicion_juego, id_jugador);
	}else{
		programar_alarma(NO_PERIODICO, RETARDO_MS_PULSACION_LARGA, NO_FLAGS, 
				             evento_pulsacion_larga[id_jugador], id_jugador);
	}	
}


//-------------------------------------------------------------

/*
* Auxiliar es: Botones = id_boton, pulasr_largo = id_jugador, otro = nada
*/
 static void actualizar_juego(EVENTO_T evento, uint32_t auxiliar){
	 if(evento == evento_reintentar_pintar){
		 pintar_tira_completa(auxiliar);
		 return;
	 }
	 
	 switch(estado_global_juego){
		 case e_inicio:
			 if(evento == evento_transicion_juego){
				 if(auxiliar == NO_AUXDATA){
				   pintar_tira_completa(INDICE_COLOR_BLANCO);
					 programar_alarma(NO_PERIODICO, RETARDO_MS_RETARDO_PARA_INICIAR, NO_FLAGS, 
					                  evento_transicion_juego, 1u);
				 }else{
					 realizar_bienvenida();
			     estado_global_juego = e_esperando_jugadores;
				 }
				 
			 }
			 break;
		 
		 case e_esperando_jugadores:
			 if((auxiliar < numero_jugadores_posibles) && 
				 (evento == evento_boton)){
				 programar_alarma(NO_PERIODICO, RETARDO_MS_PULSACION_LARGA, NO_FLAGS, 
				                  evento_pulsacion_larga[auxiliar], auxiliar);
			 }else if((auxiliar < numero_jugadores_posibles) && 
			          (evento == evento_pulsacion_larga[auxiliar])){
				 if(drv_botones_boton_pulsado(auxiliar)){
					 ingresar_jugador(auxiliar);
				 }
			 }else if(evento == evento_transicion_juego){
				 pintar_tira_completa(INDICE_COLOR_BLANCO);
				 programar_alarma(NO_PERIODICO, RETARDO_MS_PASAR_CUENTA_ATRAS, NO_FLAGS, 
				                  evento_transicion_juego, NO_AUXDATA);
				 estado_global_juego = e_cuenta_atras;
				 for(uint8_t i = 0; i < numero_jugadores_posibles; i++){
					 programar_alarma(NO_PERIODICO, NO_RETARDO, NO_FLAGS, 
                            evento_pulsacion_larga[i], i);
				 }
			 }
			 break;
		 
		 case e_cuenta_atras:
			 if(evento == evento_transicion_juego){
				 marcar_inicio_carrera();
				 estado_global_juego = e_carrera;
			 }
			 break;
		 
		 case e_carrera:
			 if(evento == evento_mover_coches){
				 pintar_todos_jugadores();
			 }else if((auxiliar < numero_jugadores_posibles) && 
			          (jugadores[auxiliar].estado_jugador == jugador_activo)){
			   if(evento == evento_boton){
				    avanzar_jugador(auxiliar);
			   }else if(evento == evento_pulsacion_larga[auxiliar]){
				   if(drv_botones_boton_pulsado(auxiliar)){
					   abandonar_jugador(auxiliar);
				   }
			   }
			 }
			 break;
		 
		 case e_fin_partida:
			 if(evento == evento_transicion_juego){
				 iniciar_jugadores(numero_jugadores_posibles);
				 realizar_bienvenida();
				 estado_global_juego = e_esperando_jugadores;
			 }
			 break;
	 }
 }
 
 static void reservar_eventos_inicio(void){
	 svc_GE_suscribir(evento_boton, MAXIMA_PRIORIDAD, actualizar_juego);
	 
	 evento_transicion_juego = svc_GE_reservar_ID();
	 svc_GE_suscribir(evento_transicion_juego, MAXIMA_PRIORIDAD, actualizar_juego);
	 
	 for(uint8_t i = 0; i < numero_jugadores_posibles; i++){
		 evento_pulsacion_larga[i] = svc_GE_reservar_ID();
		 svc_GE_suscribir(evento_pulsacion_larga[i], MAXIMA_PRIORIDAD, actualizar_juego);
	 }
	 
	 evento_mover_coches = svc_GE_reservar_ID();
	 svc_GE_suscribir(evento_mover_coches, MAXIMA_PRIORIDAD, actualizar_juego);
	 
	 evento_reintentar_pintar = svc_GE_reservar_ID();
	 svc_GE_suscribir(evento_reintentar_pintar, MAXIMA_PRIORIDAD, actualizar_juego);
 }
 
 
 // JUEGO---------------------------------------------------------------------------------------------
 //---------------------------------------------------------------------------------------------------
 
 void app_iniciar_led_race(EVENTO_T evento_pulsar_boton, NUMERO_LEDS_TIRA_t numero_leds_circuito,
	                         uint8_t numero_botones_inicio){
		numero_jugadores_posibles = obtener_num_jugadores(numero_botones_inicio);
		numero_leds = numero_leds_circuito;
		evento_boton = evento_pulsar_boton;
														
		svc_color_iniciar(numero_leds, BRILLO_INICIAL);
    reservar_eventos_inicio();
		iniciar_jugadores(numero_jugadores_posibles);
		pintar_tira_completa(INDICE_COLOR_BLANCO);
		programar_alarma(NO_PERIODICO, RETARDO_MS_RETARDO_PARA_INICIAR, NO_FLAGS, 
									   evento_transicion_juego, NO_AUXDATA);
 }
