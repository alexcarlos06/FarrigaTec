#ifndef MQTT_TASK_H
#define MQTT_TASK_H

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

extern const char* mqtt_server;
extern const int mqtt_port;
extern const char* mqtt_user;
extern const char* mqtt_password;
extern bool useHumiditySensor;
extern bool useTemperatureSensor;
extern bool useSoilMoistureSensor;
extern bool useRainSensor;
extern bool useManual;
extern bool relayState;
extern bool irrigar;
extern float humidityThreshold, temperatureThreshold, soilMoistureThreshold;
extern WiFiClientSecure espClient;
extern PubSubClient client;

String createTopic(const char* sensorName) {
    String mac = WiFi.macAddress();
    mac.replace(":", "");  // Remove colons from MAC address for better topic formatting
    return String(mac.c_str()) + "/" + sensorName;
}

// Callback para receber mensagens MQTT
void callback(char* topic, byte* payload, unsigned int length) {
    Serial.print("Mensagem recebida no tópico: ");
    Serial.print(topic);
    Serial.print(". Mensagem: ");

    String message;
    for (int i = 0; i < length; i++) {
        message += (char)payload[i];
    }
    Serial.println(message);

    // Determine the sensor type based on the topic and update its threshold
    if (String(topic) == createTopic("limiarUmidadeDoAr")) {
        humidityThreshold = message.toFloat();
    } else if (String(topic) == createTopic("limiarTemperatura")) {
        temperatureThreshold = message.toFloat();
    } else if (String(topic) == createTopic("limiarUmidadeDoSolo")) {
        soilMoistureThreshold = message.toFloat();
    } else if (String(topic) == createTopic("usaUmidadeDoAr") || String(topic) == createTopic("usaTemperatura") || String(topic) == createTopic("usaChuva") || String(topic) == createTopic("usaUmidadeDoSolo") || String(topic) == createTopic("usaManual") || String(topic) == createTopic("irrigar")) {
      // Convertendo a mensagem de string para booleano
      bool status = (message == "true");
      if (String(topic) == createTopic("usaUmidadeDoAr")) {
          useHumiditySensor = status;
      } else if (String(topic) == createTopic("usaTemperatura")) {
          useTemperatureSensor = status;
      } else if (String(topic) == createTopic("usaChuva")) {
          useRainSensor = status;
      } else if (String(topic) == createTopic("usaUmidadeDoSolo")) {
          useSoilMoistureSensor = status;
      } else if (String(topic) == createTopic("usaManual")) {
          useManual = status;
      } else if (String(topic) == createTopic("irrigar")) {
          irrigar = status;
      }
    }

    // Log the new threshold values
    Serial.println("Atualizado limiarUmidadoDoAr: " + String(humidityThreshold));
    Serial.println("Atualizado limiarTemperatura: " + String(temperatureThreshold));
    Serial.println("Atualizado limiarUmidadeDoSolo: " + String(soilMoistureThreshold));
    Serial.println("Atualizado usaUmidadeDoAr: " + String(useHumiditySensor));
    Serial.println("Atualizado usaTemperatura: " + String(useTemperatureSensor));
    Serial.println("Atualizado usaUmidadeDoSolo: " + String(useSoilMoistureSensor));
    Serial.println("Atualizado usaChuva: " + String(useRainSensor));
    Serial.println("Atualizado usaManual: " + String(useManual));
    Serial.println("Atualizado irrigar: " + String(irrigar));
}

void connectToMQTT() {
    espClient.setInsecure(); // Ignora a verificação de certificado
    client.setServer(mqtt_server, mqtt_port);
    client.setCallback(callback); // Definir o callback antes de tentar conectar

    while (!client.connected() && !(WiFi.getMode() & WIFI_MODE_AP)) {
        Serial.println("Conectando ao MQTT...");

        if (client.connect("ESP32Client", mqtt_user, mqtt_password)) {
            Serial.println("Conectado ao MQTT!");
            // Inscrever-se em tópicos aqui
            client.subscribe(createTopic("limiarUmidadeDoAr").c_str());
            client.subscribe(createTopic("limiarTemperatura").c_str());
            client.subscribe(createTopic("limiarUmidadeDoSolo").c_str());
            client.subscribe(createTopic("usaUmidadeDoAr").c_str());
            client.subscribe(createTopic("usaTemperatura").c_str());
            client.subscribe(createTopic("usaChuva").c_str());
            client.subscribe(createTopic("usaUmidadeDoSolo").c_str());
            client.subscribe(createTopic("usaManual").c_str());
            client.subscribe(createTopic("irrigar").c_str());

            // Log the new threshold values
            Serial.println("LimiarUmidadoDoAr: " + String(humidityThreshold));
            Serial.println("LimiarTemperatura: " + String(temperatureThreshold));
            Serial.println("LimiarUmidadeDoSolo: " + String(soilMoistureThreshold));
            Serial.println("UsaUmidadeDoAr: " + String(useHumiditySensor));
            Serial.println("UsaTemperatura: " + String(useTemperatureSensor));
            Serial.println("UsaUmidadeDoSolo: " + String(useSoilMoistureSensor));
            Serial.println("UsaChuva: " + String(useRainSensor));
            Serial.println("UsaManual: " + String(useManual));
            Serial.println("Irrigar: " + String(irrigar));
        } else {
            Serial.print("Falha na conexão, estado=");
            Serial.print(client.state());
            Serial.println(" Tentando novamente em 5 segundos");
            delay(5000);
        }
    }
}

void mqttPublishTask(void *pvParameters) {
  while (1) {
    if (!(WiFi.getMode() & WIFI_MODE_AP) && !client.connected()) {
      connectToMQTT();
    }

    if (client.connected()) {
      char msg[50];
      String topic;
      String statusTopic;

      // Publicação para Temperatura
      topic = createTopic("temperatura");
      statusTopic = topic + "/status";
      snprintf(msg, 50, "%.2f", globalTemperature);
      client.publish(topic.c_str(), msg);
      snprintf(msg, 50, "%s", useTemperatureSensor ? "true" : "false");
      client.publish(statusTopic.c_str(), msg);

      // Publicação para Umidade do Ar
      topic = createTopic("umidadeDoAr");
      statusTopic = topic + "/status";
      snprintf(msg, 50, "%.2f", globalHumidity);
      client.publish(topic.c_str(), msg);
      snprintf(msg, 50, "%s", useHumiditySensor ? "true" : "false");
      client.publish(statusTopic.c_str(), msg);

      // Publicação para Umidade do Solo
      topic = createTopic("umidadeDoSolo");
      statusTopic = topic + "/status";
      snprintf(msg, 50, "%.2f", globalSoilMoisture);
      client.publish(topic.c_str(), msg);
      snprintf(msg, 50, "%s", useSoilMoistureSensor ? "true" : "false");
      client.publish(statusTopic.c_str(), msg);

      // Publicação para Chuva
      topic = createTopic("chuva");
      statusTopic = topic + "/status";
      snprintf(msg, 50, globalIsRaining ? "true" : "false");
      client.publish(topic.c_str(), msg);
      snprintf(msg, 50, "%s", useRainSensor ? "true" : "false");
      client.publish(statusTopic.c_str(), msg);

      // Publicação para status da irrigação
      topic = createTopic("irrigando");
      snprintf(msg, 50, "%s", relayState ? "true" : "false");
      client.publish(topic.c_str(), msg);

      client.loop();
    }
    
    vTaskDelay(pdMS_TO_TICKS(10000)); // Publica a cada 10 segundos
  }
}

#endif // MQTT_TASK_H
