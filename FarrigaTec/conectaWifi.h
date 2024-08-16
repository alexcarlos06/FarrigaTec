#ifndef CONECTA_WIFI_H
#define CONECTA_WIFI_H

#include <WiFiManager.h>  // Inclui a biblioteca WiFiManager

void connectToWiFi(void *pvParameters) {
  WiFiManager wifiManager;
  //wifiManager.resetSettings();
  wifiManager.setDebugOutput(true);

  // WiFiManager tenta conectar usando credenciais salvas ou inicia portal se falhar
  if (!wifiManager.autoConnect("FarrigaTec")) {
    Serial.println("Falha ao conectar e nenhum parâmetro foi salvo, resetando...");
    //ESP.restart();
  }

  // Se conectado, imprime o endereço IP
  Serial.println("Conectado ao WiFi!");
  Serial.print("Endereço IP: ");
  Serial.println(WiFi.localIP());

  while (1) {
    // Mantém a conexão, reconectando se necessário
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("Perdida conexão WiFi, tentando reconectar...");
      ESP.restart();  // Reinicia para ativar novamente o WiFiManager
    }
    vTaskDelay(pdMS_TO_TICKS(10000));  // Verifica a conexão a cada 10 segundos
  }
}



#endif // CONECTA_WIFI_H
