// Código Ejemplo 16 15 // 
// Archivo *.h //
#ifndef _ENCODER_H
#define _ENCODER_H
#include "Timer.h"
class Encoder : public Timer{// Clase Encoder
private:
 int PosEncoder; // Variable de conteo del Encoder
public:
  // Método para iniciar Encoder  
 void IniciarEncoder(unsigned char tmr,unsigned char a,unsigned char b);
  // Método para leer Encoder diferencial
 int GetDiferencial(void);
  // Método para leer Encoder Absoluto
 int GetAbsoluto(void);
};
#endif


