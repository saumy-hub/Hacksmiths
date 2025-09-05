#include <ESP32Servo.h>  // Use this instead of <Servo.h>

Servo myServo;
const int rainSensorPin = 34;
const int servoPin = 14;  // PWM-capable pin on ESP32
int rainValue = 3000;
void setup() {
   Serial.begin(115200);
  myServo.attach(servoPin);
  myServo.write(90);
}

void loop() {
 // Move to 0°
  rainValue = analogRead(rainSensorPin);
  Serial.print("Rain Sensor Value: ");
  Serial.println(rainValue);

  // If-Else logic for servo control
  if (rainValue < 1000) {
    // Heavy rain
    myServo.write(0);   // Move servo to 0°
    Serial.println("Heavy Rain -> Servo at 0°");
  } 
  else if (rainValue < 2500) {
    // Moderate rain
    myServo.write(90);  // Move servo to 90°
    Serial.println("Moderate Rain -> Servo at 90°");
    } 
  else {
    // No rain
    myServo.write(180); // Move servo to 180°
    Serial.println("No Rain -> Servo at 180°");
  }

  delay(500);  // Small delay to stabilize readings
}
