# OrbiFreight - Edge Computing & IoT Telemetry

Repositório destinado à entrega de IoT (Edge Computing) para a Global Solution. O projeto OrbiFreight consiste em um ecossistema completo para o monitoramento de cargas sensíveis e prevenção de perdas financeiras no setor logístico.


## Resumo do Projeto IoT
Para garantir a resiliência dos dados em rodovias onde o sinal de internet oscila, a arquitetura da OrbiFreight não depende de requisições HTTP diretas do caminhão para o servidor. 

Utilizamos um **ESP32** simulado no Wokwi para coletar dados de temperatura (DHT22), fornecendo feedback visual e sonoro imediato ao motorista via display LCD, LEDs e Buzzer. Esses dados são publicados utilizando o protocolo padrão da indústria logística: **MQTT**, através de um broker público (HiveMQ).

Um middleware em **Node-RED** atua como ponte, assinando o tópico MQTT do caminhão e realizando o roteamento seguro (via POST HTTP) diretamente para nossa API corporativa desenvolvida em Java Spring Boot.

## Arquitetura de Comunicação
1. **Borda (Edge):** ESP32 + DHT22 
2. **Protocolo:** MQTT (PubSubClient)
3. **Broker:** HiveMQ (`broker.hivemq.com`)
4. **Tópico:** `fiap/orbifreight/telemetria`
5. **Middleware:** Node-RED
6. **Destino Final:** API Java (Spring Boot) persistindo em banco de dados Oracle.

## Arquivos deste Repositório
* `sketch.ino`: Código-fonte em C++ executado no microcontrolador ESP32.
* `diagram.json`: Estrutura de montagem dos fios e componentes para rodar a simulação no Wokwi.
* `nodered-flow.json`: Arquivo de exportação do fluxo do Node-RED para integração MQTT -> HTTP.

## Como Executar o Simulador
1. Acesse o projeto no Wokwi: [Colocar o link do seu projeto Wokwi aqui]
2. Dê o Play no simulador.
3. Altere o valor do sensor DHT22.
4. Caso a temperatura atinja limites críticos (ex: 24°C para vacinas), o painel LCD alertará, o LED vermelho acenderá e o Buzzer será ativado.
5. O JSON com o payload será enviado automaticamente via MQTT para o Node-RED.

##  Pitch e Demonstração
Assista ao nosso vídeo de apresentação da arquitetura e demonstração prática do hardware se comunicando em tempo real com o Front-end e Back-end:

🔗 **Link do Vídeo no YouTube:** [Coloque o link do seu vídeo aqui]

## Integrantes da Equipe

| RM | Nome Completo |
|----|---------------|
| 564434 | Eduarda Weiss Ventura |
| 565146 | Maria Gabriela Landim Severo |
| 559072 | Samara Porto Souza |
| 566503 | Lucas Nunes Soares |
| 566520 | Camily Vitoria Pereira Maciel |