// relayControlTask.h
#ifndef RELAY_CONTROL_TASK_H
#define RELAY_CONTROL_TASK_H

#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

#define RELE 12
extern float globalHumidity, globalTemperature, globalSoilMoisture;
extern bool globalIsRaining;
extern bool relayState;
extern bool useManual;
extern bool useHumiditySensor, useTemperatureSensor, useSoilMoistureSensor, useRainSensor;
extern float humidityThreshold, temperatureThreshold, soilMoistureThreshold;
extern bool irrigar, configMode;
extern SemaphoreHandle_t xSemaphore;

void relayControlTask(void *pvParameters) {
  pinMode(RELE, OUTPUT);

  for (;;) {
    if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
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
      xSemaphoreGive(xSemaphore);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));  // Verifica o status a cada 1 segundo
  }
}

#endif  // RELAY_CONTROL_TASK_H
