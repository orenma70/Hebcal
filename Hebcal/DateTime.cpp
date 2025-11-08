#include <Arduino.h>
#include "hfiles/DateTime.h"


// Constructor
DateTime::DateTime(short d, short m, short y, short h, short min, short s) {
  day = d;
  month = m;
  year = y;
  hour = h;
  minute = min;
  second = s;
}

// Update time function
void DateTime::updateTime(short ms) {
  while (ms--)
    second++;
  if (second >= 60) {
    second = 0;
    minute++;
    if (minute >= 60) {
      minute = 0;
      hour++;
      if (hour >= 24) {
        hour = 0;
        add_day();
      }
    }
  }
}

// Function to print date and time
void DateTime::printDateTime() {
  Serial.print(day);
  Serial.print("/");
  Serial.print(month);
  Serial.print("/");
  Serial.print(year);
  Serial.print("  ");
  Serial.print(hour);
  Serial.print(":");
  Serial.print(minute);
  Serial.print(":");
  Serial.println(second);
}

// Add  year
void DateTime::add_year(){
  year++;
}
  
// Add a day
void DateTime::add_day() {
  day++;
  if (day > daysInMonth(month, year)) {
    day = 1;
    month++;
    if (month > 12) {
      month = 1;
      year++;
    }
  }
}

// Function to get the number of days in a month (leap year check included)
short DateTime::daysInMonth(short month, short year) {
  if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
  else if (month == 2) return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) ? 29 : 28;
  else return 31;
}

