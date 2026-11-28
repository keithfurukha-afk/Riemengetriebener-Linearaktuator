#include <AccelStepper.h>

const int DIR_PIN = 19;
const int STEP_PIN = 18;

const int travelSteps = 4840;

AccelStepper stepper(AccelStepper::DRIVER, STEP_PIN, 
DIR_PIN);

void setup() {
  delay(10000); // Wait 10 seconds before starting

  stepper.setMaxSpeed(1600);
  stepper.setAcceleration(800);
  stepper.setCurrentPosition(0);
}

void loop() {
  // Move left
  stepper.moveTo(travelSteps);
  stepper.runToPosition();

  delay(1000);

  // Return to original position
  stepper.moveTo(0);
  stepper.runToPosition();

  delay(1000);
}
