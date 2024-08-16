#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

extern SemaphoreHandle_t xSemaphore;
extern bool globalIsRaining;

void rainSensorTask(void *pvParameters) {
  const int rainPin = 35;
  pinMode(rainPin, INPUT);
  for (;;) {
    bool isRaining = digitalRead(rainPin);
    if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
      globalIsRaining = !isRaining;
      xSemaphoreGive(xSemaphore);
    }
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}
