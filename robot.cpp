// Firefighting Robot Code (Arduino Nano)

// Motor driver pins (L298N)
int ENA = 9;   // Left motor speed
int IN1 = 8;   // Left motor forward
int IN2 = 7;   // Left motor backward
int ENB = 10;  // Right motor speed
int IN3 = 6;   // Right motor forward
int IN4 = 5;   // Right motor backward

// Flame sensor pin
int flameSensor = A0;

// Pump or fan pin
int pumpPin = 3;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(pumpPin, OUTPUT);

  pinMode(flameSensor, INPUT);

  Serial.begin(9600);
}

void loop() {
  int flameValue = analogRead(flameSensor);
  Serial.println(flameValue);

  if (flameValue < 400) { // Fire detected (threshold depends on sensor)
    stopMotors();
    delay(500);
    activatePump();
  } else {
    moveForward();
  }
}

// --- Motor Control ---
void moveForward() {
  analogWrite(ENA, 200); // speed 0-255
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  analogWrite(ENB, 200);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void activatePump() {
  digitalWrite(pumpPin, HIGH);  // Turn ON pump/fan
  delay(3000);                  // Spray for 3 seconds
  digitalWrite(pumpPin, LOW);   // OFF
}
