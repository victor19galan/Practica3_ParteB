#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

BLEServer* pServer = nullptr;
BLECharacteristic* pTxCharacteristic = nullptr;
BLECharacteristic* pRxCharacteristic = nullptr;
bool deviceConnected = false;

// UUIDs
#define SERVICE_UUID        "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_TX   "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_RX   "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) override {
    deviceConnected = true;
    Serial.println("Movil conectado por BLE");
  }

  void onDisconnect(BLEServer* pServer) override {
    deviceConnected = false;
    Serial.println("Movil desconectado");
    BLEDevice::startAdvertising();
    Serial.println("Publicidad BLE reiniciada");
  }
};

class MyCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pCharacteristic) override {
    String rxValue = pCharacteristic->getValue().c_str();

    if (rxValue.length() > 0) {
      Serial.print("Recibido desde el movil: ");
      Serial.println(rxValue);
    }
  }
};

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Iniciando BLE...");

  // Nombre del Bluetooth cambiado aquí
  BLEDevice::init("ESP32_BT_PRACTICA3");

  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService* pService = pServer->createService(SERVICE_UUID);

  // ESP32 -> móvil
  pTxCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_TX,
    BLECharacteristic::PROPERTY_NOTIFY
  );
  pTxCharacteristic->addDescriptor(new BLE2902());

  // móvil -> ESP32
  pRxCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_RX,
    BLECharacteristic::PROPERTY_WRITE |
    BLECharacteristic::PROPERTY_WRITE_NR
  );
  pRxCharacteristic->setCallbacks(new MyCallbacks());

  pService->start();

  BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();

  Serial.println("Dispositivo iniciado, ahora puedes conectarte por BLE");
  Serial.println("Nombre Bluetooth: ESP32_BT_PRACTICA3");
}

void loop() {

  // Enviar datos del monitor serie al movil
  if (Serial.available()) {
    String texto = Serial.readStringUntil('\n');
    texto.trim();

    if (texto.length() > 0) {
      if (deviceConnected) {
        pTxCharacteristic->setValue(texto.c_str());
        pTxCharacteristic->notify();

        Serial.print("Enviado al movil: ");
        Serial.println(texto);
      } else {
        Serial.println("No hay movil conectado");
      }
    }
  }

  delay(20);
}