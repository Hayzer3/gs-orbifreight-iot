#include <WiFi.h>
#include <WiFiClientSecure.h> 
#include <PubSubClient.h>
#include "DHTesp.h"
#include <LiquidCrystal_I2C.h>

const int pinoDHT = 15;
const int pinoLedR = 13;
const int pinoLedG = 12;
const int pinoLedB = 14;
const int pinoBuzzer = 27;

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "f64db21019354f1b904f3473c8390e58.s1.eu.hivemq.cloud"; 
const int mqtt_port = 8883; 
const char* mqtt_user = "lucas1234";
const char* mqtt_pass = "Nocarrot215!";
const char* topico_telemetria = "fiap/orbifreight/telemetria";

const int CARGA_ID = 10; 

DHTesp dht;
LiquidCrystal_I2C lcd(0x27, 16, 2);

WiFiClientSecure espClient;
PubSubClient client(espClient);

void corLed(int r, int g, int b) {
  analogWrite(pinoLedR, r);
  analogWrite(pinoLedG, g);
  analogWrite(pinoLedB, b);
}

void reconectarMQTT() {
  while (!client.connected()) {
    Serial.print("Tentando conectar ao MQTT Privado...");
    String clientId = "Caminhao-OrbiFreight-" + String(random(0, 1000));
    
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println(" Conectado ao Broker MQTT com TLS!");
    } else {
      Serial.print(" Falha, rc=");
      Serial.print(client.state());
      Serial.println(" Tentando de novo em 5s...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(pinoLedR, OUTPUT);
  pinMode(pinoLedG, OUTPUT);
  pinMode(pinoLedB, OUTPUT);
  pinMode(pinoBuzzer, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.print("OrbiFreight IoT");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi conectado!");

  espClient.setInsecure();

  dht.setup(pinoDHT, DHTesp::DHT22);
  
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconectarMQTT();
  }
  client.loop(); 

  TempAndHumidity dados = dht.getTempAndHumidity();
  if (dht.getStatus() != 0) {
    Serial.println("Erro no DHT22");
    delay(2000);
    return;
  }

  float temperatura = dados.temperature;
  float umidade = dados.humidity;
  String nivelRisco = "BAIXO";

  if (temperatura > 8.0 || temperatura < 2.0) {
    nivelRisco = "CRITICO";
    corLed(255, 0, 0);
    tone(pinoBuzzer, 800, 200);
  } else if (temperatura >= 7.0 || temperatura <= 3.0) {
    nivelRisco = "MEDIO";
    corLed(255, 255, 0);
    noTone(pinoBuzzer);
  } else {
    nivelRisco = "BAIXO";
    corLed(0, 255, 0);
    noTone(pinoBuzzer);
  }

  lcd.clear();
  lcd.print("T:" + String(temperatura, 1) + "C U:" + String(umidade, 0) + "%");
  lcd.setCursor(0, 1);
  lcd.print("Risco: " + nivelRisco);

  String payload = "{\"cargaId\":" + String(CARGA_ID) + ",\"temperatura\":" + String(temperatura, 2) + 
                   ",\"umidade\":" + String(umidade, 2) + 
                   ",\"risco\":\"" + nivelRisco + "\"}";
                   
  client.publish(topico_telemetria, payload.c_str());
  
  Serial.println("--- Mensagem Publicada Segura ---");
  Serial.println(payload);

  delay(5000); 
}