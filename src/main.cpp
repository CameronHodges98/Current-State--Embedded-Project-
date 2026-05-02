#include <Arduino.h>

const int SENSOR_PIN = A0;
const int LED_PIN = 13;

const int WARNING_THRESHOLD = 600;
const int CRITICAL_THRESHOLD = 850;

const int INTERVAL = 300;

enum SystemState {
    NORMAL,
    WARNING,
    CRITICAL
};

SystemState currentState = NORMAL;

SystemState determineState(int value) {
  if (value >= CRITICAL_THRESHOLD) return CRITICAL;
  if (value >= WARNING_THRESHOLD) return WARNING;
  return NORMAL;
}

void handleState(SystemState state, int value) {
  Serial.print("Sensor: ");
  Serial.print(value);
  Serial.print(" | State: ");

  switch(state) {
    case NORMAL:
      Serial.println("NORMAL");
      digitalWrite(LED_PIN, LOW);
      break;

    case WARNING:
      Serial.println("WARNING");
      digitalWrite(LED_PIN, HIGH);
      break;

    case CRITICAL:
      Serial.println("CRITICAL");
      digitalWrite(LED_PIN, HIGH);
      break;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
}

unsigned long lastReadTime = 0;

void loop() {
  int sensorValue = analogRead(A0);

  currentState = determineState(sensorValue);

  handleState( currentState, sensorValue);

  //Real time monitoring
  unsigned long now = millis();

  if (now - lastReadTime >= INTERVAL) {
    lastReadTime = now;

    int sensorValue = analogRead(SENSOR_PIN);

    currentState = determineState(sensorValue);

    handleState(currentState, sensorValue);
  }
}
