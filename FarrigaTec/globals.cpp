#include "globals.h"

// WebSocket configuration
const char* websockets_server_host = "sheltered-atoll-09540-81ec29c30663.herokuapp.com";
const int websockets_server_port = 80;
bool websocketConnected = false;

// Configuração do servidor NTP e fuso horário
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = -3 * 3600;        // Defina seu fuso horário aqui
const int   daylightOffset_sec = 0;  // Ajuste para horário de verão, se aplicável

// Sensor thresholds and control
float humidityThreshold = 50.0;
float temperatureThreshold = 25.0;
float soilMoistureThreshold = 30.0;
float tempoIrrigacao = 2.0;

// Relay control variables
bool useHumiditySensor = true;
bool useTemperatureSensor = true;
bool useSoilMoistureSensor = true;
bool useRainSensor = true;
bool useManual = false;
bool irrigar = false;

float globalTemperature = 0.0;
float globalHumidity = 0.0;
float globalSoilMoisture = 0.0;
bool globalIsRaining = true;

bool relayState = false;
String receivedData = "";
String receivedConfig = "";

bool configMode = false;
SemaphoreHandle_t xSemaphore = NULL;
const int RXPin = 16;
const int TXPin = 17;
