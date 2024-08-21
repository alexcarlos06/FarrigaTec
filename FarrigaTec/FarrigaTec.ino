#include <Arduino.h>
#include <ArduinoWebsockets.h>
#include <LiquidCrystal_I2C.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "display.h"  
#include "sensorTemperaturaUmidade.h"
#include "sensorUmidadeSolo.h"
#include "sensorChuva.h"
#include "controleRele.h"
#include "conectaWifi.h"
#include "webSocketTask.h"
#include "controleLeds.h"
#include "comunicacaoSerial.h"


const char* websockets_server_host = "sheltered-atoll-09540-81ec29c30663.herokuapp.com"; // IP do servidor websocket
const int websockets_server_port = 80; // Porta de conexão do servidor
bool websocketConnected = false;

WiFiClientSecure espClient;
PubSubClient client(espClient);

// Limiares e controles de sensores
float humidityThreshold = 50.0;
float temperatureThreshold = 25.0;
float soilMoistureThreshold = 30.0;
float tempoIrrigacao = 2.0;

// Variáveis de controle para acionamento do relé por sensor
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
String receivedData;
String receivedConfig = "";

bool configMode = false;
SemaphoreHandle_t xSemaphore = NULL;
const int RXPin = 16;
const int TXPin = 17;
  
void setup() {
  Serial.begin(115200);
  // Inicializa a comunicação serial para o outro ESP32
  Serial2.begin(9600, SERIAL_8N1, RXPin, TXPin);
  xSemaphore = xSemaphoreCreateMutex();

  xTaskCreate(connectToWiFi, "Connect To WiFi Task", 4096, NULL, 1, NULL);
  xTaskCreate(websocketTask, "Websocket Task", 8192, NULL, 2, NULL);
  xTaskCreate(DisplayTask, "Display Task", 2048, NULL, 3, NULL);
  xTaskCreate(sensorReadTask, "Sensor Read Task", 2048, NULL, 4, NULL);
  xTaskCreate(soilMoistureTask, "Sensor Umidade Solo", 2048, NULL, 5, NULL);
  xTaskCreate(rainSensorTask, "Sensor Chuva", 2048, NULL, 6, NULL);
  xTaskCreate(relayControlTask, "Relay Control Task", 2048, NULL, 7, NULL);  
  xTaskCreate(controleLeds, "Controle Leds Task", 2048, NULL, 8, NULL); 
  xTaskCreate(comuncaSerial, "Comunica Serial Task", 2048, NULL, 9, NULL);
  xTaskCreate(sendSensorDataTask, "Envia medidas", 2048, NULL, 10, NULL);
  
  
  Serial.println("Tarefas criadas e rodando...");
}

void loop() {
  vTaskDelay(portMAX_DELAY);  // Keep the loop idle.
}
