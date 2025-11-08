#ifndef DATETIME_H
#define DATETIME_H

#include <Arduino.h>

class DateTime {
public:
  short day=1, month=1, year=2025, hour=0, minute=0, second=0;

  // Constructor
  DateTime(short d, short m, short y, short h, short min, short s);

  void updateTime(short ms);
  void printDateTime();
  void add_day();
  void add_year();


private:
  short daysInMonth(short month, short year);
};

#endif  // DATETIME_H