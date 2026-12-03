// Código Ejemplo 9 1 //
// Archivo *.h //
#ifndef _PIN_H
#define _PIN_H
#include "Stm32f.h"
#include "Bit.h"
class Pin : public Bit {// Clase Pin, que hereda la clase Bit //
public:
 GPIO_TypeDef * port; // Apuntador a GPIO
 unsigned char pin,prt; // variable para guardar pin asociado
// // Variables para guardar las mascara de activación 1 y 0
 unsigned int mask1,mask0; 
 void Gpio(int p); // Método para asignar pin a la clase
// // Método para usar función alternativa
 void FuncionAlternativa(int p,unsigned char f);
 void DigitalOut(int p); // Método para hacer pin de salida
 void DigitalOut(void); // Método para hacer pin de salida
// // Método para hacer pin de salida con open drain
 void DigitalOutOpen(unsigned char p);
 void OpenDrain(void);
 void DigitalIn(int p); // Método para hacer pin de entrada
 void DigitalIn(void); // Método para hacer pin de entrada
// // Método para hacer pin de entrada con resistencia Pull-Up
 void DigitalInUp(unsigned char p);
 void PullUp(void);
// // Método para hacer pin de entrada con resistencia Pull-Down
 void DigitalInDown(unsigned char p);
 void PullDown(void);
 void Analogo(unsigned char p); // Método para función análogo
 void Analogo(void); // Método para función análogo
 void Interrupcion(FunInt fun,bool ft,bool rt); // Método para asignar interrupción
 void SetBit(bool e);
 bool GetBit(void);	
 bool operator = (bool e);
 bool operator = (Pin &p); // Operador para igualar el pin a otro pin
 bool operator = (Bit &b); // Operador para igualar el pin a otro bit
 void operator << (int p); // Operador para definir pin de entrada
 void operator >> (int p); // Operador para definir pin de salida
 void operator >> (FunInt fun); // Operador para asignar flanco subida
 void operator << (FunInt fun); // Operador para asignar flanco bajada
};
unsigned int HCLK(void); // Función para identificar frecuencia del Core
unsigned int PCLK1(void); // Función para identificar frecuencia APB1
unsigned int PCLK2(void); // Función para identificar frecuencia APB2
#endif

