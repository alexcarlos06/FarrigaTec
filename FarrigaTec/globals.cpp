#include "globals.h"

// WebSocket configuration
const char* websockets_server_host = "sheltered-atoll-09540-81ec29c30663.herokuapp.com";
const int websockets_server_port = 80;
bool websocketConnected = false;


float humidityThreshold = 50.0;
float temperatureThreshold = 25.0;
float soilMoistureThreshold = 30.0;
float tempoIrrigacao = 2.0;
float globalTemperature = 0.0;
float globalHumidity = 0.0;
float globalSoilMoisture = 0.0;

bool useHumiditySensor = true;
bool useTemperatureSensor = true;
bool useSoilMoistureSensor = true;
bool useRainSensor = true;
bool useManual = true;
bool irrigar = false;
bool relayState = false;
bool configMode = false;
bool globalIsRaining = true;
bool resetaEsp = false;

String receivedData = "";
String receivedConfig = "";
String displayConfig = "DADOS AJUSTADOS";
String controlaLimiar = "sensorChangeThreshold";
String controlaSensor = "sensorChangeUsage";
String controlaIrrigacao = "irrigationPower";
String typeJson = "";
String targetJson = "";
String valueJson = "";
bool sucessJson = true;

SemaphoreHandle_t xSemaphore = NULL;

const int RXPin = 16;
const int TXPin = 17;
