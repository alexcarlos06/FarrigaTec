#ifndef WEB_SOCKET_H
#define WEB_SOCKET_H

#include <WiFi.h>
#include <ArduinoWebsockets.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

extern const char* websockets_server_host;
extern const int websockets_server_port;

extern bool useHumiditySensor;
extern bool useTemperatureSensor;
extern bool useSoilMoistureSensor;
extern bool useRainSensor;
extern bool useManual;
extern bool relayState;
extern bool irrigar;
extern float humidityThreshold, temperatureThreshold, soilMoistureThreshold;
extern bool connected;
extern SemaphoreHandle_t xSemaphore;

using namespace websockets;
WebsocketsClient clientWebsocket;

String createMessage(const char* sensorName) {
  String mac = WiFi.macAddress();
  mac.replace(":", "");  // Remove colons from MAC address for better topic formatting
  return String(mac.c_str()) + "/" + sensorName;
}

void connectToWebsocket() {
  // Tentamos conectar com o websockets server

  while (!connected && !(WiFi.getMode() & WIFI_MODE_AP)) {
    Serial.println("Conectando ao Websocket");
    connected = clientWebsocket.connect(websockets_server_host, websockets_server_port, "/");
    if (connected) {
      Serial.println("Conectado com sucesso!")
        clientWebsocket.send("ESP32 conectado");
    }
    else {
      Serial.println("Falha na conexão com o websocket, reconectando em 5 segundos!")
        vTaskDelay(pdMS_TO_TICKS(50000));  // Publica a cada 10 segundos
    }
  }
}

void websocketTask(void* pvParameters) {

  
    while (1) {
      if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
      if (!(WiFi.getMode() & WIFI_MODE_AP) && !connected) {
        connectToWebsocket();
      }
      if (connected) {
        char buffer[50];
        sprintf(buffer, "Temperatura: %.2f", globalTemperature);
        clientWebsocket.send(buffer, strlen(buffer));
        clientWebsocket.poll();
      }
    xSemaphoreGive(xSemaphore);
    }
    vTaskDelay(pdMS_TO_TICKS(10000));  // Publica a cada 10 segundos  
  }
  
}



#endif  //WEB_SOCKET_H