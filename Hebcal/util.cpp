

#include "hfiles/AmudJerusalem.h"
#include "hfiles/SunriseJerusalem.h"
#include "hfiles/SunsetJerusalem.h"
#include "hfiles/TalitJerusalem.h"
#include "util.h"
#include "hfiles/DateTime.h"
#include "Hebcaltables.h"


extern DateTime now;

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

bool parse_date(String dateStr) {
  //if (dateStr.length() != 10 || dateStr.charAt(2) != '/' || dateStr.charAt(5) != '/') {
  //  return false;  // Invalid format
  //}
  short year, month, day, hour, minute;
  int firstSlash = dateStr.indexOf('/');                   // Find position of first '/'
  int secondSlash = dateStr.indexOf('/', firstSlash + 1);  // Find position of second '/'

  //Serial.println(dateStr);
  //Serial.println(String(dateStr.length()));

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
    hour=0;
    minute=0;

    if (dateStr.length() == 8) {
      hour = 12;   // Default hour if not provided
      minute = 0;  // Default minute if not provided
      setRGBled('R');
    } else if (dateStr.length() >= 10) {
      setRGBled('B');
      hour = (dateStr.substring(6, 8)).toInt();     // Extract hour
      minute = (dateStr.substring(8, 10)).toInt();  // Extract minute
    }
  }


  if (year < 100)
    year += 2000;

  now = { day, month, year, hour, minute, 0 };

  return true;
  // Validate range
  //if (day < 1 || day > 31 || month < 1 || month > 12 || year < 1000 || year > 9999) {
  //  return false;  // Invalid date values
  //}
}


void setRGBled(char color) {
  #if ARDUINO_TYPE == 1 // nano 33 BLE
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
  #elif ARDUINO_TYPE == 2 // Nano 33 IoT
  switch (color) {
    case 'R': digitalWrite(LED_BUILTIN, LOW); break;  // Red
    case 'G': digitalWrite(LED_BUILTIN, LOW); break;  // Green
    case 'B': digitalWrite(LED_BUILTIN, LOW); break;  // Blue
    case 'K': digitalWrite(LED_BUILTIN, HIGH); break;  // Blue    
    default: break;                            // Do nothing if an unknown color is passed
  }  

#endif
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

void stradd(char *destination, const char *source, char character, int count) {
  for (int i = 0; i < count; ++i) {
    strncat(destination, &character, 1);  // Add the character 'count' times
  }
  strcat(destination, source);  // Concatenate source string
}

void stradd2(char *destination, const char *source, const char *extra, int count) {
  for (int i = 0; i < count; ++i) {
    strcat(destination, extra);  // Add the extra string 'count' times
  }
  strcat(destination, source);  // Concatenate source string
}


String formatTime(String timeStr) {
  return timeStr.substring(0, 2) + timeStr.substring(3, 5);
}

String formatDate() {
  String dateStr = String(__DATE__);       // Convert __DATE__ to String
  String month = dateStr.substring(0, 3);  // "Feb"
  String day = dateStr.substring(4, 6);    // "25"
  String year = dateStr.substring(7, 11);  // "2025"

  // Map month names to numbers
  String monthNumber = "";
  if (month == "Jan") monthNumber = "01";
  else if (month == "Feb") monthNumber = "02";
  else if (month == "Mar") monthNumber = "03";
  else if (month == "Apr") monthNumber = "04";
  else if (month == "May") monthNumber = "05";
  else if (month == "Jun") monthNumber = "06";
  else if (month == "Jul") monthNumber = "07";
  else if (month == "Aug") monthNumber = "08";
  else if (month == "Sep") monthNumber = "09";
  else if (month == "Oct") monthNumber = "10";
  else if (month == "Nov") monthNumber = "11";
  else if (month == "Dec") monthNumber = "12";

  // Format the final string as DDMMYY
  return day + monthNumber + year.substring(2, 4);  // E.g., "250225"
}

std::string Convert_year2letters(short year) {
  char Hyear[14];
  short inx;
  short len;  // Get the length
  // 1000
  inx = floor(year / 1000) - 1;
  strcpy(Hyear, hebrew_letters[inx]);
  strcat(Hyear, "'");
  year = year - (inx + 1) * 1000;


  // 100
  while (year >= 100) {

    if (year >= 400) {
      stradd(Hyear, hebrew_letters[21]);
      year -= 400;
    } else if (year >= 300) {
      stradd(Hyear, hebrew_letters[20]);
      year -= 300;
    } else if (year >= 200) {
      stradd(Hyear, hebrew_letters[19]);
      year -= 200;
    } else if (year >= 100) {
      stradd(Hyear, hebrew_letters[19]);
      year -= 100;
    }
  }

  if (year) {
    if (year >= 10) {
      inx = floor(year / 10) - 1;
      stradd(Hyear, hebrew_letters[9 + inx]);
      year = year - (inx + 1) * 10;
    }

    if (year)
      stradd(Hyear, hebrew_letters[year - 1]);
  }

  insert_quote_before_last_utf8_char(Hyear);

  return Hyear;
}

void duplicate_last_utf8_char(char *str) {
  int len = strlen(str);
  if (len == 0) return;  // Prevent buffer overflow

  // Find the start of the last UTF-8 character
  int last_char_index = len - 1;
  while (last_char_index > 0 && (str[last_char_index] & 0xC0) == 0x80) {
    last_char_index--;  // Move back to the start of the last character
  }

  // Duplicate the last character
  int bytes_to_copy = len - last_char_index;

  strncpy(str + len, str + last_char_index, bytes_to_copy);
  str[len - 1] = '"';               // Null-terminate
  str[len + bytes_to_copy] = '\0';  // Null-terminate
}

void insert_quote_before_last_utf8_char(char *str) {
  int len = strlen(str);
  if (len == 0) return;  // Nothing to modify

  // Find the start of the last UTF-8 character
  int last_char_index = len - 1;
  while (last_char_index > 0 && (str[last_char_index] & 0xC0) == 0x80) {
    last_char_index--;  // Move back to the start of the last character
  }


  // Shift characters to the right to make space for `"`
  memmove(&str[last_char_index + 1], &str[last_char_index], len - last_char_index + 1);

  // Insert the `"` before the last character
  str[last_char_index] = '"';
}



std::string day_info_str(short dd, short mm, short day_ptr, bool Meuberet, short Ner_chanuka, short Omer,short Avot) {

  char Line6[80] = "",temp[2];

  if ( ((dd == 1) && mm ) || ((dd == 30) && (mm != 2)) ) {
    if (day_ptr == 7)
      stradd(Line6, Haftara3[4]);
    else
      stradd(Line6, Haftara3[3]);
  }



  if (mm == 0) {    // תשרי
    if (dd == 1) {  //    ראש השנה א
      stradd(Line6, Haftara1[0]);
    } else if (dd == 2) {  // ראש השנה ב
      stradd(Line6, Haftara1[1]);
    } else if ((dd == 3) && (day_ptr != 7)) {  // צום גדליה
      stradd(Line6, Haftara1[2]);
    } else if ((dd == 4) && (day_ptr == 1)) {  // צום גדליה דחוי
      stradd(Line6, Haftara1[2]);
      stradd(Line6, Haftara9[2], ' ', 1);
    } else if ((dd < 10) && (dd > 2) && (day_ptr == 7)) {  // שבת שובה
      stradd(Line6, Haftara5[1]);
    } else if (dd == 10) {  // יום כיפור
      stradd(Line6, Haftara11[0]);
    } else if (dd == 15) {  // סכות א
      stradd(Line6, "סכות א");
    } else if ((dd > 15) && (dd < 22)) {  // חול המועד
      if (day_ptr == 7) {
        stradd(Line6, "שבת");
        stradd(Line6, Haftara1[6], ' ', 1);
      } else {
        stradd(Line6, Haftara1[6]);
      }
    } else if (dd == 22) {  // יום כיפור
      stradd(Line6, Haftara1[7]);
    }
    if ((dd>22) || ((dd>10) && (dd<15)) || (dd==9))
      stradd(Line6, Haftara9[1]);  
  }
  if (mm == 1) {  // חשון
    if (dd == 7) {
      stradd(Line6, Haftara2[3]);
      stradd(Line6, Haftara2[2], ' ', 1);
    }
  }


  if (mm == 2) {  // כסלו

    if (Ner_chanuka > 0) {

      stradd(Line6, Haftara3[0]);
      stradd(Line6, hebrew_numbers[Ner_chanuka - 1], ' ', 1);
      if (dd == 30) {
        if (day_ptr == 7)
          stradd(Line6, Haftara3[4], ' ', 1);
        else
          stradd(Line6, Haftara3[3], ' ', 1);
      }
      stradd(Line6, Haftara9[1],' ',1);
    }
    //if (dd == 25) {      
    //  stradd(Line6, "נר ראשון");
    //}
  }
  if (mm == 3) {  // טבת

    if (Ner_chanuka) {

      stradd(Line6, Haftara3[0]);
      stradd(Line6, hebrew_numbers[Ner_chanuka - 1], ' ', 1);

      if (dd == 1) {
        if (day_ptr == 7)
          stradd(Line6, Haftara3[4], ' ', 1);
        else
          stradd(Line6, Haftara3[3], ' ', 1);
      }

      stradd(Line6, Haftara9[1],' ',1);
    }
    if (dd == 10) {
      stradd(Line6, Haftara4[0]);
    }
  }
  if (mm == 4) {  // שבט
    if (dd == 15) {
      stradd(Line6, Haftara11[1]);
      stradd(Line6, Haftara9[1],' ',1);
    }
  }

  if (Meuberet) {
    if (mm == 5) {  // אדר א
      if ((dd == 14) || (dd == 15)){
        stradd(Line6, "פורים קטן");
        stradd(Line6, Haftara9[1],' ',1);
      }
        
    }
  }
  if (mm == (5 + Meuberet)) {  // אדר סמוך לניסן
    if ((dd == 13) && (day_ptr!=7))
      stradd(Line6, Haftara4[2]);
    if ((dd == 11) && (day_ptr==5)){      
      stradd(Line6, Haftara4[2]);
      stradd(Line6, Haftara9[3]);
    }
      


    if (dd == 14)
      stradd(Line6, Haftara6[0]);
    if (dd == 15)
      stradd(Line6, "שושן פורים");
    if ((dd == 14) || (dd == 15))
      stradd(Line6, Haftara9[1],' ',1);
  }
  if (mm == (6 + Meuberet)) {  //   ניסן
   if ((dd == 13) && (day_ptr==6))
      stradd(Line6, " ביעור חמץ");  
    if ((dd == 14) && (day_ptr!=7))
      stradd(Line6, "ערב פסח - ביעור חמץ");
    if (dd == 15)
      stradd(Line6, "פסח יום טוב א ");
    if (dd == 21)
      stradd(Line6, "שביעי של פסח");
    if ((dd > 15) && (dd < 21)) {
      if (day_ptr == 7)
        stradd(Line6, "שבת חול המועד פסח");
      else
        stradd(Line6, "חול המועד פסח");
    }
    stradd(Line6, Haftara9[1],' ',1);
  }
  if (mm == (7 + Meuberet)) {  //   אייר
    if (((dd == 3)||(dd == 2)) && (day_ptr==4)){
      stradd(Line6, Haftara8[1]);
      stradd(Line6, Haftara9[3]);
    }
    if (((dd == 4)||(dd == 3)) && (day_ptr==5)){
      stradd(Line6, Haftara8[0]);
      stradd(Line6, Haftara9[3]);
    }     
    if (((dd == 5)) && (day_ptr==2)){
      stradd(Line6, Haftara8[1]);
      stradd(Line6, Haftara9[2]);
    }      
    if (((dd == 6)) && (day_ptr==3)){
      stradd(Line6, Haftara8[0]);
      stradd(Line6, Haftara9[2]);
    }       

    if ((dd == 4) && (day_ptr==4))
      stradd(Line6, " יום הזכרון ");             
    if ((dd == 5) && (day_ptr==5)){
      stradd(Line6, Haftara8[1]);        
      stradd(Line6, Haftara9[1],' ',1);
    }
    if (dd == 14){
      stradd(Line6, Haftara7[0]);
      stradd(Line6, Haftara6[1]);     
      stradd(Line6, Haftara9[1]);  
    }
  }
  if (mm == (8 + Meuberet)) {  //   סיון
    if (dd == 6)
      stradd(Line6, " חג שבועות ");

    if ((dd>1) && (dd<=12) && (dd!=6))
      stradd(Line6, Haftara9[1]);  
  }
  if (mm == (9 + Meuberet)) {  //   תמוז
    if ((dd == 17) && (day_ptr!=7))
      stradd(Line6, Haftara10[0]);

    if ((dd == 18) && (day_ptr==1)){
      stradd(Line6, Haftara10[0]); 
      stradd(Line6, Haftara9[2]); 
    }             
  }

  if (mm == (10 + Meuberet)) {  //   אב
    if ((dd == 9) && (day_ptr!=7))
      stradd(Line6, Haftara9[1]);
    if ((dd == 10) && (day_ptr==1)){
      stradd(Line6, Haftara9[1]);
      stradd(Line6, Haftara9[2]);
    }
    if (dd == 15){
      stradd(Line6, Haftara11[2],' ',1);
      stradd(Line6, Haftara9[1],' ',1);
    }
  }  

  if (mm == (11 + Meuberet)) {  //   אלול
    if (dd==29)
      stradd(Line6, Haftara9[1]);
  }
  if (Omer){      
    stradd(Line6, hebrew_numbers[Omer-1],' ',1);    
    stradd(Line6, " ימים לעומר ");
               
  }

  if ( (Avot>0) && (day_ptr==7)){
    stradd(Line6, Haftara8[2],' ',1);
    stradd(Line6, hebrew_numbers[Avot-1],' ',1);
  }

  return std::string(Line6);
}