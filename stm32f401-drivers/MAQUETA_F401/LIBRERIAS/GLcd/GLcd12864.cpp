// Código Ejemplo 10 11 // 
// Archivo *.cpp //
#include "GLcd12864.h"

GLcd12864::GLcd12864(){B=0;Dat=0;}

void GLcd12864::SetBusPort(Bus *b){
 B=b;
 Dat=0;
 B->SetBus(0);
 SetReset(0);
 Pastilla(1,1);
}

void GLcd12864::IniciarGLCD(void){
 WDis=128;HDis=64;
 clv=0;chv=0;
 IniciarDelay();
 delay(100);
 SetReset(0);delay(20);
 SetReset(1);delay(20);
 Pastilla(1,0);Comando(0x3F);
 Pastilla(0,1);Comando(0x3F);
 BorrarPantalla();
 Refrescar();
 SetColor(1);	
}

void GLcd12864::Pastilla(bool p1,bool p2){
 if(!p1)Dat|=(1<<8); else Dat&=~(1<<8);
 if(!p2)Dat|=(1<<9); else Dat&=~(1<<9);
 B->SetBus(Dat);	
}

void GLcd12864::SetReset(bool r){
 if(r)Dat|=(1<<10); else Dat&=~(1<<10);
 B->SetBus(Dat);	
}

void GLcd12864::SetRS(bool rs){
 if(rs)Dat|=(1<<11); else Dat&=~(1<<11);
 B->SetBus(Dat);		
}

void GLcd12864::SetE(bool e){
 if(e)Dat|=(1<<12); else Dat&=~(1<<12);
 B->SetBus(Dat);		
}

void GLcd12864::Test(void){
 BorrarPantalla();
 SetColor(1);
 FuenteTexto(System14x14);
 RectanguloCurvo(0,0,127,63,5);
 RectanguloCurvo(2,2,125,61,3);
 PrintTexto(6,6,"Test Pantalla");
 PrintTexto(6,20,"GLcd 128x64");
 PrintTexto(6,34,"KS0108");
 Refrescar();
}

void GLcd12864::BusPort(unsigned char d){
 Dat&=0xFF00;Dat|=d;
 B->SetBus(Dat);
}

void GLcd12864::Refrescar(void){    
 for(unsigned char p=0;p<8;p++){
  Pastilla(1,0);
  SetPagina(p);
  SetColumna(0);
  SetRS(1);	
  for(unsigned char x=0;x<64;x++){
   BusPort( Pan[p*128+x] );
   delayMicroseconds(5);
   SetE(1);
   delayMicroseconds(5);
   SetE(0);
  }
  Pastilla(0,1);
  SetPagina(p);
  SetColumna(0);
  SetRS(1);
  for(unsigned char x=64;x<128;x++){
   BusPort( Pan[p*128+x] );
   delayMicroseconds(5);
   SetE(1);
   delayMicroseconds(5);
   SetE(0);
  }
 }
}

void GLcd12864::BorrarPagina(unsigned char p){ 
 for(unsigned char n=0;n<128;n++)Pan[p*128+n]=0;
}

void GLcd12864::BorrarPantalla(void){
 for(int n=0;n<1024;n++)Pan[n]=0;
}

void GLcd12864::Imagen(unsigned char *img){
 for(int n=0;n<1024;n++)Pan[n]=img[n];
}

void GLcd12864::Comando(unsigned char c){
 SetRS(0);
 BusPort(c);
 delayMicroseconds(5);
 SetE(1);
 delayMicroseconds(5);
 SetE(0);
}

void GLcd12864::Dato(unsigned char d){
 SetRS(1);
 BusPort(d);
 delayMicroseconds(5);
 SetE(1);
 delayMicroseconds(5);
 SetE(0);
}

void GLcd12864::SetColumna(unsigned char c){Comando(0x40|(c&0x3F));}

void GLcd12864::SetPagina(unsigned char p){Comando(0xB8|(p&0x07));}

void GLcd12864::Pixel(int x,int y){
 unsigned char p,pi;
 p=y/8;
 pi=y-p*8;
 if( clv==1 ){
  switch(pi){ 
   case 0: Pan[p*128+x] |= 0x01; break; 
   case 1: Pan[p*128+x] |= 0x02; break; 
   case 2: Pan[p*128+x] |= 0x04; break; 
   case 3: Pan[p*128+x] |= 0x08; break; 
   case 4: Pan[p*128+x] |= 0x10; break; 
   case 5: Pan[p*128+x] |= 0x20; break;    
   case 6: Pan[p*128+x] |= 0x40; break; 
   case 7: Pan[p*128+x] |= 0x80; break;
   default:break;
  }
 }
 else{
  switch(pi){ 
   case 0: Pan[p*128+x] &= ~0x01; break; 
   case 1: Pan[p*128+x] &= ~0x02; break; 
   case 2: Pan[p*128+x] &= ~0x04; break; 
   case 3: Pan[p*128+x] &= ~0x08; break; 
   case 4: Pan[p*128+x] &= ~0x10; break; 
   case 5: Pan[p*128+x] &= ~0x20; break;    
   case 6: Pan[p*128+x] &= ~0x40; break; 
   case 7: Pan[p*128+x] &= ~0x80; break;
   default:break;
  }
 }
} 

void GLcd12864::LineaX(int x,int y0,int y1){for(int y=y0;y<=y1;y++)Pixel(x,y);}
void GLcd12864::LineaY(int x0,int x1,int y){for(int x=x0;x<=x1;x++)Pixel(x,y);}

