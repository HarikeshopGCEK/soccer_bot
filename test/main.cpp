#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

#define WIFI_SSID "ESP8266-Bot"
#define WIFI_PASSWORD "12345678"

// Motor pin definitions (NodeMCU D1-D8)
#define LMOTOR1_IN1 D1
#define LMOTOR1_IN2 D2
#define LMOTOR2_IN1 D3
#define LMOTOR2_IN2 D4
#define RMOTOR1_IN1 D5
#define RMOTOR1_IN2 D6
#define RMOTOR2_IN1 D7
#define RMOTOR2_IN2 D8

ESP8266WebServer server(80);

String htmlPage = R"(
<!DOCTYPE html>
<html>
<head>
  <title>ESP8266 Bot Control</title>
  <meta name='viewport' content='width=device-width, initial-scale=1'>
  <style>
    body { font-family: Arial; margin: 40px; }
    button, input[type=range] { margin: 10px; padding: 10px; }
  </style>
</head>
<body>
  <h2>Bot Motor Control</h2>
  <div>
    <h3>Left Motor 1</h3>
    <button onclick="fetch('/motor?m=LM1&cmd=fwd')">Forward</button>
    <button onclick="fetch('/motor?m=LM1&cmd=rev')">Reverse</button>
    <button onclick="fetch('/motor?m=LM1&cmd=stop')">Stop</button>
  </div>
  <div>
    <h3>Left Motor 2</h3>
    <button onclick="fetch('/motor?m=LM2&cmd=fwd')">Forward</button>
    <button onclick="fetch('/motor?m=LM2&cmd=rev')">Reverse</button>
    <button onclick="fetch('/motor?m=LM2&cmd=stop')">Stop</button>
  </div>
  <div>
    <h3>Right Motor 1</h3>
    <button onclick="fetch('/motor?m=RM1&cmd=fwd')">Forward</button>
    <button onclick="fetch('/motor?m=RM1&cmd=rev')">Reverse</button>
    <button onclick="fetch('/motor?m=RM1&cmd=stop')">Stop</button>
  </div>
  <div>
    <h3>Right Motor 2</h3>
    <button onclick="fetch('/motor?m=RM2&cmd=fwd')">Forward</button>
    <button onclick="fetch('/motor?m=RM2&cmd=rev')">Reverse</button>
    <button onclick="fetch('/motor?m=RM2&cmd=stop')">Stop</button>
  </div>
</body>
</html>
)";

void handleRoot() {
  server.send(200, "text/html", htmlPage);
}

void setMotor(const String& motor, const String& cmd) {
  // Example: control the pins for each motor
  if (motor == "LM1") {
    if (cmd == "fwd") {
      digitalWrite(LMOTOR1_IN1, HIGH);
      digitalWrite(LMOTOR1_IN2, LOW);
    } else if (cmd == "rev") {
      digitalWrite(LMOTOR1_IN1, LOW);
      digitalWrite(LMOTOR1_IN2, HIGH);
    } else {
      digitalWrite(LMOTOR1_IN1, LOW);
      digitalWrite(LMOTOR1_IN2, LOW);
    }
  } else if (motor == "LM2") {
    if (cmd == "fwd") {
      digitalWrite(LMOTOR2_IN1, HIGH);
      digitalWrite(LMOTOR2_IN2, LOW);
    } else if (cmd == "rev") {
      digitalWrite(LMOTOR2_IN1, LOW);
      digitalWrite(LMOTOR2_IN2, HIGH);
    } else {
      digitalWrite(LMOTOR2_IN1, LOW);
      digitalWrite(LMOTOR2_IN2, LOW);
    }
  } else if (motor == "RM1") {
    if (cmd == "fwd") {
      digitalWrite(RMOTOR1_IN1, HIGH);
      digitalWrite(RMOTOR1_IN2, LOW);
    } else if (cmd == "rev") {
      digitalWrite(RMOTOR1_IN1, LOW);
      digitalWrite(RMOTOR1_IN2, HIGH);
    } else {
      digitalWrite(RMOTOR1_IN1, LOW);
      digitalWrite(RMOTOR1_IN2, LOW);
    }
  } else if (motor == "RM2") {
    if (cmd == "fwd") {
      digitalWrite(RMOTOR2_IN1, HIGH);
      digitalWrite(RMOTOR2_IN2, LOW);
    } else if (cmd == "rev") {
      digitalWrite(RMOTOR2_IN1, LOW);
      digitalWrite(RMOTOR2_IN2, HIGH);
    } else {
      digitalWrite(RMOTOR2_IN1, LOW);
      digitalWrite(RMOTOR2_IN2, LOW);
    }
  }
}

void handleMotor() {
  String m = server.arg("m");
  String cmd = server.arg("cmd");
  setMotor(m, cmd);
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);
  WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
  pinMode(LMOTOR1_IN1, OUTPUT);
  pinMode(LMOTOR1_IN2, OUTPUT);
  pinMode(LMOTOR2_IN1, OUTPUT);
  pinMode(LMOTOR2_IN2, OUTPUT);
  pinMode(RMOTOR1_IN1, OUTPUT);
  pinMode(RMOTOR1_IN2, OUTPUT);
  pinMode(RMOTOR2_IN1, OUTPUT);
  pinMode(RMOTOR2_IN2, OUTPUT);
  server.on("/", handleRoot);
  server.on("/motor", handleMotor);
  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
} 