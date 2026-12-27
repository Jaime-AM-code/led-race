/* *****************************************************************************
 * Fecha: 14/10/2026
 * Capa driver
 * drv_concurrencia.c
 * Garantizamos que donde se apliquen estas operaciones haya exclusión mutua.
 * y que no se puede interrumpir a la tarea vigente
 */
 
 #include <stdint.h>
 
 #ifndef DRV_CONCURRENCIA_H
 #define DRV_CONCURRENCIA_H
 
/*
 * Entramos en una sección crítica, reservamos CPU
 */
 void drv_concurrencia_entrar(void);
 
 
/*
 * Salimos de una sección crítica, liberamos CPU
 */
 void drv_concurrencia_salir(void);
 
#endif // DRV_CONCURRENCIA_H
