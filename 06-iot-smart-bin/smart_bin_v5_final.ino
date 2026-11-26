// IoT Smart Waste Bin - Iteration 5 (final)
// Arduino Uno + HC-SR04 ultrasonic sensor + SG90 servo
//
// Changes from the baseline, driven by user feedback:
//   Iteration 2: trigger distance 50 cm -> 40 cm
//   Iteration 3: lid-open time 3000 ms -> 5000 ms
//   Iteration 4: average up to 10 valid readings instead of 3
//   Iteration 5: serial logging, slower polling, bounded echo waits,
//                and rejection of invalid sensor readings

#include <Servo.h>

const int trigPin = 5;
const int echoPin = 6;
const int servoPin = 7;

const int closedAngle = 0;
const int openAngle = 150;
const int triggerDistanceCm = 40;
const int readingsPerSample = 10;
const unsigned long echoTimeoutUs = 30000UL;

Servo lidServo;

bool measureDistanceCm(int &distanceCm) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  const unsigned long durationUs = pulseIn(echoPin, HIGH, echoTimeoutUs);
  if (durationUs == 0) {
    return false; // No echo before the timeout.
  }

  distanceCm = (int)(durationUs * 0.0343 / 2.0);
  return distanceCm >= 2 && distanceCm <= 400;
}

bool getAverageDistanceCm(int &averageDistanceCm) {
  long totalDistanceCm = 0;
  int validReadings = 0;

  for (int i = 0; i < readingsPerSample; i++) {
    int distanceCm = 0;
    if (measureDistanceCm(distanceCm)) {
      totalDistanceCm += distanceCm;
      validReadings++;
    }
    delay(10);
  }

  if (validReadings == 0) {
    return false;
  }

  averageDistanceCm = totalDistanceCm / validReadings;
  return true;
}

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  digitalWrite(trigPin, LOW);

  lidServo.attach(servoPin);
  lidServo.write(closedAngle);
  delay(300);
  lidServo.detach();
}

void loop() {
  int distanceCm = 0;
  if (!getAverageDistanceCm(distanceCm)) {
    Serial.println("Distance: no valid echo; lid unchanged");
    delay(200);
    return;
  }

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.print(" cm | Trigger: ");
  Serial.println(distanceCm < triggerDistanceCm ? "YES" : "NO");

  if (distanceCm < triggerDistanceCm) {
    lidServo.attach(servoPin);
    lidServo.write(openAngle);
    delay(5000);
    lidServo.write(closedAngle);
    delay(300);
    lidServo.detach();
  }

  delay(80);
}
