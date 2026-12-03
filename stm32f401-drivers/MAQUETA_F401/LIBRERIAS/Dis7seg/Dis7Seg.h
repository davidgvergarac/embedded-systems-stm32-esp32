
#ifndef _DIS7SEG_H
#define _DIS7SEG_H
#include "Bus.h"
#include <stdio.h>
const unsigned char CodeDis[] = // Edición de segmentos
{ 
 0x3F, //0
 0x06, //1
 0x5B, //2
 0x4F, //3
 0x66, //4
 0x6D, //5
 0x7D, //6
 0x07, //7
 0x7F, //8
 0x6F, //9
 0x77, //A 10
 0x7C, //b 11
 0x39, //C 12
 0x5E, //d 13
 0x79, //E 14
 0x71, //F 15
 0x58, //c 16
 0x5C, //o 17
 0x63, //° 18
 0x40, //- 19
 0x48, //= 20
 0x22, //" 21
 0x00, //  22
 0x54, //n 23
 0x55, //ñ 24
 0x1E, //j 25
 0x1F, //J 26
 0x1C, //u 27
 0x3E, //U 28
 0x76, //H 29
 0x74, //h 30
 0x6E, //Y 31
 0x38, //L 32
 0x10, //i 33
 0x30, //I 34
 0x73, //P 35
 0x67, //Q 36
 0x50, //R 37
 0x78, //T 38
 0x0F  //] 39
};

class Dis7Seg// Clase display
{
private:
 unsigned int Dat; 
 unsigned char n,pos;
 Bus * B;
 bool SegAct,ComAct;
 char *Text;
public:
 Dis7Seg();// Constructor
 ~Dis7Seg();// Destructor
 void Activar(bool s,bool c);// Modo de activación
 void SetBusPort(Bus *b);// Asignación de puerto
 void SetSeg(unsigned char d);// Escritura de segmentos
 void SetCom(unsigned char c);// Escritura de comunes 
 void VerDinamico(void);// Vista dinámica 
 void VerText(char *t);// Escritura de texto
 int operator = (int v);// Escritura de numero entero 
 double operator = (double v);// Escritura de numero decimal
 char * operator = (char *t);// Escritura de texto
};
#endif





