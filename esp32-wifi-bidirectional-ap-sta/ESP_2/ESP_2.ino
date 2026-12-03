#include "WiFi.h"
#include "ESPAsyncWebServer.h"
#include <HTTPClient.h>

//Designacion de puertos para los LEDS
int PIN_LED0 = 15;
int PIN_LED1 = 4;
int PIN_LED2 = 18;
int PIN_LED3 = 21;

//Desginacion de pin de entrada para el sensor
const int Port_in = 33;

//Valor del potenciometro
int potValor = 0;

// Creamos nuestra propia red -> SSID & Password para cliente y punto de acceso

//Station//////////////////////////////////////////////////////////////
const char* ssid_station = "ESP321";     //Nombre de la red a la cual se va a conectar
const char* password_station = "1803954";  // COntraseña de la red a la cual se va a conectar
//Acces Point//////////////////////////////////////////////////////////////
const char* ssid_ap = "ESP322";    //Nombre de la red creada
const char* password_ap = "1803955";  // Contraseña de la red creada

/////////////////////////////////////////////////////////////////

//Crea un server en el puerto 80
AsyncWebServer server(80);

////////////////////////////////////////////////////////////////


//Direccion IP donde se guarda el valor del potenciometro

const char* serverNamePot = "http://192.168.4.2/Dato";

String ValorSensor_S;


unsigned long previousMillis = 0;
const long interval = 5000;

String ValSen() {
  potValor = (analogRead(Port_in)/ 4095.0) * 3.3*4.5455;
  delay(100);
  return String(potValor);
}

void setup() {
  Serial.begin(115200);
  delay(10);
  Serial.println();

  WiFi.mode(WIFI_AP_STA);


  //configuracion conexion cliente

  WiFi.begin(ssid_station, password_station);
  Serial.println("Conectando...");
  //mientras no esta conectado imprimir  ....
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Conectado a la red con direccion IP: ");
  Serial.println(WiFi.localIP());

  //////////////////////////////////////////////////////////////////////////////////////
  //Configuracion punto de acceso

  Serial.print("Configuracion del punto de acceso: ");

  WiFi.softAP(ssid_ap, password_ap);

  IPAddress IP = WiFi.softAPIP();

  Serial.print("Direccion IP del punto de acceso: ");

  Serial.println(IP);

  Serial.println("Configuracion completa del punto de acceso");


  ValSen();

  server.on("/Dato", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send_P(200, "text/plain", ValSen().c_str());
  });

  // Inicial el servidor
  server.begin();

  //Declarar el modo de cada puerto donde se encuentran los LEDS

  pinMode(PIN_LED0, OUTPUT);
  pinMode(PIN_LED1, OUTPUT);
  pinMode(PIN_LED2, OUTPUT);
  pinMode(PIN_LED3, OUTPUT);
}


void loop() {
  ValSen();

  // Verifica el estado de la conexion
  if (WiFi.status() == WL_CONNECTED) {
    ValorSensor_S = httpGETRequest(serverNamePot);
    Serial.println("Valor del otro: " + ValorSensor_S);
    
  }
}


String httpGETRequest(const char* serverName) {
  WiFiClient client;
  HTTPClient http;

  // Your Domain name with URL path or IP address with path
  http.begin(client, serverName);

  // Send HTTP POST request
  int httpResponseCode = http.GET();

  String payload = "--";

  if (httpResponseCode > 0) {
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    payload = http.getString();
  } else {
    Serial.print("Error code: ");
    Serial.println(httpResponseCode);
  }
  // Free resources
  http.end();

  return payload;
}