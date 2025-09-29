#include <Arduino.h>

#define TRIG_PIN 9
#define ECHO_PIN 8
#define BUZZER 10
#define LED 11

long duration;
int distance;

void setup()
{
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
}

int getDistance()
{
  // Send ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo (with timeout)
  duration = pulseIn(ECHO_PIN, HIGH, 20000);
  int dist = duration * 0.034 / 2;

  // Filter out nonsense values
  if (dist <= 0 || dist > 400)
  {
    return -1; // invalid
  }
  return dist;
}

void loop()
{
  int d = getDistance();
  Serial.print("Distance: ");
  Serial.print(d);
  Serial.println(" cm");

  if (d > 0 && d < 5) // only if valid and less than 5 cm
  {
    digitalWrite(LED, HIGH);
    digitalWrite(BUZZER, HIGH);
    delay(200);
    digitalWrite(LED, LOW);
    digitalWrite(BUZZER, LOW);
    delay(200);
  }
  else
  {
    digitalWrite(LED, LOW);
    digitalWrite(BUZZER, LOW);
    delay(200); // small pause so noise doesn't trigger
  }
}
