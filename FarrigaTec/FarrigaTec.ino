#include "globals.h"
#include "display.h"  
#include "sensorTemperaturaUmidade.h"
#include "sensorUmidadeSolo.h"
#include "sensorChuva.h"
#include "controleRele.h"
#include "conectaWifi.h"
#include "webSocketTask.h"
#include "controleLeds.h"
#include "comunicacaoSerial.h"

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXPin, TXPin);
  xSemaphore = xSemaphoreCreateMutex();

  xTaskCreate(connectToWiFi, "Connect To WiFi Task", 4096, NULL, 1, NULL);
  xTaskCreate(websocketTask, "Websocket Task", 8192, NULL, 2, NULL);
  xTaskCreate(DisplayTask, "Display Task", 2048, NULL, 3, NULL);
  xTaskCreate(sensorReadTask, "Sensor Read Task", 2048, NULL, 4, NULL);
  xTaskCreate(soilMoistureTask, "Sensor Umidade Solo", 2048, NULL, 5, NULL);
  xTaskCreate(rainSensorTask, "Sensor Chuva", 2048, NULL, 6, NULL);
  xTaskCreate(relayControlTask, "Relay Control Task", 2048, NULL, 7, NULL);  
  xTaskCreate(controleLeds, "Controle Leds Task", 2048, NULL, 8, NULL); 
  xTaskCreate(comunicaSerialTask, "Comunica Serial Task", 2048, NULL, 9, NULL);
  xTaskCreate(sendSensorDataTask, "Envia medidas", 2048, NULL, 10, NULL);
  
  Serial.println("Tarefas criadas e rodando...");
}

void loop() {
  vTaskDelay(portMAX_DELAY);  // Keep the loop idle.
}
