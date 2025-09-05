#include <ESP32Servo.h>   // Servo library for ESP32

Servo myServo;

const int ldrPin = 32;    // LDR connected to ADC pin (use 34, 35, 32, etc.)
const int servoPin = 18;  // Servo PWM pin (choose PWM-capable GPIO)

int ldrValue = 300;

void setup() {
  Serial.begin(115200);

  // Attach the servo to pin 18
  myServo.attach(servoPin);
  myServo.write(90);   // Start at middle position
}

void loop() {
  // Read LDR analog value (0–4095)
  ldrValue = analogRead(ldrPin);

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  // If-Else logic for servo movement
  if (ldrValue < 20) {
    // Very dark
    myServo.write(90);    // Move servo to 0°
    Serial.println("Dark -> Servo at 0°");
  } 
  else if (ldrValue < 2000) {
    // Medium light
    myServo.write(0);   // Move servo to 90°
    Serial.println("Medium Light -> Servo at 90°");
  } 
  else {
    // Bright light
    myServo.write(180);  // Move servo to 180°
    Serial.println("Bright Light -> Servo at 180°");
  }

  delay(500);  // Small delay
}
