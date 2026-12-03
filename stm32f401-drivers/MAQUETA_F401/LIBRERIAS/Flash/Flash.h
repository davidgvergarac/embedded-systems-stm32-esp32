// Código Ejemplo 17 1 // 
// Archivo *.h //
#ifndef _FLASH_H
#define _FLASH_H
#include "Stm32f.h"
class Flash{// Clase Flash
private:
 // Variables y apuntadores  
 unsigned short *m,*d;
 unsigned int Size;
 unsigned char Sec;
public: 
 Flash(); // Constructor
 void SetMemoria(int s); // Método para asignar sector
 void Desbloquear(void); // Método para desbloquear memoria
 void Bloquear(void); // Método para Bloquear memoria
 void Borrar(void); // Método para borrar sector
 void Borrar(int s); // Método para borrar sector     
 void Leer(int bytes,void *dat); // Método para leer datos
 void Grabar(int bytes,void *dat); // Método para grabar datos
};
#endif


