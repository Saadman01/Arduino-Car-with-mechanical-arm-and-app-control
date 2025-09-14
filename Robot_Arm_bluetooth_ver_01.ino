#include <Servo.h>

#define in1 6
#define in2 7
#define in3 10
#define in4 11

#define SERVO_BASE      2
#define SERVO_SHOULDER  3
#define SERVO_ELBOW     4
#define SERVO_GRIPPER   5

Servo myservo_1;
Servo myservo_2;
Servo myservo_3;
Servo myservo_4;

int Speed = 204;

// Calibration values for your specific servos
int minBase = 0;
int maxBase = 180;

int minShoulder = 30;
int maxShoulder = 150;

int minElbow = 45;
int maxElbow = 135;

int minGripper = 0;
int maxGripper = 45;

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  
  Serial.begin(9600);
  
  myservo_1.attach(SERVO_BASE);
  myservo_2.attach(SERVO_SHOULDER);
  myservo_3.attach(SERVO_ELBOW);
  myservo_4.attach(SERVO_GRIPPER);
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();
    int angle;

    switch (command) {
      // Motor control
      case 'F':
        forward();
        break;
      case 'B':
        back();
        break;
      case 'L':
        left();
        break;
      case 'R':
        right();
        break;
      case 'S':
        stopMotors();
        break;

      // Servo control
      case '1':
        angle = readAngle();
        setServoAngle(myservo_1, angle, minBase, maxBase);
        break;
      case '2':
        angle = readAngle();
        setServoAngle(myservo_2, angle, minShoulder, maxShoulder);
        break;
      case '3':
        angle = readAngle();
        setServoAngle(myservo_3, angle, minElbow, maxElbow);
        break;
      case '4':
        angle = readAngle();
        setServoAngle(myservo_4, angle, minGripper, maxGripper);
        break;
    }
  }
}

void forward() {
  analogWrite(in1, Speed);
  analogWrite(in3, LOW);
  digitalWrite(in2, Speed);
  digitalWrite(in4, LOW);
}

void back() {
  digitalWrite(in1, LOW);
  digitalWrite(in3, Speed);
  analogWrite(in2, LOW);
  analogWrite(in4, Speed);
}

void left() {
  analogWrite(in3, Speed);
  analogWrite(in2, Speed);
  digitalWrite(in1, LOW);
  digitalWrite(in4, LOW);
}

void right() {
  analogWrite(in4, Speed);
  analogWrite(in1, Speed);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
}

void stopMotors() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

void setServoAngle(Servo& servo, int angle, int minAngle, int maxAngle) {
  // Ensure the angle is within the valid range
  angle = constrain(angle, 0, 180);

  // Map the received angle to the servo's range
  int mappedAngle = map(angle, 0, 180, minAngle, maxAngle);

  // Set the servo angle
  servo.write(mappedAngle);

  // Print for debugging
  Serial.print("Servo: ");
  Serial.print(servo.read());
  Serial.print(" / Mapped: ");
  Serial.println(mappedAngle);
}

int readAngle() {
  String angleString = Serial.readStringUntil('\n');
  return angleString.toInt();
}
