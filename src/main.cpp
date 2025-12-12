#include <WiFi.h>
#include <PubSubClient.h>
#include <ESP32Servo.h>

// --- Protótipos das Funções (Isso resolve o erro no PlatformIO) ---
void setup_wifi();
void callback(char* topic, byte* payload, unsigned int length);
void reconnect();

// --- Configurações ---
const char* ssid = "SENAI IoT";
const char* password = "Senai@IoT";
const char* mqtt_server = "broker.hivemq.com";
const char* topic = "esp32/comando/formas";

WiFiClient espClient;
PubSubClient client(espClient);
Servo meuServo;
const int servoPin = 12;

void setup() {
  Serial.begin(115200);
  meuServo.attach(servoPin);
  meuServo.write(90);

  setup_wifi(); // Agora o compilador já sabe que essa função existe
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback); // Agora o compilador reconhece o callback
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}

// --- Implementação das Funções ---

void setup_wifi() {
  delay(10);
  Serial.print("Conectando em ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi conectado!");
}

void callback(char* topic, byte* payload, unsigned int length) {
  // 1. Converte o payload para String
  String msg = "";
  for (int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }

  Serial.println("-----------------------");
  Serial.print("Comando recebido: ");
  Serial.println(msg);

  // 2. Lógica de movimento com retorno automático
  if (msg == "Erro") {
    Serial.println("Indo para ESQUERDA (0°)...");
    meuServo.write(0); 
    
    delay(1000); // Aguarda 1 segundo na posição
    
    Serial.println("Retornando ao CENTRO (90°)");
    meuServo.write(90); 
  } 
  else if (msg == "Circulo" || msg == "Quadrado" || msg == "Triangulo") {
    Serial.println("Indo para DIREITA (180°)...");
    meuServo.write(180);
    
    delay(1000); // Aguarda 1 segundo na posição
    
    Serial.println("Retornando ao CENTRO (90°)");
    meuServo.write(90);
  } 
  else {
    Serial.println("Comando não reconhecido.");
  }
  Serial.println("-----------------------");
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect("ESP32_Client_Logic")) {
      client.subscribe(topic);
    } else {
      delay(5000);
    }
  }
}