/*
 Hebrew calendar. get Date dd/mm/yyyy and return Hebrew date

 Tables info
 -----------------------------------------------------
 03/10/2024  start of cal.   1.1.תשפ"ה
 mod(5787,19)=11  mod(787+3,19)    263*19+3=5000   תשפז מעוברת גוח[יא]דזט   
*/

#define ARDUINO_NANO33BLE 1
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


#define GPS_SERIAL Serial1



// Function prototype (before setup)
//void stradd(char *destination, const String &source, char character = ' ' );
void stradd(char *destination, const char *source, char character = ' ', int count = 0);  // Declaration


// default number of output channels
// Last RTC sync time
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


struct DateTime {
  int day, month, year, hour, minute, second;
};

DateTime now = { 20, 2, 2025, 12, 0, 0 };  // dd/mm/yyyy hh:mm:ss
const int buttonPin = 3;                   // the number of the pushbutton pin
bool inrecmode = false, plot_tab = false;
int buttonState = 0;  // variable for reading the pushbutton status
int d, m, y, hour, minute, sec;
short Year0 = 2024, Month0 = 10, Day0 = 3;  // ראש השנה תשפ"ה
short Calendar[383][7];
unsigned long currentMillis, previousMillis;

volatile int samplesRead;
int i, y_ptr, SZFHrow;
short daysover;


// Define RX/TX for SoftwareSerial (Use different pins if needed)
//SoftwareSerial gpsSerial(7, 6);  // RX, TX

// Define RTC and GPS objects



void setup() {
  Serial.begin(9600);
  Serial1.begin(9600);
  while (!Serial)
    ;
  printDateTime();


  Serial.println("#1 - insert date mm/dd/yyyy");
  Serial.println("#2 - info");
  String dateStr = get_date_from_user();  // Read user input

  if (parse_date(dateStr, d, m, y, hour, minute)) {

  } else {
    //Serial.println("Invalid date format! Please enter dd/mm/yyyy.");
  }
  now = { y, m, d, hour, minute, 0 };
  printDateTime();
  daysover = calc_year(y, m, d);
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
  // Optionally set the gain
  // Defaults to 20 on the BLE Sense and 24 on the Portenta Vision Shield
  // PDM.setGain(30);
  setRGBled('K');
#endif
}

void loop() {
  // Wait for samples to be read

  if (plot_tab) {
    plot_tables();
  } else {

    currentMillis = millis();

    if (currentMillis - previousMillis >= 1000) {
      //if ((currentMillis - previousMillis) > 1)
      Serial.println(String((currentMillis - previousMillis)-1000));
        //setRGBled('R');
      previousMillis = currentMillis;
      updateTime();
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
  while (!Serial.available()) {
    // Wait for user input
  }

  return Serial.readString();  // Read the entered string
}

bool parse_date(String dateStr, int &day, int &month, int &year, int &hour, int &minute) {
  //if (dateStr.length() != 10 || dateStr.charAt(2) != '/' || dateStr.charAt(5) != '/') {
  //  return false;  // Invalid format
  //}

  int firstSlash = dateStr.indexOf('/');                   // Find position of first '/'
  int secondSlash = dateStr.indexOf('/', firstSlash + 1);  // Find position of second '/'

  if (firstSlash > 0) {
    setRGBled('R');
    day = dateStr.substring(0, firstSlash).toInt();
    month = dateStr.substring(firstSlash + 1, secondSlash).toInt();
    year = dateStr.substring(secondSlash + 1).toInt();
  } else {
    setRGBled('G');
    day = (dateStr.substring(0, 2)).toInt();
    month = (dateStr.substring(2, 4)).toInt();
    year = 2000 + (dateStr.substring(4, 6)).toInt();  // Adjusting for two-digit year (20XX)
    if (dateStr.length() == 8) {
      hour = 12;   // Default hour if not provided
      minute = 0;  // Default minute if not provided
    } else if (dateStr.length() == 10) {
      setRGBled('B');
      hour = (dateStr.substring(6, 8)).toInt();     // Extract hour
      minute = (dateStr.substring(8, 10)).toInt();  // Extract minute
    }
  }


  if (year < 100)
    year += 2000;

  return true;
  // Validate range
  //if (day < 1 || day > 31 || month < 1 || month > 12 || year < 1000 || year > 9999) {
  //  return false;  // Invalid date values
  //}
}

void plot_tables() {
  int i;
  for (i = 0; i < (12 * 31); i++) {
    Serial.print(String(SunriseJerusalem[i]) + " ");
    Serial.print(String(SunsetJerusalem[i]) + " ");
    Serial.print(String(TalitJerusalem[i]) + " ");
    Serial.print(String(AmudJerusalem[i]) + " ");
    Serial.println("");
  }
}


short calc_year(short y, short m, short d) {

  short Mptr0, Mprt12, days, Y4, Meuberet, SHK, day_ptr, week_ptr = 0, week_ptr_parasha = 0, week_ptr_haftara = 0, AccDays = 0;
  short HebMonthLen12[12] = { 30, 29, 30, 29, 30, 29, 30, 29, 30, 29, 30, 29 };
  short HebMonthLen13[13] = { 30, 29, 30, 29, 30, 30, 29, 30, 29, 30, 29, 30, 29 };
  short *MonLen, k, mm, dd, rosh, Siman, Nmonths, SZFHindex2 = 0, SZFHindex = 0, days_count = -1;
  bool ShowMonth = true, Haber = false, Hanucka = false, Hanucka2 = false, SZFHflag = false, save_porosho = false;  // False for All year calendar
  bool debug_p = false, summer = false;
  const char *P1, *P2;
  char PP[100], Line1[80], Line2[80], Line3[80], Line4[80];  // Ensure it's large enough
  short sunset_h, sunset_m, sunrise_h, sunrise_m, ss, sr, shabat_h, shabat_m, motsash_h, motsash_m;
  short shabat_offset[] = { -40, -20, -20, -30, -30 };  // 0 jerusalem 1 tel aviv 2 haifa 3 beer sheva 4 teveria
  short sunrise_offset[4][4] = { { 9, 10, -2, 8 }, { 7, 6, 4, 0 }, { 5, 3, 3, -1 }, { 7, 6, 4, 0 } };
  short sunset_offset[4][4] = { { 0, 0, -3, -8 }, { 0, 4, -3, -2 }, { 1, -1, -3, 1 }, { 0, 4, -3, -2 } };
  short ofek = 1, temp;  // 1 tel aviv 2 haifa 3 beer sheva 4 teveria

  temp = sunset_offset[m / 3][ofek - 1];

  sr = SunriseJerusalem[(m - 1) * 31 + d - 1] + sunrise_offset[m / 3][ofek - 1];
  ss = SunsetJerusalem[(m - 1) * 31 + d - 1] + sunset_offset[m / 3][ofek - 1];

  summer = is_summer_clock(d, m, y);
  if (summer) {
    ss += 60;
    sr += 60;
  }

  sunset_h = floor(ss / 60);
  sunset_m = ss - sunset_h * 60;

  sunrise_h = floor(sr / 60) + summer;
  sunrise_m = sr - sunrise_h * 60;

  shabat_h = floor((ss + shabat_offset[ofek]) / 60);
  shabat_m = ss + shabat_offset[ofek] - shabat_h * 60;
  motsash_h = floor((ss + 40) / 60);
  motsash_m = (ss + 40) - motsash_h * 60;

  y_ptr = y - Year0;
  if (100 * m + d < 100 * Month[y_ptr] + Day[y_ptr]) {
    y_ptr--;
    Mptr0 = Month[y_ptr] - Month_buffer[0];
  } else
    Mptr0 = Month[y_ptr] - Month_buffer[0] + 12;
  Y4 = Year0 + y_ptr + 1;

  if (((Y4 % 400) == 0) || (((Y4 % 4) == 0) && ((Y4 % 100) != 0)))
    Month_len[6] = 29;
  else
    Month_len[6] = 28;

  Mprt12 = (m + 4);
  days = d - Day[y_ptr];

  while (Mptr0 < Mprt12)
    days += Month_len[Mptr0++];

  Siman = YearSign[y_ptr];
  SHK = (Siman / 10) % 10;

  Meuberet = Meuberet_arr[y_ptr];

  if (Meuberet)
    MonLen = HebMonthLen13;
  else
    MonLen = HebMonthLen12;

  Nmonths = 12 + Meuberet;

  if (SHK == 3)
    MonLen[1] = 30;
  else if (SHK == 8)
    MonLen[2] = 29;

  day_ptr = (YearSign[y_ptr] % 10) - 1;
  rosh = day_ptr + 1;

  for (mm = 0; mm < Nmonths; mm++) {

    for (dd = 1; dd <= MonLen[mm]; dd++) {

      if (debug_p)
        Calendar[week_ptr][day_ptr] = dd;
      day_ptr++;
      days_count++;

      if (((dd == 1) && (mm == (5 + Meuberet)) && (day_ptr == 7)) || ((dd >= 25) && (mm == (4 + Meuberet)) && (day_ptr == 7))) {
        SZFHflag = true;

        if ((dd == 27) || (dd == 29))
          SZFHrow = 0;
        else if (dd == 25)
          SZFHrow = 1;
        else
          SZFHrow = 2;
      }
      if (day_ptr == 7) {
        day_ptr = 0;
        if (debug_p) {
          for (int k = 0; k < 7; k++) {
            Serial.print(Calendar[week_ptr][k]);
            if (k < 7)
              Serial.print(",\t ");  // Print comma between values
          }
        }

        if (week_ptr == 0) {
          if ((rosh == 2) || (rosh == 3)) {
            if (debug_p)
              Serial.println(" " + String(Parasha[51]) + " " + String(Haftara[51]) + " ");
          }

          else if (rosh == 5) {
            if (debug_p)
              Serial.println(" " + String(Parasha[52]) + " " + String(Haftara[51]) + " ");
          }

          else {
            if (debug_p)
              Serial.println(" " + String(Parasha[52]) + " " + String(Haftara[52]) + " ");
          }


        } else if (week_ptr == 1) {
          if (dd == 10) {
            if (debug_p)
              Serial.println("כיפור");
          } else {
            if (debug_p)
              Serial.println(" " + String(Parasha[52]) + " " + String(Haftara[52]) + " ");
          }

        } else if (week_ptr == 2) {
          if (dd == 15) {
            if (debug_p)
              Serial.println("סוכות");
          }

          else {
            if (debug_p)
              Serial.println("חול המועד");
          }

        } else if ((week_ptr == 3) && (dd == 22)) {
          if (debug_p)
            Serial.println("שמחת תורה");
        }

        else {
          if (Meuberet) {
            if (((Siman == 582) || (Siman == 387) || (Siman == 537)) && (week_ptr_parasha == 38))  // חבר  חוקת בלק אם זשה זחג בחה
              Haber = true;
            else
              Haber = false;
          } else {

            if ((Siman != 135) && (week_ptr_parasha == 21))  // דלג חיבור ויקהל פקודי אם השא
              Haber = true;
            else if ((Siman != 725) && (week_ptr_parasha == 31))  // דלג חיבור בהר בחוקותי אם הכז
              Haber = true;
            else if ((week_ptr_parasha == 26) || (week_ptr_parasha == 28) || (week_ptr_parasha == 38))
              Haber = true;
            else
              Haber = false;
          }

          if (Haber)
            week_ptr_haftara++;

          if ((mm == (Nmonths - 1)) && ((dd == 23) || (dd == 25))) {  // בג המלך פת וילך
            Haber = true;
            week_ptr_haftara = week_ptr_parasha;  // sos osis
          }
          if ((mm == 2) && (dd >= 25)) {
            Hanucka = true;
            if (dd == 25)
              Hanucka2 = true;

            week_ptr_haftara = 35;
          }
          if ((mm == 3) && (Hanucka2)) {
            Hanucka2 = false;
            week_ptr_haftara = 22;
          }

          if ((mm == (6 + Meuberet)) && (dd == 1)) {
          }

          if (Haber && !SZFHflag) {
            P1 = Parasha[week_ptr_parasha++];
            strcpy(PP, P1);
            P1 = Parasha[week_ptr_parasha];
            strcat(PP, "+");
            strcat(PP, P1);

            P2 = Haftara[week_ptr_haftara];
            strcat(PP, P2);
          } else if ((mm == (6 + Meuberet)) && ((dd <= 21) && (dd >= 15))) {  // Nisan
            if (dd == 15) {                                                   // Peshach 1
              P1 = Parasha[week_ptr_parasha];
              strcpy(PP, P1);
              P1 = HaftaraPeshacsrc[0];
              strcat(PP, P1);  // Append "+"
              P2 = Haftara7[0];
              strcat(PP, P2);
            } else if (dd == 21) {  // Peshach 1
              P1 = Parasha[week_ptr_parasha];
              strcpy(PP, P1);
              P1 = HaftaraPeshacsrc[2];
              strcat(PP, P1);  // Append "+"
              P2 = Haftara7[2];
              strcat(PP, P2);

            } else if ((dd < 21) && (dd > 15)) {  // Hol Hamoed
              P1 = Parasha[week_ptr_parasha];
              strcpy(PP, P1);
              P1 = HaftaraPeshacsrc[1];
              strcat(PP, P1);  // Append "+"
              P2 = Haftara7[1];
              strcat(PP, P2);
            }
            week_ptr_parasha--;
          } else if (SZFHflag) {  // Nisan


            if (SZFHarray[SZFHrow][SZFHindex]) {
              // Serial.println("SZFHflag " + String(SZFHflag) + " SZFHindex2 " + String(SZFHindex2) + " SZFHindex " + SZFHindex + " SZFHrow " + String(SZFHrow) + " ZZ" + String(SZFHarray[SZFHrow][SZFHindex]) );

              if (Haber) {
                P1 = Parasha[week_ptr_parasha++];
                strcpy(PP, P1);
                P1 = Parasha[week_ptr_parasha];
                strcat(PP, "+");
              } else {
                P1 = Parasha[week_ptr_parasha];
                strcpy(PP, P1);
              }

              P2 = SZFHsrc[SZFHindex2];
              P1 = SZFH[SZFHindex2++];

              strcat(PP, P1);
              strcat(PP, P2);

              if (SZFHindex2 == 5)
                SZFHflag = false;

              SZFHindex++;

            } else {

              P1 = Parasha[week_ptr_parasha];
              P2 = Haftara[week_ptr_haftara];
              strcpy(PP, P1);
              strcat(PP, " ");  // Append "+"
              strcat(PP, P2);
              SZFHindex++;
            }



          } else if ((dd == 29) && (mm < (Nmonths - 2)) && !Hanucka) {
            P1 = Parasha[week_ptr_parasha];
            P2 = Haftara2[0];
            strcpy(PP, P1);
            P1 = Haftara2src[0];
            strcat(PP, " ");
            strcat(PP, P2);
            strcat(PP, " ");
            strcat(PP, P1);

          } else if (((dd == 30) || (dd == 1)) && (mm < (Nmonths - 2)) && !Hanucka) {
            P1 = Parasha[week_ptr_parasha];
            P2 = Haftara2[1];
            strcpy(PP, P1);
            P1 = Haftara2src[1];
            strcat(PP, " ");  // Append "+"
            strcat(PP, P2);
            strcat(PP, " ");  // Append "+"
            strcat(PP, P1);
          } else {
            P1 = Parasha[week_ptr_parasha];
            P2 = Haftara[week_ptr_haftara];
            strcpy(PP, P1);
            strcat(PP, " ");  // Append "+"
            strcat(PP, P2);
          }





          week_ptr_parasha++;
          week_ptr_haftara = week_ptr_parasha;
        }
        week_ptr++;
      }

      if (debug_p)
        Serial.println(PP);
      if (save_porosho) {
        strcpy(Line3, Parasha[week_ptr_parasha - 1]);
        stradd(Line3, Haftara[week_ptr_parasha - 1], ' ', 2);
        save_porosho = false;
        setRGBled('R');
      }

      if (days_count == days) {

        if (day_ptr == 0)
          day_ptr = 7;

        save_porosho = true;
        setRGBled('G');

        strcpy(Line1, Yom[day_ptr - 1]);
        stradd(Line1, hebrew_numbers[dd - 1], ' ', 1);
        stradd(Line1, Hodesh12[mm], ' ', 1);
        stradd(Line1, shana[y_ptr], ' ', 1);

        stradd(Line1, String(d).c_str(), ' ', 2);
        stradd(Line1, String(m).c_str(), '.', 1);
        stradd(Line1, String(y).c_str(), '.', 1);
        strcpy(Line2, "  ---------------- ");

        strcpy(Line4, " כניסת שבת ");
        stradd(Line4, String(shabat_h).c_str());
        stradd(Line4, ":");
        if (shabat_m < 10)
          stradd(Line4, ":");

        stradd(Line4, String(shabat_m).c_str());

        stradd(Line4, "    מוצאי שבת ");
        stradd(Line4, String(motsash_h).c_str());
        stradd(Line4, ":");
        if (motsash_m < 10)
          stradd(Line4, ":0");

        stradd(Line4, String(motsash_m).c_str());
      }
    }
  }



  Serial.println("Day Info");
  Serial.println("+-----------------+");
  Serial.println(Line1);
  Serial.println(Line2);
  Serial.println(Line3);
  Serial.println(Line4);
  Serial.println("+-----------------+");

  return days;
}




void stradd(char *destination, const char *source, char character, int count) {
  for (int i = 0; i < count; ++i) {
    strncat(destination, &character, 1);  // Add the character 'count' times
  }
  strcat(destination, source);  // Concatenate source string
}


//void stradd(char *destination, const String &source, char character) {
//    strcat(destination, &character);  // Use .c_str() internally
//    strcat(destination, source.c_str());  // Use .c_str() internally
//}

bool is_summer_clock(int day, int month, int year) {
  // Find last Sunday of March
  int last_sunday_march = 31 - ((year + year / 4 - year / 100 + year / 400 + 5) % 7);
  int dst_start = last_sunday_march - 2;  // Friday before last Sunday of March

  // Find last Sunday of October
  int last_sunday_october = 31 - ((year + (year / 4) - (year / 100) + (year / 400) + 1) % 7);

  // Check if the date is within DST period
  if ((month > 3 && month < 10) || (month == 3 && day >= dst_start) || (month == 10 && day <= last_sunday_october)) {
    return true;  // DST is active
  }

  return false;  // DST is inactive
}

void setRGBled(char color) {
  // Turn off all LEDs first
  digitalWrite(LEDR, HIGH);  // Active LOW
  digitalWrite(LEDG, HIGH);
  digitalWrite(LEDB, HIGH);

  // Turn on the selected LED
  switch (color) {
    case 'R': digitalWrite(LEDR, LOW); break;  // Red
    case 'G': digitalWrite(LEDG, LOW); break;  // Green
    case 'B': digitalWrite(LEDB, LOW); break;  // Blue
    default: break;                            // Do nothing if an unknown color is passed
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
int daysInMonth(int month, int year) {
  if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
  else if (month == 2) return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) ? 29 : 28;
  else return 31;
}

void updateTime() {

  now.second++;
  if (now.second >= 60) {
    now.second = 0;
    now.minute++;
    if (now.minute >= 60) {
      now.minute = 0;
      now.hour++;
      if (now.hour >= 24) {
        now.hour = 0;
        now.day++;
        if (now.day > daysInMonth(now.month, now.year)) {
          now.day = 1;
          now.month++;
          if (now.month > 12) {
            now.month = 1;
            now.year++;
          }
        }
      }
    }
  }
}

// Function to print date and time
void printDateTime() {
  Serial.print(now.day);
  Serial.print("/");
  Serial.print(now.month);
  Serial.print("/");
  Serial.print(now.year);
  Serial.print("  ");
  Serial.print(now.hour);
  Serial.print(":");
  Serial.print(now.minute);
  Serial.print(":");
  Serial.println(now.second);
}
