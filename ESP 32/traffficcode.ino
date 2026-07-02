
  #include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>  // ArduinoJson v6.x

// Wi-Fi credentials
const char* ssid = "indhu";
const char* password = "123455678";

WebServer server(80);

// Signal 1 pins
int red1 = 23, yellow1 = 22, green1 = 21;
// Signal 2 pins
int red2 = 19, yellow2 = 18, green2 = 5;

bool overrideMode = false;
int overrideSignal = 0;

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  pinMode(red1, OUTPUT);
  pinMode(yellow1, OUTPUT);
  pinMode(green1, OUTPUT);
  pinMode(red2, OUTPUT);
  pinMode(yellow2, OUTPUT);
  pinMode(green2, OUTPUT);

  server.on("/control", HTTP_POST, []() {
    if (server.hasArg("plain")) {
      String body = server.arg("plain");
      StaticJsonDocument<200> doc;
      DeserializationError error = deserializeJson(doc, body);

      if (!error) {
        int signal = doc["signal"];
        String action = doc["action"];

        if (action == "green") {
          overrideMode = true;
          overrideSignal = signal;
          ambulanceCycle(signal);
          server.send(200, "application/json", "{\"status\":\"OK - Green override\"}");
        } else if (action == "restore") {
          overrideMode = false;
          server.send(200, "application/json", "{\"status\":\"OK - Restored\"}");
        } else {
          server.send(400, "application/json", "{\"error\":\"Unknown action\"}");
        }
      } else {
        server.send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
      }
    }
  });

  server.begin();
}

void loop() {
  server.handleClient();

  if (!overrideMode) {
    normalCycle();
  }
}

// Normal traffic cycle with Red → Red+Yellow → Green
void normalCycle() {
  // --- Signal 1 Green, Signal 2 Red ---
  digitalWrite(red1, LOW);
  digitalWrite(yellow1, LOW);
  digitalWrite(green1, HIGH);

  digitalWrite(red2, HIGH);
  digitalWrite(yellow2, LOW);
  digitalWrite(green2, LOW);
  Serial.println("Signal 1 GREEN, Signal 2 RED");
  delay(5000);

  // --- Signal 1 Yellow ---
  digitalWrite(green1, LOW);
  digitalWrite(yellow1, HIGH);
  Serial.println("Signal 1 YELLOW");
  delay(2000);
  digitalWrite(yellow1, LOW);
  digitalWrite(red1, HIGH);

  // --- Signal 2 Red+Yellow (prepare to Green) ---
  digitalWrite(red2, HIGH);
  digitalWrite(yellow2, HIGH);
  Serial.println("Signal 2 RED+YELLOW");
  delay(2000);

  // --- Signal 2 Green, Signal 1 Red ---
  digitalWrite(red2, LOW);
  digitalWrite(yellow2, LOW);
  digitalWrite(green2, HIGH);

  digitalWrite(red1, HIGH);
  digitalWrite(yellow1, LOW);
  digitalWrite(green1, LOW);
  Serial.println("Signal 2 GREEN, Signal 1 RED");
  delay(5000);

  // --- Signal 2 Yellow ---
  digitalWrite(green2, LOW);
  digitalWrite(yellow2, HIGH);
  Serial.println("Signal 2 YELLOW");
  delay(2000);
  digitalWrite(yellow2, LOW);
  digitalWrite(red2, HIGH);

  // --- Signal 1 Red+Yellow (prepare to Green) ---
  digitalWrite(red1, HIGH);
  digitalWrite(yellow1, HIGH);
  Serial.println("Signal 1 RED+YELLOW");
  delay(2000);
}

// Ambulance override
void ambulanceCycle(int signalID) {
  if (signalID == 1) {
    digitalWrite(red1, LOW);
    digitalWrite(yellow1, HIGH);
    delay(2000);
    digitalWrite(yellow1, LOW);
    digitalWrite(green1, HIGH);

    digitalWrite(green2, LOW);
    digitalWrite(yellow2, LOW);
    digitalWrite(red2, HIGH);
    Serial.println("Ambulance override: Signal 1 GREEN");
  } else if (signalID == 2) {
    digitalWrite(red2, LOW);
    digitalWrite(yellow2, HIGH);
    delay(2000);
    digitalWrite(yellow2, LOW);
    digitalWrite(green2, HIGH);

    digitalWrite(green1, LOW);
    digitalWrite(yellow1, LOW);
    digitalWrite(red1, HIGH);
    Serial.println("Ambulance override: Signal 2 GREEN");
  }
}
