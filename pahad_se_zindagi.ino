/*
 * ============================================================
 *   PAHAD SE ZINDAGI
 *   IoT-Based Flood & Landslide Early Warning System
 *   ESP32 - Sensor Reader + Web Server + LED Control
 * ============================================================
 *  Soil Moisture Sensor  → GPIO 21 (AO)
 *  HC-SR04 TRIG          → GPIO 18
 *  HC-SR04 ECHO          → GPIO 5
 *  LED                   → GPIO 2 (built-in) / change to desired pin
 * ============================================================
 */

#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>

// ─── WiFi Credentials ────────────────────────────────────────
const char* ssid     = "Saumya";
const char* password = "123456789";

// ─── Pin Definitions ─────────────────────────────────────────
#define SOIL_SENSOR_PIN   21    // Analog pin for soil moisture
#define TRIG_PIN          18    // Ultrasonic trigger
#define ECHO_PIN           5    // Ultrasonic echo
#define LED_PIN            2    // Onboard LED (change if external)

// ─── Thresholds ───────────────────────────────────────────────
// Soil moisture: raw ADC value (0–4095). Higher = wetter.
#define SOIL_MEDIUM_THRESHOLD  2000
#define SOIL_HIGH_THRESHOLD    3000

// Water distance in cm. Lower = water is closer = more dangerous.
#define WATER_MEDIUM_THRESHOLD 30   // cm
#define WATER_HIGH_THRESHOLD   15   // cm

// ─── Web Server ───────────────────────────────────────────────
WebServer server(80);

// ─── Global Sensor State ──────────────────────────────────────
int   soilRaw      = 0;
float soilPercent  = 0.0;
float waterDistCm  = 0.0;
String riskLevel   = "SAFE";
int   riskScore    = 0;   // 0=SAFE, 1=MEDIUM, 2=HIGH

// ─── Helper: Read HC-SR04 Distance ────────────────────────────
float readUltrasonic() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  if (duration == 0) return 999.0; // no echo → far away / safe

  float distanceCm = (duration * 0.0343) / 2.0;
  return distanceCm;
}

// ─── Helper: Classify Risk ────────────────────────────────────
void classifyRisk() {
  bool soilMedium  = (soilRaw >= SOIL_MEDIUM_THRESHOLD);
  bool soilHigh    = (soilRaw >= SOIL_HIGH_THRESHOLD);
  bool waterMedium = (waterDistCm <= WATER_MEDIUM_THRESHOLD);
  bool waterHigh   = (waterDistCm <= WATER_HIGH_THRESHOLD);

  if (soilHigh || waterHigh) {
    riskLevel = "HIGH";
    riskScore = 2;
  } else if (soilMedium || waterMedium) {
    riskLevel = "MEDIUM";
    riskScore = 1;
  } else {
    riskLevel = "SAFE";
    riskScore = 0;
  }
}

// ─── Helper: LED Control ──────────────────────────────────────
void updateLED() {
  // Simple blink pattern based on risk
  if (riskScore == 0) {
    digitalWrite(LED_PIN, LOW);   // Off when safe
  } else if (riskScore == 1) {
    // Slow blink for medium
    digitalWrite(LED_PIN, (millis() / 800) % 2);
  } else {
    // Fast blink for high risk
    digitalWrite(LED_PIN, (millis() / 200) % 2);
  }
}

// ─── HTTP Handlers ────────────────────────────────────────────

// GET /data → JSON sensor snapshot
void handleData() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Cache-Control", "no-cache");

  StaticJsonDocument<256> doc;
  doc["soil_raw"]      = soilRaw;
  doc["soil_percent"]  = soilPercent;
  doc["water_dist_cm"] = waterDistCm;
  doc["risk_level"]    = riskLevel;
  doc["risk_score"]    = riskScore;
  doc["uptime_ms"]     = millis();
  doc["timestamp"]     = millis() / 1000;

  String json;
  serializeJson(doc, json);
  server.send(200, "application/json", json);
}

// GET / → redirect info
void handleRoot() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "text/plain",
    "Pahad Se Zindagi - ESP32 Online\n"
    "Endpoints:\n"
    "  GET /data  -> JSON sensor data\n"
    "\nIP: " + WiFi.localIP().toString()
  );
}

// ─── Setup ────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  Serial.println("\n=============================");
  Serial.println("  PAHAD SE ZINDAGI  Booting");
  Serial.println("=============================");

  // Pin modes
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN,  OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Connect to WiFi
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[OK] WiFi Connected!");
    Serial.print("     IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n[ERR] WiFi Failed. Running offline.");
  }

  // Register routes
  server.on("/",     handleRoot);
  server.on("/data", handleData);
  server.begin();

  Serial.println("[OK] Web server started.");
  Serial.println("     Open dashboard HTML and enter IP above.");
}

// ─── Loop ─────────────────────────────────────────────────────
void loop() {
  // 1. Read soil moisture
  soilRaw     = analogRead(SOIL_SENSOR_PIN);
  soilPercent = map(soilRaw, 0, 4095, 0, 100); // 0% dry → 100% saturated

  // 2. Read ultrasonic distance
  waterDistCm = readUltrasonic();

  // 3. Classify risk
  classifyRisk();

  // 4. Update LED
  updateLED();

  // 5. Handle HTTP requests
  server.handleClient();

  // 6. Serial debug every 2 seconds
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 2000) {
    lastPrint = millis();
    Serial.printf("[SENSOR] Soil: %d (%.1f%%) | Water: %.1f cm | Risk: %s\n",
                  soilRaw, soilPercent, waterDistCm, riskLevel.c_str());
  }

  delay(10);
}
