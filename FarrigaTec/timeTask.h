#include "globals.h"
#include "processaDados.h"

void setupTime() {
    // Inicializa a sincronização com o servidor NTP
    // Configuração do servidor NTP e fuso horário
    // Configuração do servidor NTP e fuso horário
    const char* ntpServer = "pool.ntp.org";
    const long  gmtOffset_sec = -3 * 3600;        // Defina seu fuso horário aqui
    const int   daylightOffset_sec = 0;  // Ajuste para horário de verão, se aplicável
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

    // Aguarda a sincronização
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
        Serial.println("Falha ao obter a hora");
        return;
    }
    Serial.println("Hora sincronizada com sucesso");
}

String getFormattedDateTime() {
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
        Serial.println("Falha ao obter a hora local");
        return "0000-00-00 00:00:00";  // Retorna um valor padrão se a hora não puder ser obtida
    }

    // Formata a data e a hora como "YYYY-MM-DD HH:MM:SS"
    char buffer[25];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
    return String(buffer);
}
