// Código Ejemplo 16 11 // 
// Archivo *.h //
#ifndef _CAPTURA_H
#define _CAPTURA_H
#include "Timer.h"
class Captura : public Timer{// Clase Captura
private:
 double Fac; // Variable de factor de escala
 void PinCanal(unsigned char pin); // Método para configurar pin
public:
  // Método para iniciar Captura  
 void IniciarCaptura(unsigned char tmr,unsigned char pin,double per);
 double CapturaPeriodo(void); // Método leer periodo medido
 double CapturaCicloUtil(void); // Método leer ciclo útil medido
};
#endif


