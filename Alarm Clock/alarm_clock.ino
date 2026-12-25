#include <RTClib.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>


LiquidCrystal_I2C myLCD(0x27, 16, 2);
RTC_DS1307 myRTC;

int alarmStatus[] = {};
int buzzerPin = 17;
int alarmPin = 34;
int alarmModify[] = {21, 26, 33};

DateTime myClock;
char daysOfTheWeek[7][4] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
int prevSec = -1;

const int lcdLength = 17;
char dateStatement[lcdLength];
char timeStatement[lcdLength];

bool alarmOn = false;

void setup() {
  for (int i = 0; i < (sizeof(alarmModify) / sizeof(alarmModify[0])); i++) {
    pinMode(alarmModify[i], INPUT);
  }
  pinMode(alarmPin, INPUT);

  Wire.begin(8,9);

  myLCD.init();
  myLCD.backlight();

  if (!myRTC.begin()) {
    printLCD(" RTC not found! ", "", 3000);
    while (true) {
    }
  }

  printLCD("  Alarm Clock  ", "   Prototype    ", 3000);
}

void loop() {
  if (digitalRead(alarmPin) == HIGH && alarmOn) {
    alarmOn = false;
    while (digitalRead(alarmPin) == HIGH) {
      delay(10);
    }
  } else if (digitalRead(alarmPin) == HIGH && !alarmOn){
    alarmOn = true;
    while (digitalRead(alarmPin) == HIGH) {
      delay(10);
    }
    setAlarm(&myClock, alarmModify, &prevSec, timeStatement, &lcdLength);
    while (digitalRead(alarmPin) == HIGH) {
      delay(10);
    }
  } else {
    printTime(&myClock, &prevSec, timeStatement, &lcdLength, false);
      printDate(&myClock, daysOfTheWeek, dateStatement, &lcdLength);
      printLCD(timeStatement, dateStatement, 15);
  }
  delay(45);
}

void printTime(DateTime* myClock, int* prevSec, char* timeStatement, const int* lcdLength, bool alarmOn) {
  *myClock = myRTC.now();
  if (myClock->second() != *prevSec) {
    if (alarmOn) {
      snprintf(timeStatement, *lcdLength, "  %02d:%02d:%02d %s  ", myClock->hour(), myClock->minute(), myClock->second(), "On");
    } else {
      snprintf(timeStatement, *lcdLength, "  %02d:%02d:%02d %s  ", myClock->hour(), myClock->minute(), myClock->second(), "Off");
    }
    *prevSec = myClock->second();
    printLCDLine(timeStatement, 15, 0);
  }
}

void printDate(DateTime* myClock, char (*daysOfTheWeek)[4], char* dateStatement, const int* lcdLength) {
  *myClock = myRTC.now();
  snprintf(dateStatement, *lcdLength, " %s %02d/%02d/%02d ", daysOfTheWeek[myClock->dayOfTheWeek()], myClock->month(), myClock->day(), myClock->year());
}

void setAlarm(DateTime* myClock, int* alarmModify, int* prevSec, char* timeStatement, const int* lcdLength) {
  *myClock = myRTC.now();
  int times[3] = {myClock->hour(), myClock->minute(), myClock->second()};
  char alarmSetting[*lcdLength];

  while (digitalRead(alarmPin) != HIGH) {
    for (int button = 0; button < 3; button++){
      if (digitalRead(alarmModify[button]) == HIGH) {
        while(digitalRead(alarmModify[button]) == HIGH){
          delay(10);
        }
        times[button] += 1;
        snprintf(alarmSetting, *lcdLength, " Alarm %02d:%02d:%02d", (times[0] % 24), (times[1] % 60),(times[2] % 60));
        printLCDLine(alarmSetting, 15, 1);
      }
    }

    if (printTime(myClock, prevSec, timeStatement, lcdLength, true)){
      printLCDLine(timeStatement, 15, 0);
    }
  }
}

void printLCD(String statement1, String statement2, int delayTime) {
  myLCD.setCursor(0, 0);
  myLCD.print(statement1);
  myLCD.setCursor(0, 1);
  myLCD.print(statement2);
  delay(delayTime);
}

void printLCDLine(String statement, int delayTime, int line) {
  myLCD.setCursor(0, line);
  myLCD.print(statement);
}
