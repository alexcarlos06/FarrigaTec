#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
extern float globalTemperature;
extern float globalHumidity;
extern float globalSoilMoisture;
extern bool globalIsRaining, configMode;
extern String receivedConfig;

void DisplayTask(void *pvParameters) {
  char buffer[32];
  lcd.init();
  lcd.backlight();
  for (;;) {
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
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}
