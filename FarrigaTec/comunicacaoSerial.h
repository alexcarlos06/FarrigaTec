#include "globals.h"

void comunicaSerialTask(void *pvParameters) {
  // Definição da pinagem necessária aqui

  for (;;) {
      // Processamento dos dados recebidos aqui
      if (Serial2.available()) {
        receivedData = "";                    // Reinicia a string
        receivedData = Serial2.readString();  // Lê a string completa

        // Remove caracteres de quebra de linha
        receivedData.replace("\n", "");
        receivedData.replace("\r", "");

        // Processa os dados recebidos
        Serial.print("Dados recebidos: ");
        Serial.println(receivedData);

        // Chama a função para processar os dados recebidos
        updateVariableFromJson(receivedData.c_str());
      }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

