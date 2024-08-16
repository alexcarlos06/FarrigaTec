#ifndef CONTROLE_LEDS_H
#define CONTROLE_LEDS_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_VERMELHO 27
#define LED_VERDE 14
#define LED_AZUL 26

extern WiFiClientSecure espClient;
extern PubSubClient client;
extern bool relayState;  // Variável externa que indica o estado do relé
extern bool configMode;
extern SemaphoreHandle_t xSemaphore;

void controleLeds(void *pvParameters) {
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);

  for (;;) {
    if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
      bool wifiConnected = (WiFi.status() == WL_CONNECTED);
      bool mqttConnected = client.connected();
      bool isApMode = (WiFi.getMode() & WIFI_MODE_AP) != 0;
      digitalWrite(LED_AZUL, LOW);
      digitalWrite(LED_VERDE, LOW);
      digitalWrite(LED_VERMELHO, LOW);
      if (configMode) {
        digitalWrite(LED_AZUL, HIGH);
        vTaskDelay(500 / portTICK_PERIOD_MS);  // LED verde desligado por 0.5 segundos
        digitalWrite(LED_AZUL, LOW);
        vTaskDelay(500 / portTICK_PERIOD_MS);  // LED verde desligado por 0.5 segundos
        digitalWrite(LED_VERMELHO, HIGH);
        vTaskDelay(500 / portTICK_PERIOD_MS);  // LED verde desligado por 0.5 segundos
        digitalWrite(LED_VERMELHO, LOW);
        vTaskDelay(500 / portTICK_PERIOD_MS);  // LED verde desligado por 0.5 segundos
        digitalWrite(LED_VERDE, HIGH);
        vTaskDelay(500 / portTICK_PERIOD_MS);  // LED verde desligado por 0.5 segundos
        digitalWrite(LED_VERDE, LOW);
        vTaskDelay(500 / portTICK_PERIOD_MS);  // LED verde desligado por 0.5 segundos

      } else {
        if (relayState) {
          // Se o relé estiver ligado, pisca o LED verde
          digitalWrite(LED_AZUL, LOW);
          digitalWrite(LED_VERDE, HIGH);
          vTaskDelay(500 / portTICK_PERIOD_MS);  // LED verde ligado por 0.5 segundos
          digitalWrite(LED_VERDE, LOW);
          vTaskDelay(500 / portTICK_PERIOD_MS);  // LED verde desligado por 0.5 segundos
        } else if (isApMode) {
          // Se estiver no modo AP, acende o LED azul constantemente
          digitalWrite(LED_AZUL, HIGH);
          digitalWrite(LED_VERMELHO, LOW);
          digitalWrite(LED_VERDE, LOW);
        } else if (!wifiConnected && !mqttConnected) {
          // Intercalar LEDs vermelho e azul se ambos os conectores falharem
          digitalWrite(LED_VERMELHO, HIGH);
          digitalWrite(LED_AZUL, LOW);
          digitalWrite(LED_VERDE, LOW);
          vTaskDelay(750 / portTICK_PERIOD_MS);  // LED vermelho ligado por 0.75 segundos
          digitalWrite(LED_VERMELHO, LOW);
          digitalWrite(LED_AZUL, HIGH);
          vTaskDelay(750 / portTICK_PERIOD_MS);  // LED azul ligado por 0.75 segundos
        } else if (!wifiConnected) {
          // Se apenas a conexão WiFi falhar, pisca o LED vermelho
          digitalWrite(LED_VERMELHO, HIGH);
          digitalWrite(LED_VERDE, LOW);
          digitalWrite(LED_AZUL, LOW);
          vTaskDelay(1500 / portTICK_PERIOD_MS);  // LED vermelho ligado por 1.5 segundos
          digitalWrite(LED_VERMELHO, LOW);
          vTaskDelay(1500 / portTICK_PERIOD_MS);  // LED vermelho desligado por 1.5 segundos
        } else if (!mqttConnected) {
          // Se apenas a conexão MQTT falhar, pisca o LED azul
          digitalWrite(LED_AZUL, HIGH);
          digitalWrite(LED_VERDE, LOW);
          digitalWrite(LED_VERMELHO, LOW);
          vTaskDelay(1500 / portTICK_PERIOD_MS);  // LED azul ligado por 1.5 segundos
          digitalWrite(LED_AZUL, LOW);
          vTaskDelay(1500 / portTICK_PERIOD_MS);  // LED azul desligado por 1.5 segundos
        } else {
          // Se ambos os conectores estiverem OK, acende o LED verde
          digitalWrite(LED_VERMELHO, LOW);
          digitalWrite(LED_AZUL, LOW);
          digitalWrite(LED_VERDE, HIGH);
        }
      }
      xSemaphoreGive(xSemaphore);
    }
    vTaskDelay(100 / portTICK_PERIOD_MS);  // Aguardar um curto período antes de verificar novamente
  }
}

#endif  // CONTROLE_LEDS_H
