#include "timeTask.h"
#include "processaDados.h"
#include "globals.h"

// Namespace para usar classes e funções da biblioteca WebSocket
using namespace websockets;
WebsocketsClient clientWebsocket;  // Instância do cliente WebSocket

// Função para criar uma mensagem JSON para envio de leituras dos sensores
String createSensorMessage(const char* sensorType, int position, float measure) {
  char jsonMessage[200];  // Buffer para a mensagem JSON
  sprintf(jsonMessage,
          "{ \"type\": \"sensor-measure\", \"data\": { \"sensor\": \"%s\", \"position\": %d, \"measure\": %.2f } }",
          sensorType, position, measure);
  return String(jsonMessage);  // Retorna a mensagem formatada como uma string
}

// Função para enviar uma mensagem com dados do sensor via WebSocket
void sendSensorMessage(const char* sensorType, int position, float measure) {
  if (websocketConnected) {                                               // Verifica se o WebSocket está conectado
    String message = createSensorMessage(sensorType, position, measure);  // Cria a mensagem JSON
    clientWebsocket.send(message);                                        // Envia a mensagem via WebSocket
  } else {
    Serial.println("Não conectado ao WebSocket. Mensagem não enviada.");  // Mensagem de erro se não estiver conectado
  }
}

// Função para enviar uma mensagem inicial de conexão via WebSocket
void sendStartConnectionMessage() {
  // Obtém o endereço MAC do dispositivo e remove os dois-pontos
  String macAddress = WiFi.macAddress();
  macAddress.replace(":", "");

  // Obtém a data e hora atual formatada
  String currentTime = getFormattedDateTime();

  // Cria a mensagem JSON para o início da conexão
  char jsonMessage[200];
  sprintf(jsonMessage,
          "{ \"type\": \"start-connection\", \"time\": \"%s\", \"data\": { \"macAddress\": \"%s\" } }",
          currentTime.c_str(), macAddress.c_str());

  // Verifica se o WebSocket está conectado e envia a mensagem
  if (websocketConnected) {
    clientWebsocket.send(jsonMessage);
    Serial.println("Mensagem enviada:");
    Serial.println(jsonMessage);  // Exibe a mensagem enviada no console para depuração
  } else {
    Serial.println("Não conectado ao WebSocket. Mensagem não enviada.");  // Mensagem de erro se não estiver conectado
  }
}

void sendConfirmationMessage(String origin, String target, String value, bool success) {
    char jsonMessage[200];  // Buffer para a mensagem JSON

    // Cria a mensagem JSON no formato especificado
    sprintf(jsonMessage,
            "{ \"type\": \"confirmation\", \"origin\": \"%s\", \"target\": \"%s\", \"value\": %s, \"success\": \"%s\" }",
            origin, target, value, success ? "true" : "false");

    // Verifica se o WebSocket está conectado e envia a mensagem
    if (websocketConnected) {
        clientWebsocket.send(jsonMessage);
        Serial.println("Mensagem de confirmação enviada:");
        Serial.println(jsonMessage);  // Exibe a mensagem enviada no console para depuração
    } else {
        Serial.println("Não conectado ao WebSocket. Mensagem de confirmação não enviada.");  // Mensagem de erro se não estiver conectado
    }
}


// Função de callback para processar mensagens recebidas via WebSocket
void onMessageCallback(WebsocketsMessage message) {
  Serial.print("Mensagem recebida: ");
  Serial.println(message.data());  // Exibe a mensagem recebida no console

  // Processa comandos recebidos para controle do sistema
  receivedData = "";
  receivedData = message.data();
  updateVariableFromJson(receivedData);

  // Envia uma mensagem de confirmação após o processamento
  sendConfirmationMessage(typeJson.c_str(), targetJson.c_str(), valueJson.c_str(), sucessJson);

}

// Função para conectar ao servidor WebSocket
void connectToWebsocket() {
  while (!websocketConnected && !(WiFi.getMode() & WIFI_MODE_AP)) {  // Tenta conectar se não estiver conectado e não estiver no modo AP
    Serial.println("Conectando ao Websocket");
    websocketConnected = clientWebsocket.connect(websockets_server_host, websockets_server_port, "/");  // Tenta a conexão com o servidor
    if (websocketConnected) {                                                                           // Se a conexão for bem-sucedida
      setupTime();                                                                                      // Sincroniza o tempo após a conexão
      sendStartConnectionMessage();                                                                     // Envia a mensagem inicial de conexão
      clientWebsocket.onMessage(onMessageCallback);                                                     // Configura o callback para mensagens recebidas
    } else {
      Serial.println("Falha na conexão com o websocket, reconectando em 5 segundos!");
      delay(5000);  // Espera 5 segundos antes de tentar reconectar
    }
  }
}

// Função para verificar se a conexão WebSocket está ativa
void checkWebSocketConnection() {
  if (!clientWebsocket.available() || !websocketConnected) {  // Se a conexão estiver indisponível ou desconectada
    Serial.println("Conexão perdida, tentando reconectar...");
    websocketConnected = false;
    connectToWebsocket();  // Tenta reconectar
  }
}

// Tarefa FreeRTOS para gerenciar a conexão WebSocket
void websocketTask(void* pvParameters) {
  for (;;) {                                                    // Loop infinito para a tarefa
    if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {  // Tenta adquirir o semáforo
      checkWebSocketConnection();                               // Verifica e mantém a conexão WebSocket

      if (websocketConnected) {
        clientWebsocket.poll();  // Processa mensagens pendentes no WebSocket
      }

      xSemaphoreGive(xSemaphore);  // Libera o semáforo
    }
    vTaskDelay(pdMS_TO_TICKS(10));  // Atraso para permitir processamento frequente de mensagens
  }
}

// Tarefa FreeRTOS para enviar dados dos sensores via WebSocket
void sendSensorDataTask(void* pvParameters) {
  for (;;) {  // Loop infinito para a tarefa
    if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {  // Tenta adquirir o semáforo
      if (websocketConnected) {
        // Envia dados do sensor de temperatura se estiver ativado
        if (useTemperatureSensor) {
          sendSensorMessage("temperature", 1, globalTemperature);
        }

        // Envia dados do sensor de umidade se estiver ativado
        if (useHumiditySensor) {
          sendSensorMessage("humidity", 1, globalHumidity);
        }

        // Envia dados do sensor de umidade do solo se estiver ativado
        if (useSoilMoistureSensor) {
          sendSensorMessage("soilMoisture", 1, globalSoilMoisture);
        }

        // Envia dados do sensor de chuva se estiver ativado
        if (useRainSensor) {
          sendSensorMessage("rain", 1, globalIsRaining);
        }
      }
      xSemaphoreGive(xSemaphore);  // Libera o semáforo
    }
    vTaskDelay(pdMS_TO_TICKS(10000));  // Atraso de 10 segundos entre os envios de dados dos sensores
  }
}
