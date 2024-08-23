#ifndef GLOBALS_H
#define GLOBALS_H

#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoWebsockets.h>
#include <LiquidCrystal_I2C.h>
#include <time.h>  // Biblioteca para funções de tempo
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


// WebSocket configuration
extern const char* websockets_server_host;
extern const int websockets_server_port;
extern bool websocketConnected;

// Configuração do servidor NTP e fuso horário
extern const char* ntpServer;
extern const long  gmtOffset_sec ;        // Defina seu fuso horário aqui
extern const int   daylightOffset_sec;  // Ajuste para horário de verão, se aplicável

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

extern float globalTemperature;
extern float globalHumidity;
extern float globalSoilMoisture;
extern bool globalIsRaining;

extern bool relayState;
extern String receivedData;
extern String receivedConfig;

extern bool configMode;
extern SemaphoreHandle_t xSemaphore;
extern const int RXPin;
extern const int TXPin;

#endif // GLOBALS_H
