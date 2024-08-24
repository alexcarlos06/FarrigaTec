#include "globals.h"

#define LED_VERMELHO 27
#define LED_VERDE 14
#define LED_AZUL 26

void setLEDs(bool azul, bool verde, bool vermelho) {
  digitalWrite(LED_AZUL, azul ? HIGH : LOW);
  digitalWrite(LED_VERDE, verde ? HIGH : LOW);
  digitalWrite(LED_VERMELHO, vermelho ? HIGH : LOW);
}

void blinkLED(int ledPin, int delayTime) {
  digitalWrite(ledPin, HIGH);
  vTaskDelay(delayTime / portTICK_PERIOD_MS);
  digitalWrite(ledPin, LOW);
  vTaskDelay(delayTime / portTICK_PERIOD_MS);
}

void controleLeds(void *pvParameters) {
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);
  for (;;) {
    bool wifiConnected = (WiFi.status() == WL_CONNECTED);
    bool isApMode = (WiFi.getMode() & WIFI_MODE_AP) != 0;

    // Desliga todos os LEDs inicialmente
    setLEDs(false, false, false);

    if (configMode) {
      // Pisca cada LED em sequência se estiver no modo de configuração
      blinkLED(LED_AZUL, 500);
      blinkLED(LED_VERMELHO, 500);
      blinkLED(LED_VERDE, 500);
    } else if (relayState) {
      // Pisca o LED verde se o relé estiver ligado
      blinkLED(LED_VERDE, 500);
    } else if (isApMode) {
      // Acende o LED azul constantemente se estiver no modo AP
      setLEDs(true, false, false);
    } else if (!wifiConnected && !websocketConnected) {
      // Pisca alternadamente entre vermelho e azul se ambos falharem
      blinkLED(LED_VERMELHO, 750);
      blinkLED(LED_AZUL, 750);
    } else if (!wifiConnected) {
      // Pisca o LED vermelho se o WiFi falhar
      blinkLED(LED_VERMELHO, 1500);
    } else if (!websocketConnected) {
      // Pisca o LED azul se o WebSocket falhar
      blinkLED(LED_AZUL, 1500);
    } else {
      // Acende o LED verde se tudo estiver OK
      setLEDs(false, true, false);
    }
    vTaskDelay(100 / portTICK_PERIOD_MS);  // Aguardar um curto período antes de verificar novamente
  }
}
