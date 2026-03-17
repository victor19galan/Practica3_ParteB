# Práctica 3B – Comunicación Bluetooth Classic (SPP) con ESP32

**Asignatura**: Microprocesadores y Sistemas Digitales  
**Universitat Politècnica de Catalunya (UPC)**  
**Curso académico**: 2025-2026

Repositorio oficial de la **Parte B** de la Práctica 3: **Comunicación Bluetooth Classic entre ESP32 y aplicación móvil**.

## Objetivo de la Parte B

Crear un puente bidireccional entre el puerto serie del ESP32 y un dispositivo móvil mediante **Bluetooth Classic (SPP)**.  
Esto permite enviar y recibir datos en tiempo real entre el Monitor Serie del Arduino IDE y una app móvil, demostrando el uso de la librería `BluetoothSerial.h` sin necesidad de montaje hardware adicional.

Esta parte complementa perfectamente la Parte A (Servidor Web WiFi) y sirve de base para proyectos más avanzados como control remoto, monitorización o integración BLE.

## Características implementadas

- Bluetooth Classic en modo servidor SPP
- Nombre del dispositivo configurable (`ESP32-BT-Practica3B`)
- Comunicación bidireccional completa (móvil ↔ ESP32)
- Puente transparente entre `Serial` y `SerialBT`
- Compatible con cualquier app de terminal Bluetooth
- Código limpio, comentado y optimizado

## Requisitos

### Hardware
- Placa ESP32 (cualquier variante con Bluetooth Classic)
- Cable USB  
*(No se requiere ningún componente externo)*

### Software
- **Arduino IDE** 2.x
- ESP32 board package instalado
- Monitor Serie a **115200 baudios**

### Aplicación móvil (obligatoria)
- **Serial Bluetooth Terminal** (por Kai Morich)  
  Disponible en Google Play: [Enlace directo](https://play.google.com/store/apps/details?id=de.kai_morich.serial_bluetooth_terminal)

## Código fuente (`src/practica3B_bluetooth.ino`)

```cpp
/*
  Práctica 3B - Bluetooth Classic SPP
  Universidad Politècnica de Catalunya (UPC) - 2025-2026
  Puente bidireccional entre Serial y Bluetooth
*/

#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error "Bluetooth no está activado. Ejecuta 'make menuconfig' para habilitarlo."
#endif

BluetoothSerial SerialBT;

void setup() {
  Serial.begin(115200);
  Serial.println("\n\n=== Iniciando Bluetooth Classic ESP32 ===");

  // Nombre del dispositivo Bluetooth (visible en el móvil)
  SerialBT.begin("ESP32-BT-Practica3B");
  
  Serial.println("El dispositivo Bluetooth está listo");
  Serial.println("Nombre: ESP32-BT-Practica3B");
  Serial.println("Busca y empareja desde tu móvil");
}

void loop() {
  // Datos del Monitor Serie → Móvil
  if (Serial.available()) {
    SerialBT.write(Serial.read());
  }

  // Datos del Móvil → Monitor Serie
  if (SerialBT.available()) {
    Serial.write(SerialBT.read());
  }

  delay(20); // Pequeña pausa para estabilidad
}
