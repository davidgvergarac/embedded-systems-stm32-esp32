# Embedded Systems: STM32F401 C++ Drivers, Kalman Filter & ESP32 IoT | Sistemas Embebidos STM32 y ESP32

![STM32](https://img.shields.io/badge/STM32F401-C%2B%2B%20Drivers-03234B)
![ESP32](https://img.shields.io/badge/ESP32-WiFi%20%2F%20UDP%20%2F%20BT-00979D)
![C++](https://img.shields.io/badge/Language-C%20%2F%20C%2B%2B-blue)

## English

Bare-metal/HAL C++ peripheral libraries for **STM32F401**, real-time **Kalman filtering**, and **ESP32 wireless telemetry** (WiFi AP+STA, UDP bidirectional communication, Firebase/SQL HTTP logging, and Bluetooth servo control).

### Modules
1. **stm32f401-drivers/MAQUETA_F401/** — Modular C++ driver suite (Adc, Dac, Dma, Encoder, Flash, GLcd, GLcd12864, ILIGLcd, Nokia5110, Dis7Seg, Delay, Captura, Contador).
2. **stm32f401-kalman-filter/** — Kalman filter implementation in C++ on STM32F401RETx (Main.cpp).
3. **esp32-wifi-bidirectional-ap-sta/** — Dual ESP32 AP+STA WiFi HTTP mesh exchanging sensor telemetry.
4. **esp32-udp-bidirectional/** — Low-latency bidirectional UDP communication between two ESP32 nodes.
5. **esp32-firebase-sql-telemetry/** — ESP32 HTTP telemetry client pushing ADC data to PHP/SQL and Firebase RTDB. *(Copy secrets.example.h to secrets.h before compiling).*
6. **esp32-bluetooth-servo/** — Bluetooth-controlled servo actuator on ESP32.

---

## Español

Librerías modulares en C++ para **STM32F401**, **filtro de Kalman** en tiempo real y módulos inalámbricos con **ESP32** (WiFi AP+STA, UDP bidireccional, telemetría hacia Firebase/SQL y control de servo por Bluetooth).

### Módulos incluidos
1. **stm32f401-drivers/MAQUETA_F401/:** Drivers propios en C++ para periféricos de STM32F401 (Adc, Dac, Dma, Encoder, Flash, pantallas gráficas y 7 segmentos).
2. **stm32f401-kalman-filter/:** Implementación de filtro de Kalman en STM32F401RETx.
3. **esp32-wifi-bidirectional-ap-sta/ y esp32-udp-bidirectional/:** Comunicación inalámbrica bidireccional entre nodos ESP32 por HTTP (AP+STA) y UDP.
4. **esp32-firebase-sql-telemetry/:** Envío y lectura de datos de sensores hacia servidor PHP/SQL y Firebase RTDB *(copiar secrets.example.h a secrets.h antes de compilar)*.
5. **esp32-bluetooth-servo/:** Control de servomotor vía Bluetooth en ESP32.

---
**Author / Autor:** David Vergara ([GitHub](https://github.com/davidgvergarac)) · **License:** [MIT](LICENSE)