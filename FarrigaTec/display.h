#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

LiquidCrystal_I2C lcd(0x27, 16, 2);
extern float globalTemperature;
extern float globalHumidity;
extern float globalSoilMoisture;
extern bool globalIsRaining, configMode;
extern String receivedConfig;

extern SemaphoreHandle_t xSemaphore;

void DisplayTask(void *pvParameters) {
  char buffer[32];
  lcd.init();
  lcd.backlight();
  for (;;) {
    if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
      lcd.clear();
      lcd.setCursor(0, 0);
      if (configMode) {
        snprintf(buffer, sizeof(buffer), " -CONFIGURACAO-");
        lcd.print(buffer);
        lcd.setCursor(0, 1);
        snprintf(buffer, sizeof(buffer), receivedConfig.c_str() );
        lcd.print(buffer);
      } else {
        snprintf(buffer, sizeof(buffer), "%.1fC U Ar %.1f%%", globalTemperature, globalHumidity);
        lcd.print(buffer);
        lcd.setCursor(0, 1);
        snprintf(buffer, sizeof(buffer), "US: %.1f%% Ch: %s", globalSoilMoisture, globalIsRaining ? "S" : "N");
        lcd.print(buffer);
      }
      xSemaphoreGive(xSemaphore);
    }
    vTaskDelay(pdMS_TO_TICKS(3000));
  }
}
