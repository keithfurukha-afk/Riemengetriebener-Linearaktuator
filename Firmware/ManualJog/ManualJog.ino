#include <AccelStepper.h>

const int DIR_PIN = 19;
const int STEP_PIN = 18;

const int LEFT_BUTTON = 21;
const int RIGHT_BUTTON = 22;

const int SPEED = 1600;

AccelStepper stepper(AccelStepper::DRIVER, STEP_PIN, DIR_PIN);

void setup() {
  pinMode(LEFT_BUTTON, INPUT_PULLUP);
  pinMode(RIGHT_BUTTON, INPUT_PULLUP);

  stepper.setMaxSpeed(1600);
  stepper.setSpeed(0);

  delay(10000); // Wait 10 seconds for power supply
}

void loop() {
  bool leftPressed = digitalRead(LEFT_BUTTON) == LOW;
  bool rightPressed = digitalRead(RIGHT_BUTTON) == LOW;

  if (leftPressed && !rightPressed) {
    stepper.setSpeed(SPEED);
    stepper.runSpeed();
  }
  else if (rightPressed && !leftPressed) {
    stepper.setSpeed(-SPEED);
    stepper.runSpeed();
  }
  else {
    stepper.setSpeed(0);
  }
}