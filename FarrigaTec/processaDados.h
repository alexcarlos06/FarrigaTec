#ifndef PROCESSADADOS_H
#define PROCESSADADOS_H

#include "globals.h"
#include <ArduinoJson.h>  // Biblioteca para parsear o JSON

struct VariableMapping {
  const char* name;  // Nome a ser enviado pelo websocket
  void* variable;
  char type;                // 'f' for float, 'b' for bool
  const char* nameDisplay;  // Nome a ser exibido no display quando receber uma configuração nova
};

VariableMapping variables[] = {
  { "useHumiditySensor", &useHumiditySensor, 'b', "SENS UM AR" },
  { "useTemperatureSensor", &useTemperatureSensor, 'b', "SENS TEMP" },
  { "useSoilMoistureSensor", &useSoilMoistureSensor, 'b', "SENS UM SOLO" },
  { "useRainSensor", &useRainSensor, 'b', "SENS CHUVA" },
  { "useManual", &useManual, 'b', "MODO IRRI" },
  { "irrigar", &irrigar, 'b', "IRRIGAR" },
  { "humidityThreshold", &humidityThreshold, 'f', "LIM UM AR" },
  { "temperatureThreshold", &temperatureThreshold, 'f', "LIM TEMP" },
  { "soilMoistureThreshold", &soilMoistureThreshold, 'f', "LIM UM SOLO" },
  { "tempoIrrigacao", &tempoIrrigacao, 'f', "TEMPO" },
  { "resetaEsp", &resetaEsp, 'b', "RESETAR" }
};


void resetarEsp() {
  WiFiManager wifiManager;
  wifiManager.resetSettings();
  ESP.restart();
}

void updateDataDisplay(String data) {
  configMode = true;
  receivedConfig = "";
  receivedConfig = data;
  vTaskDelay(pdMS_TO_TICKS(1500));
  configMode = false;
};

void updateVariableFromJson(const String& jsonString) {
  // Define o tamanho do buffer JSON
  StaticJsonDocument<200> doc;

  // Parseia o JSON
  DeserializationError error = deserializeJson(doc, jsonString);
  if (error) {
    Serial.print("Erro ao parsear JSON: ");
    Serial.println(error.c_str());
    return;
  }

  // Lê as chaves "target" e "dado" do JSON
  const char* type = doc["type"];
  const char* target = doc["target"];
  float value = doc["value"];  // Corrigido o tipo de dado para float, que é o esperado

  typeJson = String(doc["type"]);
  targetJson = String(doc["target"]); 
  valueJson = String(doc["value"]);

  // Itera pelo array de variáveis e atualiza a correspondente
  for (VariableMapping& var : variables) {
    if (strcmp(target, var.name) == 0) {
      if (var.type == 'f') {
        *((float*)var.variable) = value;
        sucessJson = (*((float*)var.variable) == value) ? true : false;
        Serial.println(String(var.name) + ": " + String(*((float*)var.variable)));
      } else if (var.type == 'b') {
        *((bool*)var.variable) = (value);
        Serial.println(String(var.name) + ": " + String(*((bool*)var.variable) ? "Sim" : "Não"));
        sucessJson = (*((bool*)var.variable) == value) ? true : false;
      }
      updateDataDisplay(String(var.nameDisplay));
      if (resetaEsp) {
        resetarEsp();
      }

      return;  // Sai da função após encontrar e atualizar a variável correspondente
    }
  }
  updateDataDisplay("CFG DESCONHECIDA");
  Serial.println("Chave target desconhecida: " + String(target));
  sucessJson = false;
}

#endif  // PROCESSADADOS_H
