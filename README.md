# Smart Ruler Controle WiFi da Eletromidia

Este projeto implementa um sistema de controle e monitoramento de dispositivos WiFi utilizando um ESP32 como controlador principal. Ele é projetado para monitorar conexões de rede, controlar dispositivos conectados a relés e reiniciar automaticamente equipamentos em caso de falhas de conectividade. 

## Funcionalidades Principais

### Firmware ESP32
- **Controle de 4 Relés:** 
  - RELAY1: Controle do modem 4G.
  - RELAY2, RELAY3, RELAY4: Disponíveis para futuras implementações.
- **Monitoramento de Conexão WiFi Local:**
  - Verifica a conexão com o modem 4G.
  - Reinicia o modem automaticamente caso a conexão falhe.
- **Monitoramento de Conexão WiFi Externa:**
  - Realiza "ping" para o endereço `8.8.8.8` (Google DNS) para validar a conectividade externa.
  - Reinicia o modem caso as tentativas de conexão externa falhem múltiplas vezes.
- **Monitoramento da Rede Local:**
  - Detecta novos dispositivos conectados ao modem.

### Monitoramento e Controle do PC NUC
- Reinício remoto de um PC com o sistema operacional MX Linux 21, caso falhas de conectividade sejam detectadas.

## Requisitos de Hardware

- **ESP32** (placa ESP32-DOIT-DEVKIT-V1)
- **Módulo de Relé 4 canais**
- Modem 4G
- PC NUC com MX Linux 21

## Configuração do Firmware

O firmware do ESP32 está configurado utilizando o [PlatformIO](https://platformio.org/). 

### Parâmetros Configuráveis
- **Pinos dos Relés:**
  - RELAY1_PIN: 25
  - RELAY2_PIN: 32
  - RELAY3_PIN: 26
  - RELAY4_PIN: 33
- **Credenciais WiFi:**
  ```cpp
  const char* ssid = "xxx";
  const char* password = "xxx";
  ```
- **Conectividade Externa:**
  - Host de ping: `8.8.8.8`
  - Máximo de tentativas antes do reinício do modem: 3
  - Intervalo de verificação: 10 segundos
  - Tempo de reinício do modem: 5 segundos
  - Tempo de estabilização do modem: 60 segundos

### Arquivo `platformio.ini`

```ini
[env:esp32doit-devkit-v1]
platform = espressif32
board = esp32doit-devkit-v1
framework = arduino
monitor_speed = 115200
lib_deps = 
    marian-craciunescu/ESP32Ping
build_flags = 
    -D CORE_DEBUG_LEVEL=5
```

## Instalação

1. Clone o repositório:
   ```bash
   git clone https://github.com/SEU_USUARIO/smart-ruler.git
   ```

2. Abra o projeto no [PlatformIO IDE](https://platformio.org/).

3. Conecte o ESP32 ao seu computador.

4. Compile e envie o firmware para o ESP32:
   ```bash
   platformio run --target upload
   ```

5. Abra o monitor serial para visualizar os logs:
   ```bash
   platformio device monitor
   ```

## Uso

1. Certifique-se de que o ESP32 esteja conectado ao seu modem 4G.
2. O sistema monitorará automaticamente as conexões locais e externas.
3. Se houver falhas de conectividade, o ESP32 acionará os relés para reiniciar os dispositivos necessários.
4. O PC NUC será reiniciado automaticamente em caso de falhas detectadas.

## Logs de Depuração

O monitor serial fornece informações detalhadas sobre o status da conexão, incluindo tentativas de reconexão e reinicializações do modem. Certifique-se de que o `CORE_DEBUG_LEVEL` esteja configurado adequadamente no arquivo `platformio.ini` para maior detalhamento.

## Contribuição

Contribuições são bem-vindas! Por favor, abra um pull request ou issue no repositório para propor melhorias ou relatar problemas.

## Licença

Este projeto é licenciado sob a licença MIT. Consulte o arquivo `LICENSE` para mais informações.

---

**Nota:** Verifique os parâmetros no firmware para garantir que estejam configurados corretamente para o seu ambiente de rede.
