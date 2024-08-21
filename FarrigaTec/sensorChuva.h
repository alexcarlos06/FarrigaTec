extern bool globalIsRaining;

void rainSensorTask(void *pvParameters) {
  const int rainPin = 35;
  pinMode(rainPin, INPUT);
  for (;;) {
    bool isRaining = digitalRead(rainPin);
    globalIsRaining = !isRaining;
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}
