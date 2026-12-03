// Código Ejemplo 14 8 // 
// Archivo *.h //
#ifndef _I2CS_H
#define _I2CS_H
 
#include "I2cBus.h"
#include "Pin.h"
#include "Delay.h"

class I2cSoft : public I2cBus{// Clase I2cSoft
private:
 Pin SDA,SCL;
 unsigned int v;
 void Data(bool e);
 bool Start(unsigned char id);
 bool Start(unsigned char id,unsigned char dir);
 bool RStart(unsigned char id);
 void Start(void);
 void RStart(void);
 void Stop(void);
 bool Tx(unsigned char d);
 unsigned char Rx(bool ack);
public:
 I2cSoft();
 // Métodos para iniciar el puerto 
 void Iniciar(unsigned char sda,unsigned char scl,unsigned int vel);
 void Iniciar(unsigned int vel);
 void Iniciar(void);
 bool TestId(unsigned char id);
  // Método para transmitir una cadena de datos 
 void TxI2C(unsigned char adr,const unsigned char *dat,int n);
  // Método para transmitir un dato repetido 
 void TxI2C(unsigned char adr,unsigned char dat,int n);
  // Método para transmitir un dato
 void TxI2C(unsigned char adr,unsigned char dat);
  // Método para recibir un dato
 unsigned char RxI2C(unsigned char adr);
  // Método para recibir una cadena de datos
 void RxI2C(unsigned char adr,unsigned char *dat,int n);
};
 
#endif 
