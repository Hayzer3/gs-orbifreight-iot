# OrbiFreight - Modulo IoT & Edge Computing

Este repositorio contem o codigo-fonte e a documentacao do subsistema de IoT da plataforma **OrbiFreight**. O sistema foi projetado para monitorar em tempo real as condicoes climaticas de cargas refrigeradas sensiveis, como vacinas e laticinios, durante o transporte rodoviario.

## Inspiracao Aeroespacial & Resiliencia

O coracao da arquitetura de telemetria foi inspirado nos protocolos de comunicacao e sobrevivencia das futuras missoes espaciais a **Marte**.

Em cenarios espaciais, a latencia e alta e a queda de conexao e uma certeza. Trouxemos essa realidade para as rodovias brasileiras: em vez de depender de requisicoes HTTP diretas, que falham e perdem dados quando o caminhao passa por zonas sem sinal 4G, implementamos **Edge Computing (Computacao de Borda)**.

Com isso, o caminhao toma decisoes locais imediatas e utiliza o protocolo **MQTT** para trafegar pacotes leves de forma assincrona e altamente resiliente.

---

## Arquitetura do Fluxo de Dados

1. **Coleta e Decisao Local (Borda):** o ESP32 le os dados do sensor, atualiza o display LCD e gerencia os atuadores, como LED RGB e buzzer.
2. **Transmissao Blindada (Broker):** os dados sao publicados via **MQTT com criptografia TLS/SSL**, utilizando a porta `8883`, em um cluster privado no HiveMQ Cloud.
3. **Integracao (Middleware):** o **Node-RED** atua como assinante (*subscriber*) do topico, consome o payload bruto, transforma em JSON e despacha para o ecossistema backend.
4. **Persistencia (Back-end):** a API **Java Spring Boot** valida as regras de negocio e persiste os dados na base corporativa **Oracle**.

---

## Mapeamento de Hardware (ESP32)

O circuito foi montado e simulado na plataforma Wokwi com os seguintes componentes e pinagens:

| Componente | Tipo | Pino ESP32 | Funcao |
| :--- | :--- | :--- | :--- |
| **DHT22** | Sensor | `D15` | Leitura de temperatura e umidade |
| **LED RGB (Red)** | Atuador | `D13` | Indicador visual de risco critico |
| **LED RGB (Green)** | Atuador | `D12` | Indicador visual de risco baixo/seguro |
| **LED RGB (Blue)** | Atuador | `D14` | Indicador visual auxiliar |
| **Buzzer Ativo** | Atuador | `D27` | Alarme sonoro de violacao termica |
| **Display LCD 16x2** | Display | `I2C (SDA/SCL)` | Feedback em tempo real para o motorista |

---

## Dependencias de Firmware (`libraries.txt`)

Para que o simulador Wokwi compile o codigo do microcontrolador corretamente e reconheca todas as classes utilizadas, inclua um arquivo chamado `libraries.txt` na raiz do projeto de hardware com a seguinte listagem:

```text
# Wokwi Library List
# See https://docs.wokwi.com/guides/libraries

DHT sensor library for ESPx
LiquidCrystal I2C
PubSubClient
DHT sensor library
```

---

## Estrutura do Payload JSON (Telemetria)

As mensagens publicadas no topico `fiap/orbifreight/telemetria` seguem a tipagem esperada pelos DTOs do ecossistema backend:

```json
{
  "cargaId": 4,
  "temperatura": 26.70,
  "umidade": 40.00,
  "risco": "CRITICO"
}
```

---

## Configuracao do Ambiente

Para replicar o ecossistema de homologacao e garantir o trafego seguro dos dados, siga as diretrizes abaixo.

### 1. Simulador de Borda (Wokwi)

**Criptografia de camada:** e obrigatorio o uso da biblioteca abaixo para habilitar a pilha de seguranca SSL/TLS:

```cpp
#include <WiFiClientSecure.h>
```

**Handshake otimizado:** devido as limitacoes de processamento do ESP32 simulado, utilize o metodo abaixo no `setup()`:

```cpp
espClient.setInsecure();
```

Esse metodo permite a criptografia dos pacotes sem a necessidade de carregar uma cadeia rigida de certificados locais.

**Autenticacao de hardware:** as variaveis globais `mqtt_user` e `mqtt_pass` devem coincidir rigorosamente com as credenciais geradas em **Credentials Management** no painel do HiveMQ Cloud.

### 2. Middleware (Node-RED)

**Conexao segura:** o no de entrada MQTT, **MQTT In**, deve operar obrigatoriamente na porta `8883` com a flag **Usar TLS** ativada.

**Consistencia de midia (Java Integration):** para evitar falhas criticas de payload, como `HttpMediaTypeNotSupportedException` no Spring Boot, insira um no de funcao injetando o cabecalho correto antes do no de requisicao HTTP:

```javascript
msg.headers = {
  "Content-Type": "application/json"
};

return msg;
```

---

## Resumo Tecnico

| Camada | Tecnologia | Responsabilidade |
| :--- | :--- | :--- |
| Borda | ESP32 + DHT22 | Coleta de temperatura e umidade |
| Comunicacao | MQTT + TLS/SSL | Envio seguro e resiliente da telemetria |
| Broker | HiveMQ Cloud | Recebimento e distribuicao das mensagens |
| Middleware | Node-RED | Transformacao e encaminhamento do payload |
| Backend | Java Spring Boot | Validacao de regras de negocio |
| Banco de Dados | Oracle | Persistencia dos dados corporativos |

