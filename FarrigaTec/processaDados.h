#ifndef PROCESSADADOS_H
#define PROCESSADADOS_H

#include "globals.h"
#include <ArduinoJson.h>  // Biblioteca para parsear o JSON

struct VariableMapping {
    const char* name;
    void* variable;
    char type;  // 'f' for float, 'b' for bool
};

VariableMapping variables[] = {
    {"useHumiditySensor", &useHumiditySensor, 'b'},
    {"useTemperatureSensor", &useTemperatureSensor, 'b'},
    {"useSoilMoistureSensor", &useSoilMoistureSensor, 'b'},
    {"useRainSensor", &useRainSensor, 'b'},
    {"useManual", &useManual, 'b'},
    {"irrigar", &irrigar, 'b'},
    {"configMode", &configMode, 'b'},
    {"humidityThreshold", &humidityThreshold, 'f'},
    {"temperatureThreshold", &temperatureThreshold, 'f'},
    {"soilMoistureThreshold", &soilMoistureThreshold, 'f'},
    {"tempoIrrigacao", &tempoIrrigacao, 'f'},
    {"resetaEsp", &resetaEsp, 'b'}
};

void resetarEsp(){
    WiFiManager wifiManager;
    wifiManager.resetSettings();
    ESP.restart();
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
    const char* target = doc["target"];
    float value = doc["value"];  // Corrigido o tipo de dado para float, que é o esperado

    // Itera pelo array de variáveis e atualiza a correspondente
    for (VariableMapping& var : variables) {
        if (strcmp(target, var.name) == 0) {
            if (var.type == 'f') {
                *((float*)var.variable) = value;
                Serial.println(String(var.name) + ": " + String(*((float*)var.variable)));
            } else if (var.type == 'b') {
                *((bool*)var.variable) = (value);
                Serial.println(String(var.name) + ": " + String(*((bool*)var.variable) ? "Sim" : "Não"));
            }
            if (resetaEsp){
              resetarEsp();
            }
            return;  // Sai da função após encontrar e atualizar a variável correspondente
        }
    }
    Serial.println("Chave target desconhecida: " + String(target));
}

#endif // PROCESSADADOS_H
