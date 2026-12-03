// Código Ejemplo 16 6 // 
// Archivo *.h //
#ifndef _PWM_H
#define _PWM_H
#include "Timer.h" 
class Pwm : public Timer{// Clase Pwm
private:
 unsigned char Can; 
public:
 Pwm(); // Constructor    
 void IniciarPwm(unsigned char tmr,double fre); // Método para iniciar PWM
 void PinCanal(unsigned char pin); // Método para configurar pin
 void ActivarCanal(unsigned char can); // Método para activar canal
 void InvertirPolaridad(void); // Método para invertir la polaridad del canal
 void SetDuty(unsigned char can,double duty); // Método para ajustar ciclo útil
 void SetPwm(unsigned char can,unsigned int duty); // Método para ajustar ciclo útil
 unsigned int GetApuntador(unsigned char can);
};
#endif



