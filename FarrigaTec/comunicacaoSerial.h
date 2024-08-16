#ifndef COMUNICACAO_SERIAL_H
#define COMUNICACAO_SERIAL_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include <Arduino.h>
#include <WiFiManager.h> 

// Declaração do Semáforo e da String externa
extern SemaphoreHandle_t xSemaphore;
extern String receivedData;  // Alterado para String
extern String receivedConfig;
extern bool useManual;
extern bool useHumiditySensor, useTemperatureSensor, useSoilMoistureSensor, useRainSensor;
extern float humidityThreshold, temperatureThreshold, soilMoistureThreshold, tempoIrrigacao;
extern bool irrigar, configMode;

bool isFloat(const String &str) {
  char *endptr = 0;
  strtod(str.c_str(), &endptr);
  if (*endptr != '\0') {
    return false;
  }
  return true;
}

void resetaEsp(){
    WiFiManager wifiManager;
    wifiManager.resetSettings();
    ESP.restart();
}

void processReceivedDataConfig(const String &data) {
  Serial.println("Estou em processReceivedDataConfig com o dado: " + data + " e config = " + String(configMode));

  if (data == "CONFIG_MODE_OFF") {
    configMode = false;
  } else if (data == "LIMIAR_UMIDADE_DO_AR_+") {
    humidityThreshold = humidityThreshold + 1.0;
    receivedConfig = "UMI AR: " + String(humidityThreshold);
  } else if (data == "LIMIAR_UMIDADE_DO_SOLO_+") {
    soilMoistureThreshold = soilMoistureThreshold + 1.0;
    receivedConfig = "UMI SOLO: " + String(soilMoistureThreshold);
  } else if (data == "LIMIAR_TEMPERATURA_+") {
    temperatureThreshold = temperatureThreshold + 1.0;
    receivedConfig = "TEMP: " + String(temperatureThreshold);
  }else if (data == "TEMPO_IRRIGACAO_+") {
    tempoIrrigacao = tempoIrrigacao + 0.1;
    receivedConfig = "TEMPO: " + String(tempoIrrigacao);
  } 
  else if (data == "LIMIAR_UMIDADE_DO_AR_-") {
    humidityThreshold = humidityThreshold - 1.0;
    receivedConfig = "UMI AR: " + String(humidityThreshold);
  } else if (data == "LIMIAR_UMIDADE_DO_SOLO_-") {
    soilMoistureThreshold = soilMoistureThreshold - 1.0;
    receivedConfig = "UMI SOLO: " + String(soilMoistureThreshold);
  } else if (data == "TEMPO_IRRIGACAO_-") {
    tempoIrrigacao = tempoIrrigacao - 1.0;
    receivedConfig = "TEMPO: " + String(tempoIrrigacao);
  } 
  
  else if (data == "LIMIAR_TEMPERATURA_-") {
    temperatureThreshold = temperatureThreshold - 1.0;
    receivedConfig = "TEMP: " + String(temperatureThreshold);
  } else if (data == "USE_MANUAL_ON") {
    useManual = true;
    receivedConfig = "MANUAL ON";
  } else if (data == "USE_MANUAL_OFF") {
    useManual = false;
    receivedConfig = "MANUAL OFF";
  } else if (data == "SENSOR_UMIDADE_DO_AR_ON") {
    useHumiditySensor = true;
    receivedConfig = "UMIDADE ON";
  } else if (data == "SENSOR_UMIDADE_DO_AR_OFF") {
    useHumiditySensor = false;
    receivedConfig = "UMIDADE OFF";
  } else if (data == "SENSOR_TEMPERATURA_ON") {
    useTemperatureSensor = true;
    receivedConfig = "TEMP ON";
  } else if (data == "SENSOR_TEMPERATURA_OFF") {
    useTemperatureSensor = false;
    receivedConfig = "TEMP OFF";
  } else if (data == "SENSOR_CHUVA_ON") {
    useRainSensor = true;
    receivedConfig = "CHUVA ON";
  } else if (data == "SENSOR_CHUVA_OFF") {
    useRainSensor = false;
    receivedConfig = "CHUVA OFF";
  } else if (data == "SENSOR_UMIDADE_DO_SOLO_ON") {
    useSoilMoistureSensor = true;
    receivedConfig = "UMI SOLO ON";
  } else if (data == "SENSOR_UMIDADE_DO_SOLO_OFF") {
    useSoilMoistureSensor = false;
    receivedConfig = "UMI SOLO OFF";
  } else {
    if (data.startsWith("LIMIAR_UMIDADE_DO_AR_")) {
      if (isFloat(data.substring(21))) {
        humidityThreshold = data.substring(21).toFloat();
        receivedConfig = "UMI AR: " + String(humidityThreshold);
      } else {
        receivedConfig = "- ERRO CONFIG  -";
      }
    } else if (data.startsWith("LIMIAR_TEMPERATURA_")) {
      if (isFloat(data.substring(19))) {
        temperatureThreshold = data.substring(19).toFloat();
        receivedConfig = "TEMPERATURA: " + String(temperatureThreshold);
      } else {
        receivedConfig = "- ERRO CONFIG  -";
      }
    } else if (data.startsWith("LIMIAR_UMIDADE_DO_SOLO_")) {
      if (isFloat(data.substring(23))) {  
        soilMoistureThreshold = data.substring(23).toFloat();
        receivedConfig = "UMI SOLO: " + String(soilMoistureThreshold);
      } else {
        receivedConfig = "- ERRO CONFIG  -";
      }
    } else if (data.startsWith("TEMPO_IRRIGACAO_")){
      if (isFloat(data.substring(16))) {  
        tempoIrrigacao = data.substring(16).toFloat();
        receivedConfig = "TEMPO: " + String(tempoIrrigacao);
      } else {
        receivedConfig = "- ERRO CONFIG  -";
      }      
    } 
    else {
      receivedConfig = "DESCONHECIDA";
    }
  }
}


void processReceivedData(const String &data) {

  if (configMode) {
    processReceivedDataConfig(data);
  } else if (data == "IRRIGA_ON") {
    Serial.println(String(useManual));
    useManual = true;
    irrigar = true;
  } else if (data == "IRRIGA_OFF") {
    useManual = true;
    irrigar = false;
  } else if (data == "CONFIG_MODE_ON") {
    configMode = true;
    receivedConfig = "AGUARDANDO......";
  } else if (data == "RESET"){
    resetaEsp();
  }
  else {
    Serial.println("Comando não reconhecido para configMode = " + String(configMode));
  }
}

void comuncaSerial(void *pvParameters) {
  // Definição da pinagem necessária aqui

  for (;;) {
    if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
      // Processamento dos dados recebidos aqui
      if (Serial2.available()) {
        receivedData = "";                    // Reinicia a string
        receivedData = Serial2.readString();  // Lê a string completa

        // Remove caracteres de quebra de linha
        receivedData.replace("\n", "");
        receivedData.replace("\r", "");

        // Processa os dados recebidos
        Serial.print("Dados recebidos: ");
        Serial.println(receivedData);

        // Chama a função para processar os dados recebidos
        processReceivedData(receivedData);
      }
      xSemaphoreGive(xSemaphore);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

#endif  // COMUNICACAO_SERIAL_H
