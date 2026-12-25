#include <RTClib.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>


LiquidCrystal_I2C myLCD(0x27, 16, 2);
RTC_DS1307 myRTC;

int alarmStatus[] = {14, 13, 12};
int alarmLights[] = {15, 16};
int buzzerPin = 17;
int alarmPin = 21;

int alarmMod[] = {20, 19, 18};

DateTime myClock;
char daysOfTheWeek[7][4] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
int prevSec = -1;

const int lcdLength = 17;
char dateStatement[lcdLength];
char timeStatement[lcdLength];

bool alarmOn = false;

void setup() {
  for (int i = 0; i < (sizeof(alarmStatus) / sizeof(alarmStatus[0])); i++) {
    pinMode(alarmStatus[i], OUTPUT);
  }
  for (int i = 0; i < (sizeof(alarmLights) / sizeof(alarmLights[0])); i++) {
    pinMode(alarmLights[i], OUTPUT);
  }
  for (int i = 0; i < (sizeof(alarmMod) / sizeof(alarmMod[0])); i++) {
    pinMode(alarmMod[i], INPUT);
  }

  Wire.begin(8,9);

  myLCD.init();
  myLCD.backlight();

  if (!myRTC.begin()) {
    printLCD("RTC not found!", "", 3000);
    while (true) {
    }
  }

  printLCD("  Alarm Clock  ", "   Prototype", 3000);
}

void loop() {
  printTimeDate(&myClock, daysOfTheWeek, &prevSec, dateStatement, timeStatement, &lcdLength, &alarmOn);
}

void printTimeDate(DateTime* myClock, char (*daysOfTheWeek)[4], int* prevSec, char* dateStatement, char* timeStatement, const int* lcdLength, bool* alarmOn) {
  *myClock = myRTC.now();
  
  if (myClock->second() != *prevSec) {
    snprintf(dateStatement, *lcdLength, " %s %02d/%02d/%02d ", daysOfTheWeek[myClock->dayOfTheWeek()], myClock->month(), myClock->day(), myClock->year());
    if (*alarmOn) {
      snprintf(timeStatement, *lcdLength, "  %02d:%02d:%02d %s  ", myClock->hour(), myClock->minute(), myClock->second(), "On");
    } else {
      snprintf(timeStatement, *lcdLength, "  %02d:%02d:%02d %s  ", myClock->hour(), myClock->minute(), myClock->second(), "Off");
    }
    myLCD.setCursor(0, 0);
    myLCD.print(timeStatement);
    myLCD.setCursor(0, 1);
    myLCD.print(dateStatement);
      

    *prevSec = myClock->second();
  } else {
    delay(45);
  }

}

void printLCD(String statement1, String statement2, int delayTime) {
  myLCD.clear();
  myLCD.setCursor(0, 0);
  myLCD.print(statement1);
  myLCD.setCursor(0, 1);
  myLCD.print(statement2);
  delay(delayTime);
}
