// Código Ejemplo 13 2 //
// Archivo *.h //
#ifndef _USART_H
#define _USART_H
#include "Pin.h"
class Usart{// Clase Usart
private:
 char I[10],F[10];	
 Pin TX,RX;
 USART_TypeDef *port; // Estructura de USART
 unsigned char prt;
public:
 Usart();	
 // Método para iniciar puerto serial
 void Iniciar(unsigned char rx,unsigned char tx,unsigned int bps=9600);
 void Iniciar(unsigned int bps=9600);
 void Interrupcion(FunInt2 fun);// Método para asignar interrupción de Rx
 void TxDato(unsigned char d);// Método para transmitir un dato
 bool RxListo(void);// Método para verificar si llego un dato
 void SetInicioFin(char *i,char *f);// Define inicio y fin de cadena 
 void DmaTx(bool d);// Activación modo DMA recepción
 void DmaRx(bool d);// activación modo DMA transmisión
 void Enviar(char *t);// Envia cadena de texto
 unsigned char RxDato(void);// Método para leer un dato
 unsigned char operator = (unsigned char d); // Operador para enviar dato
 void operator = (char *t);// Operador para enviar cadena de texto
 operator unsigned char();// Operador para esperar un dato
 void operator = (FunInt2 fun);// Operador para asignar interrupción de Rx
};
#endif




