#include <Servo.h>

Servo myServo;

int flameLeft  = 2;
int flameRight = 3;
int buzzer     = 8;

bool manualMode = false;

void setup() {
  pinMode(flameLeft,  INPUT);
  pinMode(flameRight, INPUT);
  pinMode(buzzer,     OUTPUT);

  myServo.attach(9);
  myServo.write(90);

  Serial.begin(9600);   // USB Serial Monitor
  Serial1.begin(9600);  // HC-05 on pins 18(TX) 19(RX)
}

void loop() {
  if (Serial1.available()) {
    char cmd = Serial1.read();
    if (cmd == 'L') {
      myServo.write(0);
      manualMode = true;
      Serial.println("App CMD: Servo LEFT");
      Serial1.println("App CMD: Servo LEFT");
      digitalWrite(buzzer, LOW);
    }
    else if (cmd == 'C') {
      myServo.write(90);
      manualMode = true;
      Serial.println("App CMD: Servo CENTER");
      Serial1.println("App CMD: Servo CENTER");
      digitalWrite(buzzer, LOW);
    }
    else if (cmd == 'R') {
      myServo.write(180);
      manualMode = true;
      Serial.println("App CMD: Servo RIGHT");
      Serial1.println("App CMD: Servo RIGHT");
      digitalWrite(buzzer, LOW);
    }
    else if (cmd == 'A') {
      manualMode = false;
      Serial.println("Auto Mode Resumed");
      Serial1.println("Auto Mode Resumed");
    }
  }

  if (!manualMode) {
    int left  = digitalRead(flameLeft);
    int right = digitalRead(flameRight);

    String statusMsg = "";

    if (left == HIGH && right == LOW) {
      myServo.write(180);
      digitalWrite(buzzer, HIGH);
      statusMsg = "Fire on LEFT SAFE RIGHT";
    }
    else if (right == HIGH && left == LOW) {
      myServo.write(0);
      digitalWrite(buzzer, HIGH);
      statusMsg = "Fire on RIGHT SAFE LEFT";
    }
    else if (left == HIGH && right == HIGH) {
      myServo.write(90);
      digitalWrite(buzzer, HIGH);
      statusMsg = "Fire BOTH SIDES STAY ALERT";
    }
    else {
      myServo.write(90);
      digitalWrite(buzzer, LOW);
      statusMsg = "SAFE";
    }

    Serial.println(statusMsg);
    Serial1.println(statusMsg);
  }

  delay(500);
}