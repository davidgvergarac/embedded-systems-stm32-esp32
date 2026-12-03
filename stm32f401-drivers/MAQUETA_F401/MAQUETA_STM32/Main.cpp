// Maqueta para STM32F401 //
#include "stm32f401xe.h"
int main(void){ // Función principal main
// while(1); // Bucle infinito
//Configuracion de pines
RCC->AHB1ENR|=RCC_AHB1ENR_GPIOCEN; //Reloj activo para el puerto C
RCC->AHB1ENR|=RCC_AHB1ENR_GPIOAEN; //Reloj activo para el puerto C
GPIOA->MODER|=(1UL<<10); //Modo salida Pin PA5

while (1){

if(!(GPIOC->IDR&(1UL<<13))) //Se evalúa si el pulsador está activo en bajo
GPIOA->ODR=32;//Prede LED
else
GPIOA->ODR=0;//Apagar Led
}
 return 0;
}
