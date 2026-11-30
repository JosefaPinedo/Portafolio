
#include <Stepper.h>

// pines del driver L293D
const int EN1 = 3;     // enable motor 1
const int IN1 = 4;     // input 1 motor 1
const int IN2 = 5;     // input 2 motor 1

const int EN2 = 6;     // enable motor 2
const int IN3 = 7;     // input 3 motor 2
const int IN4 = 8;     // input 4 motor 2

// joystick
const int joyX = A0;   // izquierda derecha
const int joyY = A1;   // arriba abajo
const int joyButton = 2;

// stepper 28BYJ 48 con ULN2003
const int S1 = 9;
const int S2 = 10;
const int S3 = 11;
const int S4 = 12;

const int stepsPerRevolution = 2038;
Stepper myStepper(stepsPerRevolution, S1, S3, S2, S4);

void setup() {
  pinMode(EN1, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(EN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(joyButton, INPUT_PULLUP);

  digitalWrite(EN1, HIGH);
  digitalWrite(EN2, HIGH);

  myStepper.setSpeed(15);

  Serial.begin(9600);
}

void loop() {
  int x = analogRead(joyX);
  int y = analogRead(joyY);
  bool pressed = (digitalRead(joyButton) == LOW);

  // zona muerta del joystick
  int deadZone = 200;

  // motor DC 1, controlado por eje X
  if (x < 512 - deadZone) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else if (x > 512 + deadZone) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }

  // motor DC 2, controlado por eje Y
  if (y < 512 - deadZone) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else if (y > 512 + deadZone) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }

  // botón del joystick para mover el stepper
  if (pressed) {
    int stepsToMove = (int)((30.0 / 360.0) * stepsPerRevolution);
    myStepper.step(stepsToMove);

    while (digitalRead(joyButton) == LOW) {
      delay(10);
    }
  }
}








