#include <WiFi.h>
#include <HTTPClient.h>
#include "ThingSpeak.h"
#include <WebServer.h>

// WIFI
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ThingSpeak
unsigned long myChannelNumber = 3170575;
const char* myWriteAPIKey = "UASTQDFYEAYJNZB6";

// Pinos
const int POT_PIN = 35;   // Entrada do potenciômetro
const int LED_PIN = 5;    // Entrada do LED

// WebServer na porta 80
WebServer server(80);

// Cliente Wi-Fi para ThingSpeak
WiFiClient client;

// HTML simples para dashboard

String generateDashboardPage() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>Dashboard - Saúde do Funcionário</title>
  <meta charset="UTF-8" />
  <style>
    body { font-family: Arial; background: #f4f4f4; padding: 20px; }
    h1 { text-align: center; }
    .card {
      background: #fff;
      padding: 20px;
      margin: auto;
      width: 80%;
      box-shadow: 0 0 10px rgba(0,0,0,0.2);
    }
    iframe {
      width: 100%;
      height: 400px;
      border: none;
    }
  </style>
</head>
<body>

  <h1>Dashboard – Monitoramento de Saúde</h1>
  <div class="card">
    <h2>Batimentos Cardíacos (Simulados)</h2>
    <iframe src="https://thingspeak.com/channels/3170575/charts/1?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=60&type=line&update=15"></iframe>
  </div>

</body>
</html>
)rawliteral";

  html.replace("CHANNELID", String(myChannelNumber));
  return html;
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println("Conectando ao WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado ao WiFi!");
  Serial.print("IP local: ");
  Serial.println(WiFi.localIP());

  ThingSpeak.begin(client);

  // Rota do dashboard
  server.on("/", []() {
    server.send(200, "text/html", generateDashboardPage());
  });

  server.begin();
  Serial.println("Servidor Web iniciado!");
}

unsigned long lastSend = 0;

void loop() {
  server.handleClient();

  int analogValue = analogRead(POT_PIN);
  int bpm = map(analogValue, 0, 4095, 40, 180); // converte para bpm simulados

  // Liga o LED de alerta quando BPM alto
  digitalWrite(LED_PIN, bpm > 120 ? HIGH : LOW);

  Serial.print("BPM: ");
  Serial.println(bpm);

  // Envia para ThingSpeak a cada 20 segundos
  if (millis() - lastSend >= 7000) {
    lastSend = millis();

    Serial.println("Enviando para ThingSpeak...");

    ThingSpeak.setField(1, bpm);

    int status = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);

    if (status == 200) {
      Serial.println("Dados enviados com sucesso!");
    } else {
      Serial.print("Erro ao enviar: ");
      Serial.println(status);
    }
  }

  delay(200);
}
