#include <ESP32Servo.h> 
Servo mywetServo;
Servo myldrServo;

const int metalPin = 35;
const int buzzerPin = 19;
const int rainSensorPin = 34;
const int wetservoPin = 25; 
const int ldrPin = 32;    
const int ldrservoPin = 18; 
int rainValue = 3000;
int ldrValue = 300;

void setup() {
   Serial.begin(115200);
   analogReadResolution(12);

   pinMode(buzzerPin, OUTPUT);
   digitalWrite(buzzerPin, LOW);
   
   mywetServo.attach(wetservoPin);
   mywetServo.write(90);
   myldrServo.attach(ldrservoPin);
   myldrServo.write(90);   
}

void loop() {
  int sensorValue = analogRead(metalPin);

  if (sensorValue > 1000) {
    Serial.println("Metal detected");
    digitalWrite(buzzerPin, HIGH);

    // Skip running rain and LDR sensor code when metal detected
  } else {
    digitalWrite(buzzerPin, LOW);

    // Only read and control these if no metal is detected
    rainValue = analogRead(rainSensorPin);

    if (rainValue < 3800) {
      mywetServo.write(90);
      Serial.println("wet waste");
    } else {
      mywetServo.write(180);
    }

    ldrValue = analogRead(ldrPin);

    if (ldrValue < 500) {
      myldrServo.write(90);
    } else if (ldrValue < 2500) {
      myldrServo.write(0);
      Serial.println("PLASTIC");
    } else {
      myldrServo.write(180);
      Serial.println("PAPER");
    }
  }

  delay(500);
}
