// Código Ejemplo 6 9//
// Archivo *.h //
#ifndef _RELOJ_H
#define _RELOJ_H
#include "Stm32f.h"
// Definición de constantes // 
const double HPREFac[] = {1,2,4,8,16,64,128,256,512}; 
const double PLLPFac[] = {2,4,6,8}; 
const double PPREFac[] = {1,2,4,8,16}; 
// Clase Reloj //
class Reloj{
private:
 unsigned int SetReloj(bool ie,int f);//Método para configurar reloj     
public:
 void SetHSION(bool e); // Método para activar HSI    
 void SetHSEON(bool e); // Método para activar HSE
 void SetPLLON(bool e); // Método para activar PLL
 unsigned int GetHCLK(void); // Método para leer HCLK
 unsigned int GetPCLK1(void); // Método para leer PCLK1
 unsigned int GetPCLK2(void); // Método para leer PCLK2
 void SetPLLSRC(unsigned char src); // Método para activar fuente del PLL
 void SetPLLM(unsigned char m); // Método para configurar PLLM 
 void SetPLLN(unsigned short n); // Método para configurar PLLN 
 void SetPLLP(unsigned char p); // Método para configurar PLLP
 void SetSW(unsigned char sw); // Método para configurar fuente de reloj 
 void SetHPRE(unsigned short h); // Método para configurar HPRE
 void SetPPRE1(unsigned char p); // Método para configurar PPRE1
 void SetPPRE2(unsigned char p); // Método para configurar PPRE2
 unsigned int SetRelojHSI(int f); // Método para configurar reloj HSI 
 unsigned int SetRelojHSE(int f); // Método para configurar reloj HSE
};
#endif

