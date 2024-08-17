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

// Função de callback para mensagens recebidas
void onMessageCallback(WebsocketsMessage message) {
    Serial.print("Mensagem recebida: ");
    Serial.println(message.data());

    // Exemplo de processamento de mensagem
    if (message.data() == "IRRIGA_ON") {
        relayState = true;  // Liga o relé
    } else if (message.data() == "IRRIGA_OFF") {
        relayState = false; // Desliga o relé
    }
    // Adicione aqui o processamento adicional conforme necessário
}

void connectToWebsocket() {
    // Tentamos conectar com o websockets server
    while (!connected && !(WiFi.getMode() & WIFI_MODE_AP)) {
        Serial.println("Conectando ao Websocket");
        connected = clientWebsocket.connect(websockets_server_host, websockets_server_port, "/");
        if (connected) {
            Serial.println("Conectado com sucesso!");
            clientWebsocket.send("ESP32 conectado");
            // Configura o callback para mensagens recebidas
            clientWebsocket.onMessage(onMessageCallback);
        } else {
            Serial.println("Falha na conexão com o websocket, reconectando em 5 segundos!");
            delay(5000);
        }
    }
}

void checkWebSocketConnection() {
    if (!clientWebsocket.available() || !connected) {
        Serial.println("Conexão perdida, tentando reconectar...");
        connected = false;
        connectToWebsocket();
    }
}

void websocketTask(void* pvParameters) {  
    for (;;) {
        if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
            checkWebSocketConnection(); // Verifica se a conexão está ativa

            if (connected) {
                // Mantém o WebSocket rodando e processa mensagens
                clientWebsocket.poll();
            }

            xSemaphoreGive(xSemaphore);
        }
        vTaskDelay(pdMS_TO_TICKS(10));  // Reduza o atraso para processar as mensagens com mais frequência
    }
}

void sendTemperatureTask(void* pvParameters) {
    for (;;) {
        if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
            Serial.println("Estou enviando dados!");
            if (connected) {
                char buffer[50];
                sprintf(buffer, "Temperatura: %.2f", globalTemperature);
                clientWebsocket.send(buffer, strlen(buffer));
            }
            xSemaphoreGive(xSemaphore);
        }
        vTaskDelay(pdMS_TO_TICKS(10000));  // Envia a cada 10 segundos  
    }
}

#endif  //WEB_SOCKET_H
