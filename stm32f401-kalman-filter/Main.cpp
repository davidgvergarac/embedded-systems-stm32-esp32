/*#include "Pwm.h"
#include "Pines.h"
#include "Delay.h"

int H=1,Y=0,I=1;
double Q=0.1,R=0.2,F,P,K,X;

//F_La variacion del ambiente
//X_La predicción y filtrado
//P_Matriz de covarianza dinamica 
//Q_Ruido del sensor 
//R_Ruido del sistema (mecanico, vibraciones, etc) 
//K_
Pwm M;
int main(void){
	
	IniciarDelay();
	
	//Filtro para matriz (1x1)
	X=F*X;
	P=F*P*F+Q;
	K=P*pow(R,-1);
	X=X+K*(Y-X);
	P=(I-K)*P;
	
	//Configuracion PWM
	M.IniciarPwm(1,62);
	M.PinCanal(PA8);
	M.ActivarCanal(1);
	M.InvertirPolaridad(); 
	M.SetPwm(1,6.25);//SetDuty Ciclo util 
	
	while (1){
	//Arreglo para variar el ciclo 
		for(double D=6.25;D<=12.5;D+=0.25){
		M.SetPwm(1,D);
			Delay_ms(60);
		}
		for(double D=12.5;D<=6.25;D-=0.25){
		M.SetPwm(1,D);
			Delay_ms(60);
		}
	}
	return 0;
}*/

#include "STM32F4xx.h"
#include <math.h>
double x,y,p,q,k,r;
void Set_PWM()
{   RCC->APB1ENR |=  RCC_APB1ENR_TIM5EN ; //Enables the clock of the Timer 5 module.
		TIM5->PSC = 3199;        // Prescale for  period PWM
		TIM5->ARR = 99;       // Value for period and Duty Cycle PWM
		TIM5->EGR |= 1;         // Up Counter								 
		TIM5->CCMR1 |= 0x6000;  // Set PWM channel 2
		TIM5->CCER  |= 0x10;   // Enable PWM2
		TIM5->CR1 |= 1;         // Enable TIM5
}
extern "C"{
void SysTick_Handler(void){}
void EXTI0_IRQHandler(void){
	EXTI->PR|=0xFFFF;
	int f=1;
	x=f*x;
	p=p+q;
	k=p*(1/(p+r));
	x=x+k*(y-x);
	p=(1-k)*p;
	TIM5->CCR1=x; //salida pwm :
	}
	
						}
int main(void){
	Set_PWM();
	RCC->AHB1ENR=0XF;
	RCC->APB2ENR=0x100;
	GPIOA->MODER=0xB; //PA1
	GPIOA->AFR[0] |= 0x20;
	ADC1->CR1=0X0;
	ADC1->CR2=0X1;
	ADC1->SQR3=0;
  NVIC_EnableIRQ(EXTI0_IRQn);	
	NVIC_EnableIRQ(SysTick_IRQn);   // Habilita el IRQ	
	SystemCoreClockUpdate(); // Actualiza CoreClock
	SysTick_Config(SystemCoreClock*0.5); // Periodo de 1m segundo
	SYSCFG -> EXTICR[0]=0;
	EXTI -> IMR |= 0X1;
	EXTI ->	RTSR |= 0X1;
	while(1){
		ADC1->CR2|=1<<30;
		while((ADC1->SR&0x2)==1);
		y = ADC1 -> DR *0.805 /10;
		GPIOA->ODR=y;
}
	}