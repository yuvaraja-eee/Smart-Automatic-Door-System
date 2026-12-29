/*
  Smart Automatic Door System
  Controller : Arduino Uno R3
  Sensor     : HC-SR04 ultrasonic distance sensor
  Actuator   : SG90 servo motor

  Pin connections (from the project presentation):
    HC-SR04 TRIG  -> Arduino D11
    HC-SR04 ECHO  -> Arduino D12
    SG90 signal   -> Arduino D9
    HC-SR04 VCC   -> 5V
    HC-SR04 GND   -> GND
    SG90 VCC      -> 5V (use a suitable external 5V supply if needed)
    SG90 GND      -> GND (common ground is required)

  Optional buzzer:
    BUZZER_PIN below is set to D8. Connect the buzzer only if your
    actual Tinkercad wiring uses D8; otherwise change this pin or
    set USE_BUZZER to false.
*/

#include <Servo.h>

// ---------------- Pin configuration ----------------
const byte TRIG_PIN   = 11;
const byte ECHO_PIN   = 12;
const byte SERVO_PIN  = 9;
const byte BUZZER_PIN = 8;  // Optional; verify against your circuit

const bool USE_BUZZER = true;

// ---------------- Project settings ----------------
const float DETECTION_DISTANCE_CM = 20.0;
const unsigned long DOOR_OPEN_TIME_MS = 4000;
const unsigned long SENSOR_INTERVAL_MS = 60;
const unsigned long ECHO_TIMEOUT_US = 30000UL;

const int DOOR_CLOSED_ANGLE = 0;
const int DOOR_OPEN_ANGLE   = 90;

Servo doorServo;

bool doorIsOpen = false;
unsigned long lastDetectionTime = 0;
unsigned long lastSensorReadTime = 0;

// Read distance in centimetres. Returns -1 if no valid echo is received.
float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

  if (duration == 0) {
    return -1.0;  // Timeout: no valid echo
  }

  // Speed of sound is approximately 0.0343 cm per microsecond.
  // Divide by 2 because the sound travels to the object and back.
  return (duration * 0.0343f) / 2.0f;
}

void setBuzzer(bool enabled) {
  if (USE_BUZZER) {
    digitalWrite(BUZZER_PIN, enabled ? HIGH : LOW);
  }
}

void openDoor() {
  if (!doorIsOpen) {
    doorServo.write(DOOR_OPEN_ANGLE);
    doorIsOpen = true;
    Serial.println(F("Person detected: door OPEN"));

    // Brief alert when the door opens.
    if (USE_BUZZER) {
      setBuzzer(true);
      delay(100);
      setBuzzer(false);
    }
  }
}

void closeDoor() {
  if (doorIsOpen) {
    doorServo.write(DOOR_CLOSED_ANGLE);
    doorIsOpen = false;
    Serial.println(F("Area clear: door CLOSED"));
  }
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  if (USE_BUZZER) {
    pinMode(BUZZER_PIN, OUTPUT);
    setBuzzer(false);
  }

  doorServo.attach(SERVO_PIN);
  doorServo.write(DOOR_CLOSED_ANGLE);

  Serial.begin(9600);
  Serial.println(F("Smart Automatic Door System started"));
  Serial.println(F("Detection threshold: 20 cm"));
}

void loop() {
  const unsigned long currentTime = millis();

  // Read the ultrasonic sensor at regular intervals.
  if (currentTime - lastSensorReadTime >= SENSOR_INTERVAL_MS) {
    lastSensorReadTime = currentTime;

    float distanceCm = readDistanceCm();

    if (distanceCm > 0.0f) {
      Serial.print(F("Distance: "));
      Serial.print(distanceCm, 1);
      Serial.println(F(" cm"));

      if (distanceCm <= DETECTION_DISTANCE_CM) {
        lastDetectionTime = millis();
        openDoor();
      }
    }
  }

  // Close the door four seconds after the most recent detection.
  // A person remaining within the detection zone resets the timer.
  if (doorIsOpen && (millis() - lastDetectionTime >= DOOR_OPEN_TIME_MS)) {
    closeDoor();
  }
}
