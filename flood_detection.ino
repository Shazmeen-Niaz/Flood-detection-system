// Pins Definition
const int trigPin = 9;
const int echoPin = 10;
const int relayPin = 8;
const int buzzer = 4;
const int red = 7;
const int yellow = 6;
const int green = 5;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);

  // Startup Test
  digitalWrite(red, HIGH); digitalWrite(yellow, HIGH); digitalWrite(green, HIGH);
  delay(1000);
  digitalWrite(red, LOW); digitalWrite(yellow, LOW); digitalWrite(green, LOW);

  Serial.println("System Ready!");
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);

  int distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance); Serial.println(" cm");
  // --- COMPLETE LOGIC ---

  if (distance > 0 && distance < 12) {
    // DANGER: Red On, Relay/Buzzer ON
    digitalWrite(red, HIGH);
    digitalWrite(buzzer, HIGH);
    digitalWrite(relayPin, HIGH);
    digitalWrite(yellow, LOW);
    digitalWrite(green, LOW);
  }
  else if (distance >= 13 && distance < 14) {
    // WARNING:
    digitalWrite(red, LOW);
    digitalWrite(buzzer, LOW);
    digitalWrite(relayPin, LOW);
    digitalWrite(yellow, HIGH);
    digitalWrite(green, LOW);
  }
  else if (distance >= 14) {
    // SAFE:
    digitalWrite(red, LOW);
    digitalWrite(buzzer, LOW);
    digitalWrite(relayPin, LOW);
    digitalWrite(yellow, LOW);
    digitalWrite(green, HIGH);
  }
  else {
    digitalWrite(red, LOW);
    digitalWrite(yellow, LOW);
    digitalWrite(green, LOW);
  }

  delay(500);
}
