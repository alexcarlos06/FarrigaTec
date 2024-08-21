extern float globalSoilMoisture;

void soilMoistureTask(void *pvParameters) {
  pinMode(32, INPUT);
  for (;;) {
    int soilMoistureValue = analogRead(32);
    float moisturePercent = map(soilMoistureValue, 0, 4095, 100, 0);
      globalSoilMoisture = moisturePercent;
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}
