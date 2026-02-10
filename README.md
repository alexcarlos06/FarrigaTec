# FarrigaTec

Uma plataforma de irrigacao inteligente com ESP32 que conversa com o mundo em tempo real. O firmware coleta dados de sensores, controla rele e LEDs, publica leituras via WebSocket e aceita comandos remotos. No PC, ha duas interfaces em Python: uma para monitorar/enviar via WebSocket e outra para controlar topicos MQTT.

Projeto desenvolvido na FATEC no curso de GTI, integrando disciplinas e promovendo o trabalho em equipe entre o curso. Realizado na FATEC Franco da Rocha "Giuliano Cecchettini", o projeto segue em continuidade com novos integrantes do curso.

## Visao Geral
- ESP32 executa tarefas FreeRTOS para sensores, display, rele, LEDs, comunicacao serial e WebSocket.
- Os comandos chegam em JSON via WebSocket e atualizam limiares, uso de sensores e modo manual.
- O PC pode monitorar o fluxo de mensagens por WebSocket e controlar via MQTT.

## Componentes Principais
- Firmware ESP32: `FarrigaTec/` (Arduino + FreeRTOS)
- Monitor WebSocket (GUI): `monitorWebsocket.py`
- Console MQTT (GUI): `main.py`
- Cliente Bluetooth (prototipo): `FarrigaTecBuetooth/`

## Arquitetura (alto nivel)
- Sensores: temperatura/umidade, umidade do solo, chuva
- Atuadores: rele de irrigacao, LEDs
- Comunicacao: WebSocket para telemetria e configuracao, MQTT para controle e monitoramento em desktop, Serial para integracoes locais

## Estrutura de Pastas
- `FarrigaTec/` firmware Arduino/ESP32
- `FarrigaTecBuetooth/` prototipo Bluetooth
- `main.py` GUI MQTT
- `monitorWebsocket.py` GUI WebSocket
- `config.json` URL do WebSocket
- `requirements.txt` dependencias Python

## Firmware ESP32
### Tarefas FreeRTOS (setup)
- WiFi, WebSocket, display, leitura de sensores, rele, LEDs, serial e envio de dados.

### WebSocket
- Host padrao: `sheltered-atoll-09540-81ec29c30663.herokuapp.com`
- Porta: `80`
- Mensagens de telemetria enviadas a cada 10s (quando conectado).

### JSON de Comando (recebido)
O firmware espera uma mensagem JSON com as chaves `type`, `target` e `value`. A chave `target` aponta para uma das variaveis mapeadas em `processaDados.h`.

Exemplo:
```json
{ "type": "sensorChangeUsage", "target": "useHumiditySensor", "value": 0 }
```

### Confirmacao (enviada)
Apos processar um comando, o firmware responde com um JSON de confirmacao contendo `origin`, `target`, `value` e `success`.

## GUI MQTT (Desktop)
Arquivo: `main.py`

Recursos:
- Monitoramento de status, leituras e mensagens gerais
- Envio de comandos nos topicos `B0A73228E458/<topico>`
- Indicador visual de irrigacao
- Toggles para controle manual (prefixo `usa`)

Topicos usados:
- `limiarUmidadeDoAr`
- `limiarTemperatura`
- `limiarUmidadeDoSolo`
- `usaUmidadeDoAr`
- `usaTemperatura`
- `usaChuva`
- `usaUmidadeDoSolo`
- `usaManual`
- `irrigar`

Topicos de sensores:
- `temperatura`
- `umidadeDoAr`
- `umidadeDoSolo`
- `chuva`
- `irrigando`

## GUI WebSocket (Desktop)
Arquivo: `monitorWebsocket.py`

- Mostra status de conexao e mensagens recebidas
- Permite enviar mensagens manualmente
- Salva a URL em `config.json`

## Como Rodar (PC)
### Dependencias
```bash
python -m venv venv
venv\Scripts\activate
pip install -r requirements.txt
```

### MQTT GUI
```bash
python main.py
```

### WebSocket GUI
```bash
python monitorWebsocket.py
```

## Como Compilar (ESP32)
- Abra `FarrigaTec/FarrigaTec.ino` na Arduino IDE ou PlatformIO.
- Instale as bibliotecas usadas em `globals.h`: `WiFiManager`, `ArduinoWebsockets`, `LiquidCrystal_I2C`, `ArduinoJson`.
- Carregue no ESP32.

## Configuracao
- WebSocket (PC): ajuste `config.json`
- WebSocket (ESP32): ajuste `websockets_server_host` e `websockets_server_port` em `globals.cpp`
- MQTT (PC): ajuste host/usuario/senha em `main.py`

## Seguranca
- Credenciais MQTT estao em `main.py`. Considere mover para variaveis de ambiente ou um arquivo de configuracao fora do repositorio.

## Historico (resumo de commits)
- Prototipo inicial, evolucao da comunicacao via WebSocket e monitoramento
- Ajustes de logica para processamento de dados e confirmacoes
- Remocao de semaforos desnecessarios e limpeza de diretorios

## Licenca
MIT. Veja `LICENSE`.
