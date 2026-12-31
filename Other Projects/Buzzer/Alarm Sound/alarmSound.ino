int buzzerPin = 12;

void setup() {
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  alarmTone(&buzzerPin);
  delay(10);

  // tone(buzzerPin, 1000);
  // delay(150);
  // noTone(buzzerPin);
  // delay(150); 
  // tone(buzzerPin, 1000);
  // delay(150);
  // noTone(buzzerPin);
  // delay(450); 
  // tone(buzzerPin, 1000);
  // delay(300);
  // noTone(buzzerPin);
  // delay(150);
}

void alarmTone(int* alarmPin) {
  while (true) {
    for (int i = 1; i < 6; i++) {
      int delayTime = 7 % (i + 1) * 150;
      if (i % 2 == 1) {
        tone(buzzerPin, 1000);
        delay(delayTime);
      } else {
        noTone(buzzerPin);
        delay(delayTime); 
      }
    }
  }

}
