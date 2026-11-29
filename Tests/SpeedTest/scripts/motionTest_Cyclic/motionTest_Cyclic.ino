#include <AccelStepper.h>

const int DIR_PIN = 19;
const int STEP_PIN = 18;

const int travelSteps = 4840;

const float maxSpeed = 1000;
const float acceleration = 1000;

int cycleCount = 0;

AccelStepper stepper(AccelStepper::DRIVER, STEP_PIN, DIR_PIN);

void setup() {
  Serial.begin(115200);

  delay(10000);

  stepper.setMaxSpeed(maxSpeed);
  stepper.setAcceleration(acceleration);
  stepper.setCurrentPosition(0);

  Serial.println("Speed test started");

  // Settings are printed so the raw log is self-explanatory
  Serial.print("Max speed: ");
  Serial.print(maxSpeed, 0);
  Serial.println(" steps/s");

  Serial.print("Acceleration: ");
  Serial.print(acceleration, 0);
  Serial.println(" steps/s^2");

  Serial.print("Travel: ");
  Serial.print(travelSteps);
  Serial.println(" steps");
}

void measureMovement(long target, const char* direction) {

  long distance = abs(target - stepper.currentPosition());

  unsigned long startTime = micros();

  stepper.moveTo(target);
  stepper.runToPosition();

  unsigned long elapsedTime = micros() - startTime;

  float seconds = elapsedTime / 1000000.0;
  float averageSpeed = distance / seconds;

  Serial.print(maxSpeed);
  Serial.print(",");
  Serial.print(acceleration);
  Serial.print(",");
  Serial.print(cycleCount);
  Serial.print(",");
  Serial.print(direction);
  Serial.print(",");
  Serial.print(distance);
  Serial.print(",");
  Serial.print(seconds, 6);
  Serial.print(",");
  Serial.println(averageSpeed, 2);
}

void loop() {

  cycleCount++;

  Serial.println("------------------------");
  Serial.print("Cycle: ");
  Serial.println(cycleCount);

  // Move left
  measureMovement(travelSteps, "Left");

  delay(1000);

  // Return to original position
  measureMovement(0, "Right");

  delay(1000);
}