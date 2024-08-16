#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

extern SemaphoreHandle_t xSemaphore;
extern float globalSoilMoisture;

void soilMoistureTask(void *pvParameters) {
  pinMode(32, INPUT);
  for (;;) {
    int soilMoistureValue = analogRead(32);
    float moisturePercent = map(soilMoistureValue, 0, 4095, 100, 0);
    if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
      globalSoilMoisture = moisturePercent;
      xSemaphoreGive(xSemaphore);
    }
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}
