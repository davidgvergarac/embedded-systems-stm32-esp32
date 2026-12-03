#include <WiFi.h>
#include <WiFiUdp.h>
#include "../secrets.h"
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;


void setup() {
  // Iniciar el monitor serial
  Serial.begin(115200);
  
  // Conectarse a la red WiFi
  Serial.println("Conectando a WiFi...");
  WiFi.begin(ssid, password);

  // Esperar hasta que la ESP32 se conecte
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Conectando...");
  }

  // Una vez conectada, mostrar la IP asignada
  Serial.println("Conexión establecida");
  Serial.print("Dirección IP asignada: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // No se necesita código en el loop para este ejemplo
}
