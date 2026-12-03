// Código Ejemplo 10 7 // 
// Archivo *.h //   
#ifndef _LCD_H
#define _LCD_H
#include "Bus.h"
#include "Delay.h"


class Lcd{// Clase Lcd
private:// Variables internas
 unsigned char Cur;
 unsigned short Inf;  
 bool bus;
 Bus * B;
 void SetPort(unsigned char d);
public:
	
 Lcd();// Construtor
 void SetBusPort(Bus *b);// Define bus de datos
 void Iniciar(void);// Inicia display
 void Clear(void);// Método para borrar Lcd
 void Home(void);// Método para posicionar en dirección 0
 void DireccionDD(unsigned char d);// Método para direccionar DD RAM 
 void DireccionCG(unsigned char d);// Método para direccionar CG RAM 
 void CursorOnOff(bool e);// Método para On/Off del Cursor
 void CursorBlink(bool e);// Método para On/Off del parpadeo en cursor
 void Dato(unsigned char d);// Método para enviar un dato 
 void Instruccion(unsigned char i);// Método para enviar una instrucción
 void Print(char c);// Método para imprimir un char
 void Print(char *t);// Método para imprimir un texto
 void Print1x16(char *t);// Método para imprimir un texto
 void Print(unsigned char l,char *t);// Método para imprimir línea
 char * operator = (char *t);// Operador para imprimir un texto
 int operator = (int v);// Operador para imprimir un entero
 double operator = (double v);// Operador para imprimir un decimal
};
#endif






