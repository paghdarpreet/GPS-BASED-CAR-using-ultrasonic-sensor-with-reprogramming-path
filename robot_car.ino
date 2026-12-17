#include <Servo.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>

const int IN1 = 2, IN2 = 3;   // left motors
const int IN3 = 4, IN4 = 5;   // right motors
const int TRIG = A0, ECHO = A1;
const int SERVO_PIN = 10;
const int STOP_CM = 25;       // adjust after testing

Servo scanner;
SoftwareSerial gpsSerial(A2, A3);  // A2 = from GPS TX, A3 = to GPS RX
TinyGPSPlus gps;
unsigned long lastPrint = 0;

void drive(int a, int b, int c, int d) {
  digitalWrite(IN1, a); digitalWrite(IN2, b);
  digitalWrite(IN3, c); digitalWrite(IN4, d);
}
void forward()   { drive(HIGH, LOW, HIGH, LOW); }
void backward()  { drive(LOW, HIGH, LOW, HIGH); }
void turnLeft()  { drive(LOW, HIGH, HIGH, LOW); }
void turnRight() { drive(HIGH, LOW, LOW, HIGH); }
void stopCar()   { drive(LOW, LOW, LOW, LOW); }

long readCm() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long t = pulseIn(ECHO, HIGH, 30000);
  return t == 0 ? 400 : t / 58;  // no echo = path clear
}

long lookAt(int angle) {
  scanner.write(angle);
  delay(500);
  return readCm();
}

void readGps() {
  while (gpsSerial.available()) gps.encode(gpsSerial.read());
  if (millis() - lastPrint > 2000 && gps.location.isValid()) {
    lastPrint = millis();
    Serial.print(gps.location.lat(), 6);
    Serial.print(", ");
    Serial.println(gps.location.lng(), 6);
  }
}

void setup() {
  for (int p = IN1; p <= IN4; p++) pinMode(p, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  Serial.begin(9600);
  gpsSerial.begin(9600);
  scanner.attach(SERVO_PIN);
  scanner.write(90);
  delay(1000);
}

void loop() {
  readGps();
  if (readCm() > STOP_CM) {
    forward();
    delay(60);
    return;
  }
  stopCar();
  long left = lookAt(160);
  long right = lookAt(20);
  scanner.write(90);
  delay(300);

  if (left <= STOP_CM && right <= STOP_CM) {
    backward(); delay(500);
  }
  if (left > right) turnLeft(); else turnRight();
  delay(400);
  stopCar();
}
