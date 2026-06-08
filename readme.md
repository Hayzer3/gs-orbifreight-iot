# 🗺️ OrbiFreight - Módulo IoT & Edge Computing

Este repositório contém o código-fonte e a documentação do subsistema de IoT da plataforma **OrbiFreight**. O sistema foi projetado para monitorar em tempo real as condições climáticas de cargas refrigeradas sensíveis (como vacinas e laticínios) durante o transporte rodoviário.

## Inspiração Aeroespacial & Resiliência
O coração da nossa arquitetura de telemetria foi inspirado nos protocolos de comunicação e sobrevivência das futuras missões espaciais a **Marte**. 

Em cenários espaciais, a latência é alta e a queda de conexão é uma certeza. Trouxemos essa realidade para as rodovias brasileiras: em vez de depender de requisições HTTP diretas (que falham e perdem dados quando o caminhão passa por zonas sem sinal 4G), implementamos **Edge Computing (Computação de Borda)**. O caminhão toma decisões locais imediatas e utiliza o protocolo **MQTT** para trafegar pacotes leves de forma assíncrona e altamente resiliente.

---

## Arquitetura do Fluxo de Dados
1. **Coleta e Decisão Local (Borda):** O ESP32 lê os dados do sensor, atualiza o display LCD e gerencia os atuadores (LED RGB e Buzzer).
2. **Transmissão Blindada (Broker):** Os dados são publicados via **MQTT com criptografia TLS/SSL (Porta 8883)** em um cluster privado no HiveMQ Cloud.
3. **Integração (Middleware):** O **Node-RED** atua como assinante (*subscriber*) do tópico, consome o payload bruto, transforma em JSON e despacha para o ecossistema backend.
4. **Persistência (Back-end):** A API **Java Spring Boot** valida as regras de negócio e persiste os dados na base corporativa **Oracle**.

---

## Mapeamento de Hardware (ESP32)

O circuito foi montado e simulado na plataforma Wokwi com os seguintes componentes e pinagens:

| Componente | Tipo | Pino ESP32 | Função |
| :--- | :--- | :--- | :--- |
| **DHT22** | Sensor | `D15` | Leitura de Temperatura e Umidade |
| **LED RGB (Red)** | Atuador | `D13` | Indicador visual de Risco Crítico |
| **LED RGB (Green)** | Atuador | `D12` | Indicador visual de Risco Baixo (Seguro) |
| **LED RGB (Blue)** | Atuador | `D14` | Indicador visual auxiliar |
| **Buzzer Ativo** | Atuador | `D27` | Alarme sonoro de violação térmica |
| **Display LCD 16x2** | Display | `I2C (SDA/SCL)` | Feedback em tempo real para o motorista |

---

##  Estrutura do Payload JSON (Telemetria)

As mensagens publicadas no tópico `fiap/orbifreight/telemetria` seguem rigorosamente a tipagem esperada pelos DTOs do ecossistema backend:

```json
{
  "cargaId": 4,
  "temperatura": 26.70,
  "umidade": 40.00,
  "risco": "CRITICO"
}
```
## ⚙️ Configuração do Ambiente

Para replicar o ecossistema de homologação e garantir o tráfego seguro dos dados, siga as diretrizes de configuração abaixo:

### 1. Simulador de Borda (Wokwi)
* **Criptografia de Camada:** É obrigatório o uso da biblioteca `#include <WiFiClientSecure.h>` para habilitar a pilha de segurança SSL/TLS.
* **Handshake Otimizado:** Devido às limitações de processamento do ESP32 simulado, utilize o método `espClient.setInsecure();` no `setup()`. Isso permite a criptografia dos pacotes sem a necessidade de carregar uma cadeia rígida de certificados locais.
* **Autenticação de Hardware:** As variáveis globais `mqtt_user` e `mqtt_pass` devem coincidir rigorosamente com as credenciais de *Credentials Management* geradas no painel do HiveMQ Cloud.

### 2. Middleware (Node-RED)
* **Conexão Segura:** O nó de entrada MQTT (*MQTT In*) deve operar obrigatoriamente na porta `8883` com a flag **"Usar TLS"** ativada.
* **Consistência de Mídia (Java Integration):** Para evitar falhas críticas de payload (`HttpMediaTypeNotSupportedException`) no Spring Boot, insira um nó de função injetando a propriedade de cabeçalho correta antes do nó de requisição HTTP:

```javascript
msg.headers = {
    "Content-Type": "application/json"
};
return msg;
