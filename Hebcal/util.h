#ifndef UTIL_H
#define UTIL_H

#include <Arduino.h>

#define ARDUINO_TYPE 1  // 1|: NANO33BLE  2: NANOIOT


//#define ARDUINO_TYPE 2 // 1|: NANO33BLE  2: NANOIOT

/*
#if defined(ARDUINO_NANO33BLE)
  // Code for NANO 33 BLE (Bluetooth Low Energy)
  #define ARDUINO_TYPE 1  // 1|: NANO33BLE  2: NANOIOT
#elif defined(ARDUINO_NANO33IOT)
  // Code for NANO 33 IoT (WiFi & IoT)
  #define ARDUINO_TYPE 2 // 1|: NANO33BLE  2: NANOIOT
  #include <WiFiNINA.h>
  #include <string>
  #include <stdlib.h>  // Alternative, sometimes required#else
  #error "Unknown board. Please select NANO33BLE or NANO33IOT."
#endif
*/



#if ARDUINO_TYPE == 2
  #include <WiFiNINA.h>
  #include <string>
  #include <stdlib.h>  // Alternative, sometimes required
#endif

 
#define Omer_Days 49
#define Chanuka_Days 8

extern String compileDate;
extern String compileTime;
String formatTime(String timeStr);
String formatDate();
std::string Convert_year2letters(short year);
std::string day_info_str(short dd, short mm, short day_ptr, bool Meuberet,short Ner_chanuka, short Omer,short Avot);
void insert_quote_before_last_utf8_char(char* str);

void setRGBled(char color);

bool is_summer_clock(int day, int month, int year);
void stradd(char *destination , const char *source, char character = ' ', int count = 0);
void stradd2(char *destination, const char *source, const char *extra , int count);
void plot_tables();
bool parse_date(String dateStr);
//bool is_Meuberet(short Meuberet, short week_ptr_parasha, short Siman);
//void pesach_haft(short dd, short week_ptr_parasha, char *PP);
//void szfh_haft(bool Haber, short week_ptr_parasha, char *PP, short SZFHindex2);

#endif  // UTIL_H