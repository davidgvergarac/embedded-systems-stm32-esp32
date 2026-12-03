#include <WiFi.h>
#include <HTTPClient.h>
#include "secrets.h"
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;
const char* firebaseHost = FIREBASE_HOST;
const char* authToken = FIREBASE_AUTH_TOKEN;
  // Define paths for sensor and LED data
  const char* sensorPath = "/sensor";
  const char* ledPath = "/led";

  String URL = "http://YOUR_LOCAL_SERVER_IP/sql/prueba.php";
  const char* serverUrl = "http://YOUR_LOCAL_SERVER_IP/sql/guardar.php";

  int PIN_LED0 = 2;
  int PIN_LED1 = 4;
  int PIN_LED2 = 5;
  int PIN_LED3 = 18;

int posicion = 0;  // Posición inicial
int adcPin = 34;   // Pin ADC, puedes cambiarlo si es necesario
int lastPosicion = -1;  // Variable para almacenar la última posición
String leds = "";  // Variable para almacenar el valor recibido por GET
String lastLeds = "";  // Último valor de 'leds' para comparar cambios

void setup() {
  Serial.begin(115200);
  connectWiFi();
  pinMode(adcPin, INPUT);  // Configura el pin ADC como entrada
  pinMode(PIN_LED0, OUTPUT);
  pinMode(PIN_LED1, OUTPUT);
  pinMode(PIN_LED2, OUTPUT);
  pinMode(PIN_LED3, OUTPUT);
}

void loop() {
  // Verificar conexión WiFi
  if(WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  // Leer el valor del ADC y convertirlo a un porcentaje
  int adcValue = analogRead(adcPin);  // Leer valor ADC (0 - 4095)
  posicion = map(adcValue, 0, 4095, 0, 100);  // Convertir a porcentaje (0% - 100%)

  // Realizar GET para obtener el valor de 'leds'
  HTTPClient http1;
  http1.begin(serverUrl);
  int httpCodeGet = http1.GET();  // Realizar la solicitud GET

  if (httpCodeGet > 0) {  // Verificar si el GET fue exitoso
    leds = http1.getString();  // Guardar el valor en la variable 'leds'
    Serial.print("GET Response Code: "); Serial.println(httpCodeGet);
    Serial.print("GET leds value: "); Serial.println(leds);
  } else {
    Serial.print("Error en GET: "); Serial.println(httpCodeGet);
  }
  http1.end();  // Finalizar la conexión GET

  // Solo enviar datos si ha cambiado 'posicion' o 'leds'
  if(posicion != lastPosicion || leds != lastLeds) {
    lastPosicion = posicion;  // Actualizar la última posición
    lastLeds = leds;  // Actualizar el último valor de 'leds'

    String postData = "posicion=" + String(posicion) + "&leds=" + leds;  // Crear los datos para POST

    // Enviar datos al servidor
    HTTPClient http;
    http.begin(URL);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    int httpCodePost = http.POST(postData);  // Realizar la solicitud POST

    if (httpCodePost > 0) {  // Verificar si el POST fue exitoso
      String postPayload = http.getString();
      Serial.print("POST Response Code: "); Serial.println(httpCodePost);
      Serial.print("POST Payload: "); Serial.println(postPayload);
    } else {
      Serial.print("Error en POST: "); Serial.println(httpCodePost);
    }

    http.end();  // Finalizar la conexión POST

    // Enviar datos a Firebase
    sendFirebaseData(ledPath, leds.toInt());
  }
  
  // Enviar datos de posicion a Firebase
  sendFirebaseData(sensorPath, posicion);
  
  // Actualizar el estado de los LEDs
  setLEDs(leds.toInt());
  
  delay(2000);  // Pequeña demora antes de la próxima lectura
}

void connectWiFi() {
  WiFi.mode(WIFI_OFF);
  delay(1000);
  WiFi.mode(WIFI_STA);

  WiFi.begin(ssid, password);
  Serial.println("Conectando a WiFi...");
  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Conectado a: "); Serial.println(ssid);
  Serial.print("IP asignada: "); Serial.println(WiFi.localIP());
}

void setLEDs(int value) {
  digitalWrite(PIN_LED0, (value & 0b0001) ? HIGH : LOW);
  digitalWrite(PIN_LED1, (value & 0b0010) ? HIGH : LOW);
  digitalWrite(PIN_LED2, (value & 0b0100) ? HIGH : LOW);
  digitalWrite(PIN_LED3, (value & 0b1000) ? HIGH : LOW);
}

void sendFirebaseData(const char* path, int value) {
  // Construct the Firebase URL
  String url = String(firebaseHost) + path + ".json?auth=" + String(authToken);

  // Create an HTTP client
  HTTPClient http;

  // Send the data to Firebase
  http.begin(url);
  int httpCode = http.PUT(String(value)); // Make a PUT request
  if (httpCode > 0) {
    // HTTP header has been sent and Server response header has been handled
    if (httpCode == HTTP_CODE_OK) {
      Serial.print("Data sent to Firebase (");
      Serial.print(path);
      Serial.println("): ");
      Serial.println(value);
    } else {
      Serial.print("Error sending data to ");
      Serial.print(path);
      Serial.print(": ");
      Serial.println(httpCode);
    }
  } else {
    Serial.print("Error on HTTP request to ");
    Serial.print(path);
    Serial.print(": ");
    Serial.println(httpCode);
  }
  http.end();
}
