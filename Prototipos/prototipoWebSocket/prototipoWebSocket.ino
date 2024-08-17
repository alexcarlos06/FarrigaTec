#include <ArduinoWebsockets.h>

const char* ssid = "Refeitorio"; // Nome da rede
const char* password = "F@tec1234"; // Senha da rede
const char* websockets_server_host = "sheltered-atoll-09540-81ec29c30663.herokuapp.com"; // IP do servidor websocket
const int websockets_server_port = 80; // Porta de conexão do servidor

// Utilizamos o namespace de websocket para podermos utilizar a classe WebsocketsClient
using namespace websockets;

// Objeto websocket client
WebsocketsClient client;

void setup() 
{
    // Iniciamos a serial com velocidade de 115200
    Serial.begin(115200);

    // Conectamos o wifi
    WiFi.begin(ssid, password);

    // Enquanto não conectar printamos um "."
    while(WiFi.status() != WL_CONNECTED)
    {
        Serial.print(".");
        delay(1000);
    }

    // Exibimos "WiFi Conectado"
    Serial.println("Connected to Wifi, Connecting to server.");
// Tentamos conectar com o websockets server
    bool connected = client.connect(websockets_server_host, websockets_server_port, "/");

    // Se foi possível conectar
    if(connected) 
    {
        // Exibimos mensagem de sucesso
        Serial.println("Connected!");
        // Enviamos uma msg "Hello Server" para o servidor
        client.send("Hello Server");
    }   // Se não foi possível conectar
    else 
    {
        // Exibimos mensagem de falha
        Serial.println("Not Connected!");
        return;
    }
    // Inicia o callback para receber mensagens do servidor WebSocket
    client.onMessage([](WebsocketsMessage message) 
    {
        // Exibe a mensagem recebida no monitor serial
        Serial.print("Received message: ");
        Serial.println(message.data());
    });
    
}
// Função para conectar ao WebSocket
void connectToWebSocket() 
{
    while (!client.connect(websockets_server_host, websockets_server_port, "/")) 
    {
        Serial.println("Failed to connect to WebSocket. Retrying in 5 seconds...");
        delay(5000); // Aguarda 5 segundos antes de tentar reconectar
    }

    Serial.println("Reconnected to WebSocket server!");
    client.send("Reconnected to Server");}

void loop() 
{
    // Mantém a conexão WebSocket ativa e checa por novas mensagens
    client.poll();

    // Verifica se a conexão com o WebSocket foi perdida
    if (!client.available()) 
    {
        Serial.println("WebSocket connection lost. Attempting to reconnect...");
        connectToWebSocket();
     
    delay(300);
}
}
