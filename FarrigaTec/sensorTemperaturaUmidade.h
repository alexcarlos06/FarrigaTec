// sensorReadTask.h
#ifndef SENSOR_READ_TASK_H
#define SENSOR_READ_TASK_H

#include <Arduino.h>
#include "DHT.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

#define DHTPIN 25
#define DHTTYPE DHT11
extern float globalTemperature;
extern float globalHumidity;
extern SemaphoreHandle_t xSemaphore;

DHT dht(DHTPIN, DHTTYPE);

void sensorReadTask(void *pvParameters) {
  dht.begin();
  int failCount = 0;

  for (;;) {
    float hum = dht.readHumidity();
    float temp = dht.readTemperature();
    if (isnan(hum) || isnan(temp)) {
      /*Serial.println("Falha na leitura do sensor DHT!");
      if (++failCount >= 10) {
        Serial.println("Erro persistente na leitura do DHT!");
      }*/
    } else {
      failCount = 0;
      if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
        globalTemperature = temp;
        globalHumidity = hum;
        xSemaphoreGive(xSemaphore);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

#endif // SENSOR_READ_TASK_H
