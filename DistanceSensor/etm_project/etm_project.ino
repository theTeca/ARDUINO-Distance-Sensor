const int trigPin = 10;
const int echoPin = 11;
const int buzzerPin = 3;
const int potPin = A0;
const int blueLed = 2;
const int greenLed = 4;
const int yellowLed = 7;
const int redLed = 8;


unsigned long previousBeepTime = 0;
bool buzzerState = false;

int beepOnTime = 50; // buzzer ON time in ms

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(blueLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(redLed, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // Read potentiometer to adjust threshold
  int potValue = analogRead(potPin);
  int distanceThreshold = map(potValue, 0, 1023, 10, 100);

  // Trigger the ultrasonic sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read echo duration and calculate distance
  long duration = pulseIn(echoPin, HIGH);
  float distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Threshold: ");
  Serial.println(distanceThreshold);

  if (distance < distanceThreshold) {
  int beepInterval = map((int)distance, 2, distanceThreshold, 150, 1000); // time between beeps
  int beepDuration = 50; // how long the beep lasts
  unsigned long currentTime = millis();

  if (currentTime - previousBeepTime >= beepInterval) {
    previousBeepTime = currentTime;
    tone(buzzerPin, 4000);         // Send 4kHz tone
    delay(beepDuration);           // Duration of tone
    noTone(buzzerPin);             // Stop tone
  }
} else {
  noTone(buzzerPin);
}

digitalWrite(blueLed, LOW);
digitalWrite(greenLed, LOW);
digitalWrite(yellowLed, LOW);
digitalWrite(redLed, LOW);

if(distance<distanceThreshold)digitalWrite(blueLed,HIGH);
if(distance<distanceThreshold*0.75)digitalWrite(greenLed,HIGH);
if(distance<distanceThreshold*0.5)digitalWrite(yellowLed,HIGH);
if(distance<distanceThreshold*0.25)digitalWrite(redLed,HIGH);

  delay(10);
}
