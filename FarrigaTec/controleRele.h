#define RELE 12

extern float globalHumidity, globalTemperature, globalSoilMoisture;
extern bool globalIsRaining;
extern bool relayState;
extern bool useManual;
extern bool useHumiditySensor, useTemperatureSensor, useSoilMoistureSensor, useRainSensor;
extern float humidityThreshold, temperatureThreshold, soilMoistureThreshold;
extern bool irrigar, configMode;

void relayControlTask(void *pvParameters) {
  pinMode(RELE, OUTPUT);

  for (;;) {
      bool shouldTurnOn = true;
      if (configMode) {
        
      } else {
        if (!useManual) {

          if (useHumiditySensor) {
            shouldTurnOn &= (globalHumidity <= humidityThreshold);
          }
          if (useTemperatureSensor) {
            shouldTurnOn &= (globalTemperature >= temperatureThreshold);
          }
          if (useSoilMoistureSensor) {
            shouldTurnOn &= (globalSoilMoisture <= soilMoistureThreshold);
          }
          if (useRainSensor) {
            shouldTurnOn &= !globalIsRaining;
          }
        } else {
          shouldTurnOn = irrigar;
        }
        digitalWrite(RELE, shouldTurnOn ? HIGH : LOW);
        relayState = shouldTurnOn;
    }
    vTaskDelay(pdMS_TO_TICKS(1000));  // Verifica o status a cada 1 segundo
  }
}

