# ESP-32 Monitoring

Projeto de monitoramento baseado em Arduino (PlatformIO) com integração MQTT e um serviço Java que faz ponte entre MQTT e WebSocket para exibição em páginas web.

**Visão Geral**
- **Objetivo:** Ler dados do(s) sensor(es) com uma placa compatível com Arduino/PlatformIO e publicar via MQTT; um serviço Java consome essas mensagens e as repassa via WebSocket para clientes web.
- **Componentes principais:** firmware Arduino (`src/main.cpp`, `src/credentials.h`), código Java (`monitoring-java/`) e bibliotecas `lib/`.

**Estrutura do repositório**
- `platformio.ini` : configuração do PlatformIO para construir o firmware.
- `src/` : código do firmware Arduino.
  - `credentials.h` : arquivo com SSID e senha(atenção: contém dados sensíveis).
  - `main.cpp` : código principal do dispositivo.
- `include/` e `lib/` : cabeçalhos e bibliotecas adicionais para o firmware.
- `monitoring-java/` : aplicação Java (Maven) que contém:
  - `src/main/java/tech/myouijava/MqttToWebsocket.java` : consumidor MQTT que encaminha mensagens para WebSocket.
  - `src/main/java/tech/myouijava/WsServer.java` : servidor WebSocket.
  - `src/main/java/tech/myouijava/index.html` : cliente web (exemplo) que conecta ao WebSocket.

**Pré-requisitos**
- PlatformIO (CLI) ou VS Code + PlatformIO extension
- Java 11+ e Maven
- Broker MQTT (ex.: Mosquitto) acessível pela rede
- Cabo USB para upload no dispositivo

**Configuração**
1. Edite `src/credentials.h` e substitua os placeholders por suas credenciais Wi‑Fi e informações do broker MQTT. Exemplo (padrão dentro do arquivo):

```
// Exemplo - NÃO deixe credenciais reais em repositórios públicos
#define WIFI_SSID "SEU_SSID"
#define WIFI_PASS "SUA_SENHA"
#define MQTT_BROKER "endereco_do_broker" // ex: 192.168.0.10
#define MQTT_PORT 1883
```

2. Se o repositório for público, considere adicionar `src/credentials.h` ao `.gitignore` ou usar variáveis de ambiente/secret manager.

**Compilar e executar**

- Firmware (PlatformIO):

```bash
cd /caminho/para/monitoring-test
# Build
platformio run
# Upload para o dispositivo (ver plataforma e environment no platformio.ini)
platformio run -t upload
# Abrir monitor serial
platformio device monitor -b 115200
```

- Serviço Java (Maven):

```bash
cd monitoring-java
# Compila o projeto
mvn package
# Executar usando as classes compiladas (ajuste o main class se necessário)
java -cp target/classes tech.myouijava.WsServer

# Alternativa: executar via Maven (se exec plugin configurado)
mvn exec:java -Dexec.mainClass="tech.myouijava.WsServer"
```

Abra `monitoring-java/src/main/java/tech/myouijava/index.html` no navegador ou sirva-o a partir do `WsServer` se ele expor a UI. A página cliente deve abrir uma conexão WebSocket para receber os dados em tempo real.

**Depuração**
- Verifique a conexão do dispositivo via monitor serial (`platformio device monitor`).
- Verifique se o broker MQTT está acessível e sem autenticação incorreta (use `mosquitto_sub`/`mosquitto_pub` para testes).
- Logs do serviço Java: execute com saída de console para visualizar mensagens de conexão/erro.

**Segurança**
- Não comite credenciais sensíveis. Use `.gitignore` e mecanismos seguros para gerenciar segredos.
- Considere proteger o broker MQTT com autenticação e TLS.
