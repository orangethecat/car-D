// Motor A Pins
const int IN1 = 5;
const int IN2 = 6;

// Motor B Pins
const int IN3 = 9;
const int IN4 = 10;

// Ultrasonic Pins
const int trigPin = 7 ;
const int echoPin = 8;

// Speed of motors (0 - 255)
const int motorSpeed = 200;

unsigned long lastCheckTime = 0;
const int checkInterval = 200; // 200 ms = 5 Hz

void setup() {
  // Motor pins
  pinMode(IN1,OUTPUT);
  pinMode(IN2,OUTPUT);
  pinMode(IN3,OUTPUT);
  pinMode(IN4,OUTPUT);

  // Ultrasonic sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Serial monitor (for debug)
  Serial.begin(9600);
}

void loop() {
  unsigned long currentMillis = millis();

  // Move forward
  moveForward(motorSpeed);


  // Check every 200 ms (5Hz)
  if (currentMillis - lastCheckTime >= checkInterval) {
    lastCheckTime = currentMillis;

    long distance = readUltrasonic();
    Serial.print("Distance: ");
    Serial.println(distance);

    if (distance > 0 && distance < 10) {
      // Stop
      stopMotors();
      delay(300);

      // Turn randomly left or right
      int turnDir = random(0,2); // 0 = left, 1 = right
      int turnDuration = random(500, 2000); // 0.5 to 4 seconds

      if (turnDir == 0) {
        Serial.println("turn left");
        turnLeft(motorSpeed);
    

      } else {
        Serial.println("turn right");
        turnRight(motorSpeed);

      }

      delay(turnDuration);

      // Stop and wait
      stopMotors();
      delay(1000);
    }
  }
}

// Functions
void moveForward(int speed) {
 analogWrite(IN1, speed);
 digitalWrite(IN2, LOW);
 analogWrite(IN3, speed);
 digitalWrite(IN4, LOW);

}

void turnLeft(int speed) {
 analogWrite(IN1, speed);
 digitalWrite(IN2, LOW);
 digitalWrite(IN3, LOW);
 analogWrite(IN4, speed);

}

void turnRight(int speed) {
 analogWrite(IN2, speed);
 digitalWrite(IN1, LOW);
 digitalWrite(IN4, LOW);
 analogWrite(IN3, speed);

}

void stopMotors() {
 digitalWrite(IN1, LOW);
 digitalWrite(IN2, LOW);
 digitalWrite(IN3, LOW);
 digitalWrite(IN4, LOW);

}

long readUltrasonic() {
 digitalWrite(trigPin, LOW);
 delayMicroseconds(2);
 digitalWrite(trigPin, HIGH);
 delayMicroseconds(10);
 digitalWrite(trigPin, LOW);
 long duration = pulseIn(echoPin, HIGH ,
 30000);
 if (duration == 0) return -1;
 long distance = duration * 0.034/2;
 return distance;
}
