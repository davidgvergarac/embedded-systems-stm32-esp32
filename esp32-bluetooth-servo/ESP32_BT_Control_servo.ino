#include "BluetoothSerial.h"
#include <driver/dac.h>
#include <math.h>

BluetoothSerial SerialBT;

// Variables globales (inicializadas en 0 para indicar que no se han establecido)
int rpm_max = 0;
int rpm_min = 0;
int period = 0;
bool is_manual_mode = true;
bool is_ramp_mode = false;
bool is_sine_mode = false;
bool menu_mostrado = false;  // Bandera para mostrar el menú solo una vez

// Mostrar el menú principal
void mostrarMenuPrincipal() {
    SerialBT.println("Menu principal:");
    SerialBT.println("M: Modo Manual");
    SerialBT.println("A: Modo Automático");
    SerialBT.println("R: Reiniciar sistema");
    menu_mostrado = true;
}

// Función para convertir RPM a voltaje para el DAC
int rpmToVoltage(int rpm, int max_rpm = 3000) {
    int max_dac_value = 255;  // Valor máximo de salida del DAC (8 bits)
    return (rpm * max_dac_value) / max_rpm;
    /*int max_dac_value = 255;   // Valor máximo del DAC (8 bits)
    float correction_factor = 3.3 / 2.86; // Factor de corrección basado en mediciones

    int dac_value = (rpm * max_dac_value) / max_rpm;
    
    // Ajustar el valor basado en el factor de corrección
    dac_value = int(dac_value * correction_factor);

    // Limitar el valor del DAC para no superar el rango permitido (0 a 255)
    if (dac_value > max_dac_value) {
        dac_value = max_dac_value;
    } else if (dac_value < 0) {
        dac_value = 0;
    }

    return dac_value;*/
}

void reiniciarSistema() {
    rpm_max = 0;
    rpm_min = 0;
    period = 0;
    is_manual_mode = true;
    is_ramp_mode = false;
    is_sine_mode = false;
    menu_mostrado = false;
    dac_output_voltage(DAC_CHANNEL_1, 0); // Dejar DAC en 0
    SerialBT.println("Sistema reiniciado.");
    mostrarMenuPrincipal();  // Volver al menú inicial
}

// Función para generar señal de rampa Water
int generateRampSignal(int t) {
    int range = rpm_max - rpm_min;
    int ramp_rpm = rpm_min + (range * (t % period)) / period;  // Línea recta
    return rpmToVoltage(ramp_rpm);
}

// Función para generar señal sinusoidal Oil
int generateSineSignal(int t) {
    float omega = 2 * PI / period;  // Frecuencia angular
    int range = (rpm_max - rpm_min) / 2;
    int sine_rpm = rpm_min + range + range * sin(omega * t);  // Señal sinusoidal
    return rpmToVoltage(sine_rpm);
}

void setup() {
   // Inicializar la comunicación por Bluetooth
    SerialBT.begin("ESP32_DAC"); // Nombre del dispositivo Bluetooth
    
    // Inicializar el DAC en el canal 1 (GPIO 25)
    dac_output_enable(DAC_CHANNEL_1);
    
    // Inicializar comunicación Serial
    Serial.begin(115200);

    // Mostrar menú inicial
    mostrarMenuPrincipal();
}

void loop() {
  static unsigned long last_time = millis();  // Para el temporizador
    static int t = 0;  // Contador de tiempo para los modos automáticos
    
    // Modo manual o recepción de comandos
    if (SerialBT.available()) {
        String input = SerialBT.readString(); // Leer la cadena de texto recibida
        if (input.startsWith("H")) {SerialBT.println("Aplicación de control\n (M) Modo manual\n (A) Modos automaticos\n");}
        // Comandos para seleccionar modo
        if (input.startsWith("M")) {
            rpm_max = 0;
            rpm_min = 0;
            is_manual_mode = true;
            is_ramp_mode = false;
            is_sine_mode = false;
            SerialBT.println("Modo Manual Activado");
        } else if (input.startsWith("A")) {
            is_manual_mode = false;
            is_ramp_mode = true;
            is_sine_mode = true;
        } 
        
        // Modo manual: ajustar RPM directamente
        if (is_manual_mode && input.toInt() > 0) {
            int rpm = input.toInt();
            if (rpm >= 0 && rpm <=3000) {
                int voltage = rpmToVoltage(rpm);  // Convertir RPM a voltaje
                dac_output_voltage(DAC_CHANNEL_1, voltage);  // Enviar señal al DAC
                SerialBT.println("Velocidad ajustada a: " + String(rpm) + " RPM");
            } else {
                SerialBT.println("Ingrese valor de 0 a 3000 RPM");
            }
        }
    }

  // Modo automático (rampa o sinusoidal)
  if (!is_manual_mode) {
    if (millis() - last_time >= 1000) {
      last_time = millis();
      t++;

      // Pedir valores si no están definidos
      if (rpm_max == 0 || rpm_min == 0 || period == 0) {
        SerialBT.println("Indique RPM_max:");
        while (!SerialBT.available()) {}
        rpm_max = SerialBT.readString().toInt()+500;

        SerialBT.println("Indique RPM_min:");
        while (!SerialBT.available()) {}
        rpm_min = SerialBT.readString().toInt();

        SerialBT.println("Indique Periodo:");
        while (!SerialBT.available()) {}
        period = SerialBT.readString().toInt();

        SerialBT.println("Tipo de pintura Agua (W) o Aceite (O):");
        while (!SerialBT.available()) {}
        char paint_type = SerialBT.readString().charAt(0);
        if (paint_type == 'W') {
          is_ramp_mode = true;
          is_sine_mode = false;
          SerialBT.println("Water Based Paint");
        } else if (paint_type == 'O') {
          is_ramp_mode = false;
          is_sine_mode = true;
          SerialBT.println("Oil Based Paint");
        } else {
          SerialBT.println("Opción inválida. Seleccione W o O.");
          // Reiniciar el proceso
          rpm_max = 0;
          rpm_min = 0;
          period = 0;
        }
      }

      // Generar señal
      int voltage = 0;
      if (is_ramp_mode) {
        voltage = generateRampSignal(t);
      } else if (is_sine_mode) {
        voltage = generateSineSignal(t);
      }

      dac_output_voltage(DAC_CHANNEL_1, voltage);
    }
  }
}