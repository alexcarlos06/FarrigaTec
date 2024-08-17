#ifndef WEB_SOCKET_H
#define WEB_SOCKET_H

#include <WiFi.h>
#include <ArduinoWebsockets.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <time.h>  // Biblioteca para funções de tempo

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

// Configuração do servidor NTP e fuso horário
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = -3 * 3600;        // Defina seu fuso horário aqui
const int   daylightOffset_sec = 0;  // Ajuste para horário de verão, se aplicável

void setupTime() {
    // Inicializa a sincronização com o servidor NTP
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

    // Aguarda a sincronização
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
        Serial.println("Falha ao obter a hora");
        return;
    }
    Serial.println("Hora sincronizada com sucesso");
}

String getFormattedDateTime() {
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
        Serial.println("Falha ao obter a hora local");
        return "0000-00-00 00:00:00";  // Retorna um valor padrão se a hora não puder ser obtida
    }

    // Formata a data e a hora como "YYYY-MM-DD HH:MM:SS"
    char buffer[25];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
    return String(buffer);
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
    if (connected) {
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
    while (!connected && !(WiFi.getMode() & WIFI_MODE_AP)) {
        Serial.println("Conectando ao Websocket");
        connected = clientWebsocket.connect(websockets_server_host, websockets_server_port, "/");
        if (connected) {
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
