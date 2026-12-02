const int trigPin = 7;
const int echoPin = 8;
const int redPin = 3;
const int greenPin = 5;
const int bluePin = 6;
const int buzzerPin = 9;

// Distance settings (centimeters)
const float warningDistance = 40.0;
const float resetDistance = 43.0;

// Warning delays (milliseconds)
const unsigned long yellowDelay = 4000;
const unsigned long redDelay = 8000;

unsigned long tooCloseStart = 0;
unsigned long lastBeep = 0;
bool tooClose = false;

void setColor(bool red, bool green, bool blue) {
  digitalWrite(redPin, red ? HIGH : LOW);
  digitalWrite(greenPin, green ? HIGH : LOW);
  digitalWrite(bluePin, blue ? HIGH : LOW);
}

float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) return -1;

  return duration * 0.0343 / 2.0;
}

void stopBuzzer() {
  noTone(buzzerPin);
}

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(trigPin, LOW);
  setColor(false, true, false);
}

void loop() {
  float distance = getDistance();
  unsigned long now = millis();

  if (distance < 0) {
    stopBuzzer();
    setColor(false, true, false);
    tooClose = false;
    tooCloseStart = 0;
    delay(100);
    return;
  }

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (!tooClose && distance < warningDistance) {
    tooClose = true;
    tooCloseStart = now;
  }

  if (tooClose && distance >= resetDistance) {
    tooClose = false;
    tooCloseStart = 0;
    stopBuzzer();
  }

  if (!tooClose) {
    setColor(false, true, false);
    stopBuzzer();
  } else {
    unsigned long elapsed = now - tooCloseStart;

    if (elapsed < yellowDelay) {
      setColor(false, true, false);
      stopBuzzer();
    } else if (elapsed < redDelay) {
      setColor(true, true, false);
      stopBuzzer();
    } else {
      setColor(true, false, false);

      if (now - lastBeep >= 1000) {
        tone(buzzerPin, 1000, 200);
        lastBeep = now;
      }
    }
  }

  delay(100);
}
