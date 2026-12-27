/* *****************************************************************************
 * Fecha: 14/10/2026
 * hal_concurrencia.h
 * Común a cualquier máquina
 */
 
 #include <stdint.h>
	
 #ifndef HAL_CONCURRENCIA_H
 #define HAL_CONCURRENCIA_H
	
/*
 * Entramos en una sección crítica, reservamos CPU
 */
 void hal_concurrencia_entrar(void);
	
	
/*
 * Salimos de una sección crítica, liberamos CPU
 */
 void hal_concurrencia_salir(void);

#endif // HAL_CONCURRENCIA_H
