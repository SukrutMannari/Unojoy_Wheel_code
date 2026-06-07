#include "UnoJoy.h"

void setup() {
  setupUnoJoy();
  
  // Set up pins 2 and 3 for your floor buttons
  // INPUT_PULLUP prevents the truck from "ghost braking"
  pinMode(2, INPUT_PULLUP); // Accelerator (D50 on breadboard)
  pinMode(3, INPUT_PULLUP); // Brake (D10 on breadboard)
}

void loop() {
  // Create the data structure for the PC to read
  dataForController_t controllerData = getBlankDataForController();

  // --- STEERING (On your desk) ---
  int potValue = analogRead(A0);
  // Map the 0-1023 sensor to a 0-255 controller signal
  controllerData.leftStickX = map(potValue, 0, 1023, 0, 255);

  // --- ACCELERATOR (Right Pedal) ---
  if (digitalRead(2) == LOW) {
    controllerData.triangleOn = 1; 
  }

  // --- BRAKE (Left Pedal) ---
  if (digitalRead(3) == LOW) {
    controllerData.squareOn = 1;
  }

  // Send everything to the computer
  setControllerData(controllerData);
}