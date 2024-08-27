#ifndef GLOBALS_H
#define GLOBALS_H

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiManager.h> 
#include <ArduinoWebsockets.h>
#include <LiquidCrystal_I2C.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// WebSocket configuration
extern const char* websockets_server_host;
extern const int websockets_server_port;
extern bool websocketConnected;



// Sensor thresholds and control
extern float humidityThreshold;
extern float temperatureThreshold;
extern float soilMoistureThreshold;
extern float tempoIrrigacao;

// Relay control variables
extern bool useHumiditySensor;
extern bool useTemperatureSensor;
extern bool useSoilMoistureSensor;
extern bool useRainSensor;
extern bool useManual;
extern bool irrigar;
extern bool configMode;
extern bool resetaEsp;

extern float globalTemperature;
extern float globalHumidity;
extern float globalSoilMoisture;
extern bool globalIsRaining;

extern bool relayState;
extern String receivedData;
extern String receivedConfig;
extern String displayConfig;
extern String typeJson;
extern String targetJson;
extern String valueJson;
extern bool sucessJson;

extern SemaphoreHandle_t xSemaphore;
extern const int RXPin;
extern const int TXPin;

// Tipos de variáveis recebidas
extern String controlaLimiar;
extern String controlaSensor;
extern String controlaIrrigacao;

#endif // GLOBALS_H
