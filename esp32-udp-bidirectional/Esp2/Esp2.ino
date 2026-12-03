#include <WiFi.h>
#include <WiFiUdp.h>

#include "../secrets.h"
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

WiFiUDP Udp;

//GUARDAR DATOS
const int bufferSize = 12000;
byte rawData[bufferSize]={0};

//RECIBIR DATOS
const int maxDataSize = 12000; // Tamaño máximo del paquete UDP
byte receivedData[maxDataSize]; // Buffer para almacenar los datos recibidos
int totalDataSize = 0; // Tamaño total de los datos a recibir
int bytesRead=0;

//ADC, DAC y PULSADOR
const byte inPin = 32;
const byte adcPin = 35;
const byte dacPin = 25;

//Banderas de datos
int dataIndex = 0;
bool dataReady = false;
bool dataOk = false;
bool sendOk=false;
int band=0;

void setup() {
  Serial.begin(115200);
  //LEDS
  pinMode(12, OUTPUT); //Grabar audio
  pinMode(14, OUTPUT); //Enviar datos
  pinMode(27, OUTPUT); //Recibir datos

  //PINES
  pinMode(inPin, INPUT);
  pinMode(dacPin, OUTPUT);

  // Conexión a la red WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  
  // Iniciar el servicio UDP en el puerto 1234
  Udp.begin(1234); 

  analogReadResolution(8);
}

void loop() {
  //------- GUARDAR Y ENVIAR DATOS -------
  //Guardar datos
  while (digitalRead(inPin) == HIGH) {
    sendOk=true;
    digitalWrite(12, HIGH);
    if (dataIndex >= bufferSize-10) {
      dataIndex=bufferSize-10;  
    }
    rawData[dataIndex] = analogRead(adcPin); // Mapea los valores del ADC al rango de 0 a 255
    dataIndex++;
    delayMicroseconds(50);
  }
  if(sendOk==true){
    dataOk=true;
    dataIndex=0;
    sendOk=false;
  }

  digitalWrite(12, LOW);
  if (dataOk==true) {
    digitalWrite(14, HIGH);
    sendData();
    dataOk = false;
    digitalWrite(14, LOW);
  }

  //------- RECIBIR DATOS -------
  // Verificar si hay un paquete UDP entrante
 int packetSize = Udp.parsePacket();
  if(packetSize != 0){
    Serial.println(packetSize);
  }
  if(Udp.available()){
  //if (packetSize) {
    digitalWrite(27, HIGH);
    // Leer el paquete en el buffer de datos recibidos
    int bytesRead = Udp.read(receivedData + totalDataSize, maxDataSize - totalDataSize);
    
    totalDataSize += bytesRead;
    //Serial.println(totalDataSize);
    //Verificar si se han recibido todos los datos
    if (totalDataSize >= maxDataSize-10) {
      dataReady = true;
    }
  }
  
  // Si todos los datos han sido recibidos, reproducir el audio
  if (dataReady) {
    digitalWrite(27, LOW);
    // for (int i = 0; i < maxDataSize; i++) {
    //   Serial.print(receivedData[i]);
    //   Serial.print(" ");
    // }
    audio();
    // Limpiar el vector de datos recibidos
    for (int i = 0; i < maxDataSize; i++) {
      receivedData[i] = 0;
    }
    // Reiniciar variables para el próximo conjunto de datos
    totalDataSize = 0;
    dataReady = false;
  }
}

void sendData() {
  Serial.println("Enviando...");
  Udp.beginPacket("192.168.69.64", 1234);

  // Imprimir los datos antes de enviarlos
  Serial.println("Data being sent:");
  for(int i = 0; i < bufferSize; i++) {
    dataIndex++;
  }
  Serial.println(dataIndex); // Nueva línea después de imprimir los datos
  dataIndex=0;
  Udp.write(rawData, bufferSize);
  delay(5);
  Udp.endPacket();
  Serial.println("Enviado.");
  for (int i = 0; i < bufferSize; i++) {
    rawData[i] = 0;
  }
}

void audio() {
  // Reproducir los datos recibidos en el pin DAC
  for (int j = 0; j < totalDataSize; j++) {
    dacWrite(dacPin, receivedData[j]);
    delayMicroseconds(100); // Ajusta el retraso según sea necesario
  }
}
