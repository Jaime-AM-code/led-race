/* *****************************************************************************
 * Fecha: 14/10/2026
 * hal de interrupciones externas del lpc 
 * Debemos trabajar sobre los botones de la placa
 * hal_ext_int_lpc.c
 */
 
 #include <LPC210x.H> 
 #include "hal_ext_int.h"
 
 #define BOTON_1 14
 #define BOTON_2 15
 #define BOTON_3 16
 
 #define BOTON_NO_PULSADO 1
 
 static void (*f_cb)(uint32_t) = 0;
 
 // Interrupciones ------------------------------
 
 void EINT1_ISR(void) __irq{
	 //VICIntEnClr = (1u << 15);
   EXTINT = (1u << 1);
	 if(f_cb != 0){
	    f_cb(BOTON_1);
	 }
	 VICVectAddr = 0;
 }
 
 void EINT2_ISR(void) __irq{
	 //VICIntEnClr = (1u << 16);
   EXTINT = (1u << 2);
	 if(f_cb != 0){
	    f_cb(BOTON_2);
	 }
	 VICVectAddr = 0;
 }
 
 // EINT0 = Boton3
 void EINT0_ISR(void) __irq{
	 //VICIntEnClr = (1u << 14);
   EXTINT = (1u << 0);
	 if(f_cb != 0){
	    f_cb(BOTON_3);
	 }
	 VICVectAddr = 0;
 }
 
 
 // AUXILIARES ----------------------------------
 
 static void configurar_pin_PINSEL0(uint32_t pin_multiplexor, uint32_t bit_perifierico){
	 PINSEL0 &= ~(3u << pin_multiplexor);
	 PINSEL0 |= (2u << pin_multiplexor);
	 EXTINT = (1u << bit_perifierico);
 }
 
 
 static void habilitar_int_aux(uint32_t bit_perifierico, uint32_t base_vic){
	 EXTINT = (1u << bit_perifierico);
	 VICIntEnable = (1u << base_vic);
 }
 
 static void deshabilitar_int_aux(uint32_t bit_perifierico, uint32_t base_vic){
	 EXTINT = (1u << bit_perifierico);
	 VICIntEnClr = (1u << base_vic);
 }
 
 // HAL------------------------------------------
 
 void hal_ext_int_iniciar(uint32_t pin, void(*cb_ext_int)(uint32_t)){
	  f_cb = cb_ext_int;
	  switch(pin){
			case BOTON_1:
				configurar_pin_PINSEL0(28, 1);
			  VICVectAddr2 = (unsigned long)EINT1_ISR;
        VICVectCntl2 = 0x20 | 15;   
        VICIntEnable |= (1u << 15);
				break;
			case BOTON_2:
				configurar_pin_PINSEL0(30, 2);
			  VICVectAddr3 = (unsigned long)EINT2_ISR;
        VICVectCntl3 = 0x20 | 16;   
        VICIntEnable |= (1u << 16);
				break;
			case BOTON_3:
				PINSEL1 &= ~(3u << 0);
	      PINSEL1 |= (1u << 0);
	      EXTINT = (1u << 0);
			  VICVectAddr4 = (unsigned long)EINT0_ISR;
        VICVectCntl4 = 0x20 | 14;   
        VICIntEnable |= (1u << 14);
			  break;
			default:
				break;
		}
 }
 
 
  void hal_ext_int_habilitar_int(HAL_GPIO_PIN_T pin){
	  switch(pin){
			case BOTON_1:
				habilitar_int_aux(1, 15);
			  break;
			case BOTON_2:
				habilitar_int_aux(2, 16);
			  break;
			case BOTON_3: 
				habilitar_int_aux(0, 14);
			  break;
			default:
				break;
		}
	}
	
	void hal_ext_int_deshabilitar_int(HAL_GPIO_PIN_T pin){
		switch(pin){
			case BOTON_1:
				deshabilitar_int_aux(1,15);
			  break;
			case BOTON_2:
			  deshabilitar_int_aux(2, 16);
			  break;
			case BOTON_3: 
				deshabilitar_int_aux(0,14);
			  break;
			default:
				break;
		}
 }
	
 
 void hal_ext_int_habilitar_despertar(HAL_GPIO_PIN_T pin){
	 switch(pin){
		 case BOTON_1:
			 EXTINT = (1u << 1);
			 EXTWAKE |= (1u << 1);
			 break;
		 case BOTON_2:
			 EXTINT = (1u << 2);
			 EXTWAKE |= (1u << 2);
			 break;
		 case BOTON_3:
			 EXTINT = (1u << 0);
			 EXTWAKE |= (1u << 0);
			 break;
	 }
 }
 
 void hal_ext_int_deshabilitar_despertar(HAL_GPIO_PIN_T pin){
	 switch(pin){
		 case BOTON_1:
			 EXTWAKE &= ~(1u << 1);
		   EXTINT = (1u << 1);
			 break;
		 case BOTON_2:
			 EXTWAKE &= ~(1u << 2);
		   EXTINT = (1u << 2);
			 break;
		 case BOTON_3:
       EXTWAKE &= ~(1u << 0);
       EXTINT = (1u << 0);		 
			 break;
	 }
}
 
uint32_t hal_ext_int_leer(HAL_GPIO_PIN_T pin){
    uint32_t nivel = BOTON_NO_PULSADO;
    uint32_t mascara = (1UL << pin);
    
    switch(pin){
        case BOTON_1: 
            PINSEL0 &= ~(3u << 28);           
            nivel = ((IOPIN & mascara) != 0); 
            PINSEL0 |= (2u << 28);            
            break;
        case BOTON_2: 
            PINSEL0 &= ~(3u << 30);
            nivel = ((IOPIN & mascara) != 0);
            PINSEL0 |= (2u << 30);
            break;
        case BOTON_3: 
            PINSEL1 &= ~(3u << 0);
            nivel = ((IOPIN & mascara) != 0);
            PINSEL1 |= (1u << 0);
            break;
    }
    return nivel;
}
