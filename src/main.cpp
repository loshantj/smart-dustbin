#include <Arduino.h>
#include <SoftwareSerial.h>

// Ultrasonic sensor pins
#define TRIG_PIN 9
#define ECHO_PIN 8

// GSM pins
#define GSM_TX 7   // Arduino RX (connect to GSM TX)
#define GSM_RX 6   // Arduino TX (connect to GSM RX via divider if SIM800L 3.3V)

// Alerts
#define BUZZER_PIN 3
#define LED_PIN 2

SoftwareSerial gsm(GSM_TX, GSM_RX);

long duration;
int distance;

// ----------------------------
// SMS Function
void sendSMS(String message) {
  Serial.println("Sending SMS...");
  gsm.println("AT+CMGS=\"+94763489016\""); // Replace with your number
  delay(500);
  gsm.print(message);
  delay(500);
  gsm.write(26); // CTRL+Z (end of message)
  delay(5000);
  Serial.println("SMS Sent!");
}
// ----------------------------

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  Serial.begin(9600);
  gsm.begin(9600);

  Serial.println("Initializing GSM Module...");
  gsm.println("AT");
  delay(1000);
  gsm.println("AT+CMGF=1"); // SMS text mode
  delay(500);
}

void loop() {
  // Measure distance
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 20000);
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance < 5) {
    // Send SMS once
    sendSMS("Dustbin is FULL. Please collect garbage.");

    // Blink LED for 30 seconds
    unsigned long startTime = millis();
    while (millis() - startTime < 30000) {
      digitalWrite(LED_PIN, HIGH);
      digitalWrite(BUZZER_PIN, LOW);  // buzzer ON
      delay(500);
      digitalWrite(LED_PIN, LOW);
      digitalWrite(BUZZER_PIN, HIGH);  // buzzer OFF
      delay(500);
    }
  } else {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(1000);
  }
}
