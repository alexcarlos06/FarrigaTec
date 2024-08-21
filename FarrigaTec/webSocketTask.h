#ifndef WEB_SOCKET_H
#define WEB_SOCKET_H

#include <WiFi.h>
#include <ArduinoWebsockets.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "timeTask.h"  // Biblioteca para funções de tempo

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
extern bool websocketConnected;
extern SemaphoreHandle_t xSemaphore;

using namespace websockets;
WebsocketsClient clientWebsocket;

String createSensorMessage(const char* sensorType, int position, float measure) {
    char jsonMessage[200];  // Ajuste o tamanho conforme necessário
    sprintf(jsonMessage, 
            "{ \"type\": \"sensor-measure\", \"data\": { \"sensor\": \"%s\", \"position\": %d, \"measure\": %.2f } }",
            sensorType, position, measure);
    return String(jsonMessage);
}

void sendSensorMessage(const char* sensorType, int position, float measure) {
    if (websocketConnected) {
        String message = createSensorMessage(sensorType, position, measure);
        clientWebsocket.send(message);
        Serial.println("Mensagem enviada:");
        Serial.println(message);  // Apenas para depuração
    } else {
        Serial.println("Não conectado ao WebSocket. Mensagem não enviada.");
    }
}


void sendStartConnectionMessage() {
    // Obtenha o endereço MAC
    String macAddress = WiFi.macAddress();
    macAddress.replace(":", "");  // Remova os dois-pontos para manter o formato simples

    // Obtenha a data e hora formatada
    String currentTime = getFormattedDateTime();

    // Construa a string JSON
    char jsonMessage[200];  // Ajuste o tamanho conforme necessário
    sprintf(jsonMessage, 
            "{ \"type\": \"start-connection\", \"time\": \"%s\", \"data\": { \"macAddress\": \"%s\" } }",
            currentTime.c_str(), macAddress.c_str());

    // Envie a mensagem através do WebSocket
    if (websocketConnected) {
        clientWebsocket.send(jsonMessage);
        Serial.println("Mensagem enviada:");
        Serial.println(jsonMessage);  // Apenas para depuração
    } else {
        Serial.println("Não conectado ao WebSocket. Mensagem não enviada.");
    }
}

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
    while (!websocketConnected && !(WiFi.getMode() & WIFI_MODE_AP)) {
        Serial.println("Conectando ao Websocket");
        websocketConnected = clientWebsocket.connect(websockets_server_host, websockets_server_port, "/");
        if (websocketConnected) {
            setupTime();  // Sincronize o tempo após a conexão com o WebSocket
            sendStartConnectionMessage();
            // Configura o callback para mensagens recebidas
            clientWebsocket.onMessage(onMessageCallback);
        } else {
            Serial.println("Falha na conexão com o websocket, reconectando em 5 segundos!");
            delay(5000);
        }
    }
}

void checkWebSocketConnection() {
    if (!clientWebsocket.available() || !websocketConnected) {
        Serial.println("Conexão perdida, tentando reconectar...");
        websocketConnected = false;
        connectToWebsocket();
    }
}

void websocketTask(void* pvParameters) {  
    for (;;) {
        if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
            checkWebSocketConnection(); // Verifica se a conexão está ativa

            if (websocketConnected) {
                // Mantém o WebSocket rodando e processa mensagens
                clientWebsocket.poll();
            }

            xSemaphoreGive(xSemaphore);
        }
        vTaskDelay(pdMS_TO_TICKS(10));  // Reduza o atraso para processar as mensagens com mais frequência
    }
}

void sendSensorDataTask(void* pvParameters) {
    for (;;) {
        if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
            Serial.println("Enviando dados dos sensores!");

            // Envie os dados do sensor de temperatura
            sendSensorMessage("temperature", 1, globalTemperature);

            // Envie os dados de outro sensor, por exemplo, umidade
            sendSensorMessage("humidity", 1, globalHumidity);

            // Envie os dados de outro sensor, por exemplo, umidade
            sendSensorMessage("soilMoisture", 1, globalSoilMoisture);

            // Envie os dados de outro sensor, por exemplo, umidade
            sendSensorMessage("rain", 1, globalIsRaining);

            // Adicione mais chamadas de sendSensorMessage() para outros sensores

            xSemaphoreGive(xSemaphore);
        }
        vTaskDelay(pdMS_TO_TICKS(10000));  // Envia a cada 10 segundos  
    }
}


#endif  //WEB_SOCKET_H
