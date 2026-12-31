#include <Servo.h>

Servo radarServo;

const int trigPin = 10;
const int echoPin = 11;
const int servoPin = 9;

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 25000);

  if (duration == 0) {
    return -1;
  }

  int distance = duration * 0.0343 / 2;
  return distance;
}

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  radarServo.attach(servoPin);
  radarServo.write(90);

  delay(1000);
}

void scanRadar(int angle) {
  radarServo.write(angle);
  delay(35);

  int distance = getDistance();

  Serial.print(angle);
  Serial.print(",");
  Serial.println(distance);
}

void loop() {
  for (int angle = 15; angle <= 165; angle++) {
    scanRadar(angle);
  }

  for (int angle = 165; angle >= 15; angle--) {
    scanRadar(angle);
  }
}
