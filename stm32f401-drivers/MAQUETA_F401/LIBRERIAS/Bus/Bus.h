// Código Ejemplo 9 4 // 
// Archivo *.h //
#ifndef _BUS_H
#define _BUS_H
#include "Bit.h"
class Bus{// Clase Bus
protected: 
 unsigned char Bits; 
 unsigned short Dato;	
 Bit **B;// Apuntador a bits
public:
 Bus();// Constructor
 ~Bus();// Destructor
 void SetBits(unsigned char n);// Método para fijar tamaño del bus    
 unsigned char GetBits(void);// Método para leer tamaño del bus  
 virtual void SetBus(unsigned short p);// Método para dar valor al bus
 virtual unsigned short GetBus(void);// Método para leer valor del bus
 virtual void PullUp(void);// Método para activar PullUps
 virtual bool GetBit(unsigned char n);// Método para leer un bit
 virtual void SetBit(unsigned char n,bool e);// Método para escribir un bit
 virtual void DigitalOut(void);// Método para definir bus de salida
 virtual void DigitalIn(void);// Método para definir bus de entrada
 unsigned short operator = (unsigned short e);// Operador para definir valor en el bus
 operator unsigned short();// Operador para leer el valor del bus
};
#endif


