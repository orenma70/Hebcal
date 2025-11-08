/*
 Hebrew calendar. get Date dd/mm/yyyy and return Hebrew date

 Tables info
 -----------------------------------------------------
 03/10/2024  start of cal.   1.1.תשפ"ה
 mod(5787,19)=11  mod(787+3,19)    263*19+3=5000   תשפז מעוברת גוח[יא]דזט   
*/



#define SEC_RES 2
//#define RTCe 1
//#define GPSe 1

#include <stdbool.h>
#include <Arduino.h>

#ifdef GPSe
#include <TinyGPS++.h>
#endif

#ifdef RTCe
#include <RTClib.h>
#endif


#include "Hebcaltables.h"
#include "hfiles/SunriseJerusalem.h"
#include "hfiles/SunsetJerusalem.h"
#include "hfiles/TalitJerusalem.h"
#include "hfiles/AmudJerusalem.h"
#include "util.h"
#include "hfiles/DateTime.h"
#include "hfiles/calc_year.h"

#define GPS_SERIAL Serial1


unsigned long lastSyncTime = 0;
const unsigned long syncInterval = 3600000;  // 1 hour in milliseconds

#ifdef GPSe
bool gps_exist = true;
TinyGPSPlus gps;
#else
bool gps_exist = false;
#endif

#ifdef RTCe
bool rtc_exist = true;
RTC_DS3231 rtc;
#else
bool rtc_exist = false;
#endif



const int buttonPin = 3;  // the number of the pushbutton pin
bool inrecmode = false, plot_tab = false;
int buttonState = 0;  // variable for reading the pushbutton status
short daysover, mode;
//short Year0 = 2024, Month0 = 10, Day0 = 3;  // ראש השנה תשפ"ה
DateTime now = { 21, 2, 2025, 12, 0, 0 };  // dd/mm/yyyy hh:mm:ss
unsigned long currentMillis, previousMillis;



// Define RX/TX for SoftwareSerial (Use different pins if needed)
//SoftwareSerial gpsSerial(7, 6);  // RX, TX

// Define RTC and GPS objects

String compileDate = __DATE__;
String compileTime = __TIME__;

void setup() {
  Serial.begin(9600);
  Serial1.begin(9600);
  while (!Serial)
    ;

  get_new_date();
  //daysover = calc_year(now);
  previousMillis = millis();
#ifdef RTCe
  if (rtc_exist) {
    if (!rtc.begin()) {
      Serial.println("Couldn't find RTC");
      while (1)
        ;
    }
  }
#endif

#ifdef ARDUINO_NANO33BLE
  pinMode(LEDR, OUTPUT);
  pinMode(LEDG, OUTPUT);
  pinMode(LEDB, OUTPUT);
  setRGBled('K');
#endif
}

void loop() {
  // Wait for samples to be read


  if (plot_tab) {
    plot_tables();
  } else {

    currentMillis = millis();

    if (currentMillis - previousMillis >= (SEC_RES*1000)) {

      previousMillis = currentMillis;


      switch (mode) {  // Check the first character
        case 1:
          now.updateTime(SEC_RES);
          break;
        case 2:
          now.updateTime(SEC_RES);
          break;
        case 3:
          now.add_day();
          now.updateTime(SEC_RES);
          break;
        case 4:
          now.add_day();
          now.updateTime(SEC_RES);
          break;
        case 5:
          now.add_year();
          now.updateTime(SEC_RES);
          break;
        case 6:
          now.updateTime(SEC_RES);
          break;          
        default:
          Serial.println("Invalid input. Enter 1, 2, or 3.");
          break;
      }

      daysover = calc_year(now);
      //now.printDateTime();
      //get_new_date();
      //now = { y, m, d, hour, minute, 0 };
      //printDateTime();

      //printDateTime();
    }


    // Read GPS data

#ifdef RTCe
    // Get current time from RTC
    if (rtc_exist)
      DateTime now = rtc.now();
#endif

#ifdef GPSe
    if (gps_exist) {
      while (Serial1.available()) {
        gps.encode(Serial1.read());

        if (gps.location.isUpdated()) {
          Serial.print("Latitude: ");
          Serial.println(gps.location.lat(), 6);
          Serial.print("Longitude: ");
          Serial.println(gps.location.lng(), 6);
          Serial.print("Date: ");
          Serial.print(gps.date.month());
          Serial.print("/");
          Serial.print(gps.date.day());
          Serial.print("/");
          Serial.println(gps.date.year());
          Serial.print("Time: ");
          Serial.print(gps.time.hour());
          Serial.print(":");
          Serial.print(gps.time.minute());
          Serial.print(":");
          Serial.println(gps.time.second());
        }
      }
    }
#endif
  }
}

String get_date_from_user() {
  String temp;
  while (!Serial.available()) {
    // Wait for user input
  }
  temp = Serial.readString();
  temp.trim();
  return temp;  // Read the entered string
}




short get_new_date() {
  String dateStr;
  char mode_str;
  Serial.println("Insert number or date 210225 or 2102251234");
  Serial.println("#1 - one day");
  Serial.println("#2 - one day increament clock");
  Serial.println("#3 - Start day increament day");
  Serial.println("#4 - auto date (compilation + increament day)");
  Serial.println("#5 - auto date (compilation + increament year)");
  Serial.println("#10 - info");
  dateStr = get_date_from_user();

  if (dateStr.length() > 5)
    mode_str = '0';
  else
    mode_str = dateStr[0];

  switch (mode_str) {  // Check the first character
    case '0':
      mode = 1;
      break;
    case '1':
      Serial.println("1: Please enter ddmmyy");
      dateStr = get_date_from_user();
      parse_date(dateStr);
      mode = 1;
      break;
    case '2':
      Serial.println("2: Please enter ddmmyy");
      dateStr = get_date_from_user();
      parse_date(dateStr);
      mode = 2;
      break;
    case '3':
      Serial.println("3: Please enter ddmmyy");
      dateStr = get_date_from_user();
      parse_date(dateStr);
      mode = 3;
      break;
    case '4':            
      dateStr=formatDate() + formatTime(compileTime);
      Serial.println(dateStr);
      parse_date(dateStr);
      mode = 4;
      break;
    case '5':            
      dateStr=formatDate() + formatTime(compileTime);
      Serial.println(dateStr);
      parse_date(dateStr);
      mode = 5;
      break;      
    default:
      Serial.println("Invalid input. Enter 1, 2, or 3.");
      break;
  }
}



/*
int check_mod_19(int x) {
    int mod = x % 19;  // Compute x mod 19
    int valid_values[] = {3, 6, 8, 11, 14, 17, 19}; // Allowed values
    int i;

    // Check if mod is in the valid_values array
    for (i = 0; i < 7; i++) {
        if (mod == valid_values[i]) {
            return 1;  // Match found
        }
    }
    return 0;  // No match
}
*/
