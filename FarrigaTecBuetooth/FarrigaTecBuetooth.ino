#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

// Nome do dispositivo BLE
#define DEVICE_NAME "FarrigaTec"

// UUIDs do serviço e da característica
#define SERVICE_UUID "12345678-1234-1234-1234-123456789012"
#define CHARACTERISTIC_UUID "87654321-4321-4321-4321-210987654321"

BLECharacteristic* pCharacteristic = NULL;

class MyCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    String value = pCharacteristic->getValue();
    if (value.length() > 0) {
      for (int i = 0; i < value.length(); i++) {
        Serial.print(value[i]);
      }
    }
  }
};

class ServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) {
    //Serial.println("Device connected");
  }

  void onDisconnect(BLEServer* pServer) {
    Serial.println("Device disconnected");
    delay(1000); // Pequeno atraso antes de reiniciar a publicidade
    BLEDevice::startAdvertising();
  }
};

void setup() {
  // Inicializa a comunicação serial para depuração
  Serial.begin(9600);

  // Inicializa o dispositivo BLE
  BLEDevice::init(DEVICE_NAME);

  // Cria um servidor BLE e define callbacks
  BLEServer* pServer = BLEDevice::createServer();
  pServer->setCallbacks(new ServerCallbacks());

  // Cria um serviço BLE
  BLEService* pService = pServer->createService(SERVICE_UUID);

  // Cria uma característica BLE
  pCharacteristic = pService->createCharacteristic(
                      CHARACTERISTIC_UUID,
                      BLECharacteristic::PROPERTY_READ |
                      BLECharacteristic::PROPERTY_WRITE
                    );

  // Define callbacks para a característica
  pCharacteristic->setCallbacks(new MyCallbacks());

  // Configura o valor inicial da característica
  pCharacteristic->setValue("");

  // Inicia o serviço
  pService->start();

  // Configura o dispositivo para estar disponível para conexão
  BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);  // Tempo mínimo de intervalo de conexão
  pAdvertising->setMinPreferred(0x12);  // Tempo máximo de intervalo de conexão
  BLEDevice::startAdvertising();
  Serial.println("Advertising started");
}

void loop() {
  // Nada a fazer no loop principal para este exemplo
  delay(1000);
}
