// Reconstructed from the original presentation, slide 9; not hardware-tested here.
const int trigPin = 2, echoPin = 3;
const int fullPin = 10, halfPin = 9, lowPin = 8;
void setup() {
  pinMode(trigPin, OUTPUT); pinMode(echoPin, INPUT);
  pinMode(fullPin, OUTPUT); pinMode(halfPin, OUTPUT); pinMode(lowPin, OUTPUT);
  Serial.begin(9600);
}
void loop() {
  digitalWrite(trigPin, LOW); delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  unsigned long duration = pulseIn(echoPin, HIGH, 30000);
  if (!duration) { Serial.println("No echo"); delay(1000); return; }
  float distance = duration * 0.0343f / 2;
  digitalWrite(fullPin, distance <= 45.72);
  digitalWrite(halfPin, distance > 45.72 && distance <= 60.96);
  digitalWrite(lowPin, distance > 60.96);
  if (distance > 76.2) {
    for (int i = 0; i < 8; i++) {
      digitalWrite(lowPin, HIGH); delay(50);
      digitalWrite(lowPin, LOW); delay(50);
    }
    digitalWrite(lowPin, HIGH);
  }
  Serial.print("Distance: "); Serial.println(distance);
  delay(1000);
}
