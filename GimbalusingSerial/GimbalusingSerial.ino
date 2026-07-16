#include <Servo.h>

Servo myServo1;
Servo myServo2;

int servo1 = 9;  // Digital PWM pin for servo 1
int servo2 = 10; // Digital PWM pin for servo 2

int currentAngle1 = 90; // Current angle for servo 1
int currentAngle2 = 90; // Current angle for servo 2
int stepDelay = 80;     // Speed control delay (ms)

void setup() {
  Serial.begin(9600); // Initialize serial communication
  myServo1.attach(servo1);
  myServo2.attach(servo2);

  // Initialize servos at mid-position
  myServo1.write(currentAngle1);
  myServo2.write(currentAngle2);

  Serial.println("\n--- Servo Control Instructions ---");
  Serial.println("Press A to rotate servo 1 5 degrees RIGHT");
  Serial.println("Press B to rotate servo 1 5 degrees LEFT");
  Serial.println("Press C to rotate servo 2 5 degrees UP");
  Serial.println("Press D to rotate servo 2 5 degrees DOWN");
  Serial.print("Enter your choice everytime you want to control the motor: ");
}

void loop() {
  // Wait until user inputs a value
  while (Serial.available() == 0) {
    // Do nothing, waiting for user input
  }

  // Read the incoming character
  char command = Serial.read();

  // Process the command
  switch (command) {
    case 'A': // Rotate servo 1 5 degrees to the RIGHT
      moveServoSmoothly(myServo1, currentAngle1, currentAngle1 + 2);
      currentAngle1 += 2;
      break;

    case 'B': // Rotate servo 1 5 degrees to the LEFT
      moveServoSmoothly(myServo1, currentAngle1, currentAngle1 - 2);
      currentAngle1 -= 2;
      break;

    case 'C': // Rotate servo 2 5 degrees UP
      moveServoSmoothly(myServo2, currentAngle2, currentAngle2 + 2);
      currentAngle2 += 2;
      break;

    case 'D': // Rotate servo 2 5 degrees DOWN
      moveServoSmoothly(myServo2, currentAngle2, currentAngle2 - 2);
      currentAngle2 -= 2;
      break;

    default:
      Serial.println("Invalid input. Please try again.");
      break;
  }

  // Constrain the angles to the valid range
  currentAngle1 = constrain(currentAngle1, 0, 180);
  currentAngle2 = constrain(currentAngle2, 0, 180);


}

// Function to move the servo gradually for smooth movement
void moveServoSmoothly(Servo &servo, int startAngle, int targetAngle) {
  if (startAngle < targetAngle) {
    for (int angle = startAngle; angle <= targetAngle; angle++) {
      servo.write(angle);
      delay(stepDelay);
    }
  } else {
    for (int angle = startAngle; angle >= targetAngle; angle--) {
      servo.write(angle);
      delay(stepDelay);
    }
  }
}
