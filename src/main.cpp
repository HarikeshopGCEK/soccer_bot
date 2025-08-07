#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// Motor pins
#define L1_IN1 D1
#define L1_IN2 D2
#define L2_IN1 D3
#define L2_IN2 D4
#define R1_IN1 D5
#define R1_IN2 D6
#define R2_IN1 D7
#define R2_IN2 D8

#define L1_PWM D9
#define L2_PWM D10
#define R1_PWM D11
#define R2_PWM D12

//Function Prototypes
void handleRoot();
void handleClient();
void moveForward();
void moveBackward();
void moveLeft();
void moveRight();
void stopBot();
// Create web server on port 80
ESP8266WebServer server(80);

void setup() {
  Serial.begin(115200);

  // Set motor pins as output
  pinMode(L1_IN1, OUTPUT);
  pinMode(L1_IN2, OUTPUT);
  pinMode(L2_IN1, OUTPUT);
  pinMode(L2_IN2, OUTPUT);
  pinMode(R1_IN1, OUTPUT);
  pinMode(R1_IN2, OUTPUT);
  pinMode(R2_IN1, OUTPUT);
  pinMode(R2_IN2, OUTPUT);

  // Start Access Point
  WiFi.softAP("Bot-1", "12345678");
  Serial.println("Access Point Started");
  Serial.println("IP address: ");
  Serial.println(WiFi.softAPIP());

  // Route for main page
  server.on("/", handleRoot);
  server.on("/forward", moveForward);
  server.on("/backward", moveBackward);
  server.on("/left", moveLeft);
  server.on("/right", moveRight);
  server.on("/stop", stopBot);

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}

// Movement Functions
void moveForward() {
  digitalWrite(L1_IN1, HIGH); digitalWrite(L1_IN2, LOW);
  digitalWrite(L2_IN1, HIGH); digitalWrite(L2_IN2, LOW);
  digitalWrite(R1_IN1, HIGH); digitalWrite(R1_IN2, LOW);
  digitalWrite(R2_IN1, HIGH); digitalWrite(R2_IN2, LOW);
  server.send(200, "text/html", "Moving Forward<br><a href='/'>Back</a>");
}

void moveBackward() {
  digitalWrite(L1_IN1, LOW); digitalWrite(L1_IN2, HIGH);
  digitalWrite(L2_IN1, LOW); digitalWrite(L2_IN2, HIGH);
  digitalWrite(R1_IN1, LOW); digitalWrite(R1_IN2, HIGH);
  digitalWrite(R2_IN1, LOW); digitalWrite(R2_IN2, HIGH);
  server.send(200, "text/html", "Moving Backward<br><a href='/'>Back</a>");
}

void moveLeft() {
  digitalWrite(L1_IN1, LOW); digitalWrite(L1_IN2, HIGH);
  digitalWrite(L2_IN1, HIGH); digitalWrite(L2_IN2, LOW);
  digitalWrite(R1_IN1, HIGH); digitalWrite(R1_IN2, LOW);
  digitalWrite(R2_IN1, HIGH); digitalWrite(R2_IN2, LOW);
  server.send(200, "text/html", "Turning Left<br><a href='/'>Back</a>");
}

void moveRight() {
  digitalWrite(L1_IN1, HIGH); digitalWrite(L1_IN2, LOW);
  digitalWrite(L2_IN1, LOW); digitalWrite(L2_IN2, HIGH);
  digitalWrite(R1_IN1, HIGH); digitalWrite(R1_IN2, LOW);
  digitalWrite(R2_IN1, HIGH); digitalWrite(R2_IN2, LOW);
  server.send(200, "text/html", "Turning Right<br><a href='/'>Back</a>");
}

void stopBot() {
  digitalWrite(L1_IN1, LOW); digitalWrite(L1_IN2, LOW);
  digitalWrite(L2_IN1, LOW); digitalWrite(L2_IN2, LOW);
  digitalWrite(R1_IN1, LOW); digitalWrite(R1_IN2, LOW);
  digitalWrite(R2_IN1, LOW); digitalWrite(R2_IN2, LOW);
  server.send(200, "text/html", "Stopped<br><a href='/'>Back</a>");
}

// Homepage
void handleRoot() {
  String page = "<h1>ESP8266 Bot Controller</h1>";
  page += "<a href='/forward'><button>Forward</button></a><br><br>";
  page += "<a href='/backward'><button>Backward</button></a><br><br>";
  page += "<a href='/left'><button>Left</button></a>";
  page += "<a href='/right'><button>Right</button></a><br><br>";
  page += "<a href='/stop'><button>Stop</button></a>";
  server.send(200, "text/html", page);
}
