#include <SoftwareSerial.h>
#include <Servo.h>

Servo myservo1, myservo2, myservo3, myservo4;

int bluetoothTx = 1;
int bluetoothRx = 0;

SoftwareSerial bluetooth(bluetoothTx, bluetoothRx);

int motor1Pin1 = 2;
int motor1Pin2 = 3;
int motor2Pin1 = 4;
int motor2Pin2 = 5;

// Define ENA and ENB pins
int ENA = 12;  // Connect ENA to digital pin 12
int ENB = 13; // Connect ENB to digital pin 13

void setup()
{
  // Servo setup
  myservo1.attach(6);
  myservo2.attach(9);
  myservo3.attach(10);
  myservo4.attach(11);

  // Motor setup
  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(motor2Pin1, OUTPUT);
  pinMode(motor2Pin2, OUTPUT);

  // ENA and ENB pins setup
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  Serial.begin(9600);
  bluetooth.begin(9600);
}

void loop()
{
  if (bluetooth.available() >= 10)
  {
    int input = bluetooth.read();

    if (input == 'F')
    {
      moveForward();
    }
    else if (input == 'B')
    {
      moveBackward();
    }
    else if (input == 'L')
    {
      turnLeft();
    }
    else if (input == 'R')
    {
      turnRight();
    }
    else if (input == 'S')
    {
      stopMotors();
    }
    else
    {
      controlServos(input);
    }
  }

  if (bluetooth.available() >= 10)
  {
    int servopos = bluetooth.read();
    int realservo = servopos;
    if (realservo >= 40 && realservo < 100)
    {
      int servo1 = realservo;
      servo1 = map(servo1, 40, 100, 0, 90);
      myservo1.write(servo1);
      Serial.println("Servo1 ON");
      delay(10);
    }

    if (realservo >= 102 && realservo < 200)
    {
      int servo2 = realservo;
      servo2 = map(servo2, 102, 200, 0, 90);
      myservo2.write(servo2);
      Serial.println("Servo2 ON");
      delay(10);
    }
    if (realservo >= 202 && realservo < 250)
    {
      int servo3 = realservo;
      servo3 = map(servo3, 202, 220, 0, 90);
      myservo3.write(servo3);
      Serial.println("Servo3 ON");
      delay(10);
    }
    if (realservo >= 252 && realservo < 300)
    {
      int servo4 = realservo;
      servo4 = map(servo4, 252, 270, 0, 90);
      myservo4.write(servo4);
      Serial.println("Servo4 ON");
      delay(10);
    }
  }
}

void moveForward()
{
  digitalWrite(motor1Pin1, HIGH);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, HIGH);
  digitalWrite(motor2Pin2, LOW);
}

void moveBackward()
{
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, HIGH);
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, HIGH);
}

void turnLeft()
{
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, HIGH);
  digitalWrite(motor2Pin1, HIGH);
  digitalWrite(motor2Pin2, LOW);
}

void turnRight()
{
  digitalWrite(motor1Pin1, HIGH);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, HIGH);
}

void stopMotors()
{
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, LOW);
}

void controlServos(int input)
{
  int servoValue = map(input, 0, 255, 0, 180);

  if (input >= 0 && input < 85)
  {
    myservo1.write(servoValue);
  }
  else if (input >= 85 && input < 170)
  {
    myservo2.write(servoValue);
  }
  else if (input >= 170 && input <= 255)
  {
    myservo3.write(servoValue);
    myservo4.write(servoValue);
  }
}
