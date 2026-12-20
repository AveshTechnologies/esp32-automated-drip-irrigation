/*
 * ESP32 Automated Drip Irrigation with Flow Metering & Rain-Skip Hook
 * Open-Source Starter Firmware by Avesh Technologies (https://aveshtech.in)
 * Hardware Kit: https://aveshtech.in/projects/iot-automated-drip-irrigation-weather-forecast/
 */

#include <WiFi.h>
#include <HTTPClient.h>

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

#define SOIL_PIN_1  34
#define SOIL_PIN_2  35
#define FLOW_PIN    27
#define VALVE_RELAY 26

// Calibrate with your probes (12-bit ESP32 ADC: 0..4095)
const int DRY_VAL = 3100;
const int WET_VAL = 1350;
const int DRY_THRESHOLD_PCT = 35;
const int WET_STOP_PCT      = 65;

volatile uint32_t flowPulses = 0;
bool valveOpen = false;
float totalLiters = 0.0f;

void IRAM_ATTR onFlowPulse() {
  flowPulses++;
}

int readMoisturePercent(uint8_t pin) {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(pin);
    delay(5);
  }
  int avg = sum / 10;
  int pct = map(avg, DRY_VAL, WET_VAL, 0, 100);
  return constrain(pct, 0, 100);
}

// Placeholder hook: integrate Open-Meteo or OpenWeatherMap JSON response here
bool isRainForecasted() {
  if (WiFi.status() != WL_CONNECTED) return false;
  // Return true if precipitation_probability > 60% in next 3 hours
  return false;
}

void setValve(bool open) {
  valveOpen = open;
  digitalWrite(VALVE_RELAY, open ? LOW : HIGH); // Active-LOW relay
}

void setup() {
  Serial.begin(115200);
  pinMode(VALVE_RELAY, OUTPUT);
  setValve(false);

  pinMode(FLOW_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(FLOW_PIN), onFlowPulse, RISING);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.println("Avesh Tech Smart Drip Controller Ready.");
}

void loop() {
  int m1 = readMoisturePercent(SOIL_PIN_1);
  int m2 = readMoisturePercent(SOIL_PIN_2);
  int avgMoisture = (m1 + m2) / 2;

  noInterrupts();
  uint32_t pulses = flowPulses;
  flowPulses = 0;
  interrupts();

  // YF-S201 calibration: ~450 pulses per liter
  float litersStep = pulses / 450.0f;
  totalLiters += litersStep;

  bool rainSoon = isRainForecasted();

  if (!valveOpen && avgMoisture < DRY_THRESHOLD_PCT && !rainSoon) {
    setValve(true);
    Serial.println("Soil dry & clear sky -> OPENING 12V solenoid valve.");
  } else if (valveOpen && (avgMoisture >= WET_STOP_PCT || rainSoon)) {
    setValve(false);
    Serial.println("Target moisture reached or rain incoming -> CLOSING valve.");
  }

  Serial.printf("Soil1: %d%% | Soil2: %d%% | Avg: %d%% | Valve: %s | Dispensed: %.2f L\n",
                m1, m2, avgMoisture, valveOpen ? "OPEN" : "CLOSED", totalLiters);

  delay(2000);
}
