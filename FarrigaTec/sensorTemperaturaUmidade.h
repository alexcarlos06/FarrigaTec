#include "DHT.h"

#define DHTPIN 25
#define DHTTYPE DHT11
extern float globalTemperature;
extern float globalHumidity;

DHT dht(DHTPIN, DHTTYPE);

void sensorReadTask(void *pvParameters) {
  dht.begin();
  for (;;) {
    float hum = dht.readHumidity();
    float temp = dht.readTemperature();
    
    // Verifica se a leitura falhou para umidade
    if (isnan(hum)) {
      globalHumidity = 0;  // Define como NAN se a leitura falhar
    } else {
      globalHumidity = hum;
    }

    // Verifica se a leitura falhou para temperatura
    if (isnan(temp)) {
      globalTemperature = 0;  // Define como NAN se a leitura falhar
    } else {
      globalTemperature = temp;
    }

    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}
