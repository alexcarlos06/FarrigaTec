#ifndef CONECTA_WIFI_H
#define CONECTA_WIFI_H

#include <WiFiManager.h>  // Inclui a biblioteca WiFiManager
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

extern SemaphoreHandle_t xSemaphore;

void connectToWiFi(void *pvParameters) {
    if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
        WiFiManager wifiManager;
        wifiManager.setDebugOutput(true);

        // Tenta conectar usando credenciais salvas ou inicia portal se falhar
        if (!wifiManager.autoConnect("FarrigaTec")) {
            Serial.println("Falha ao conectar e nenhum parâmetro foi salvo, resetando...");
            xSemaphoreGive(xSemaphore);  // Libera o semáforo antes de reiniciar
            ESP.restart();  // Opcional, descomente se necessário
        } else {
            // Se conectado, imprime o endereço IP
            Serial.println("Conectado ao WiFi!");
            Serial.print("Endereço IP: ");
            Serial.println(WiFi.localIP());
        }

        // Certifique-se de liberar o semáforo no final
        xSemaphoreGive(xSemaphore);
    } else {
        Serial.println("Falha ao obter o semáforo para WiFi.");
    }

    // Encerrar a tarefa após a execução (opcional, dependendo do seu design)
    vTaskDelete(NULL);
}

#endif  // CONECTA_WIFI_H
