#include "util.h"
#include "hfiles/DateTime.h"
#include "hfiles/calc_year.h"
#include "Hebcaltables.h"
#include "hfiles/SunriseJerusalem.h"
#include "hfiles/SunsetJerusalem.h"
#include "hfiles/TalitJerusalem.h"
#include "hfiles/AmudJerusalem.h"



short calc_year(DateTime now) {

  int i, y_ptr, SZFHrow;
  short Ner_chanuka=0,Omer=0,Avot=-1;
  short Calendar[383][7];
  std::string Hyear;
  //DateTime now = { 21, 2, 2025, 12, 0, 0 };      // dd/mm/yyyy hh:mm:ss
  DateTime now0 = { 3, 10, 2024, 18, 0, 0 };     // dd/mm/yyyy hh:mm:ss
  DateTime now4heb = { 3, 10, 2024, 18, 0, 0 };  // dd/mm/yyyy hh:mm:ss
  short Mptr0, Mprt12, days, Y4, Meuberet, SHK, day_ptr, week_ptr = 0, week_ptr_parasha = 0, week_ptr_haftara = 0, AccDays = 0;
  short HebMonthLen12[12] = { 30, 29, 30, 29, 30, 29, 30, 29, 30, 29, 30, 29 };
  short HebMonthLen13[13] = { 30, 29, 30, 29, 30, 30, 29, 30, 29, 30, 29, 30, 29 };
  short *MonLen, k, mm, dd, rosh, Siman, Nmonths, SZFHindex2 = 0, SZFHindex = 0, days_count = 0;
  bool ShowMonth = true, Haber = false, Hanucka = false, Hanucka2 = false, SZFHflag = false, save_porosho = false;  // False for All year calendar
  bool debug_p = false, summer = false;
  const char *P1, *P2;
  char PP[100], Line1[80], Line2[80], Line3[80], Line4[80], Line5[80], Line6[80];  // Ensure it's large enough
  short sunset_h, sunset_m, sunrise_h, sunrise_m, ss, sr, shabat_h, shabat_m, motsash_h, motsash_m;
  short shabat_offset[] = { -40, -20, -20, -30, -30 };  // 0 jerusalem 1 tel aviv 2 haifa 3 beer sheva 4 teveria
  short sunrise_offset[4][5] = { { 0,9, 10, -2, 8 }, { 0,7, 6, 4, 0 }, { 0,5, 3, 3, -1 }, { 0,7, 6, 4, 0 } };
  short sunset_offset[4][5] = { { 0,0, 0, -3, -8 }, { 0,0, 4, -3, -2 }, { 0,1, -1, -3, 1 }, { 0,0, 4, -3, -2 } };
  short ofek = 0,temp;  // 1 tel aviv 2 haifa 3 beer sheva 4 teveria
  short d = now.day, m = now.month, y = now.year,sso=0,sro=0;

  temp = (m - 1) * 31 + d - 1;
 

  sro=sunrise_offset[(m - 1) / 3][ofek];
  sso=sunset_offset[(m - 1) / 3][ofek];

 

  sr = SunriseJerusalem[(m - 1) * 31 + d - 1]+sro;
  ss = SunsetJerusalem[(m - 1) * 31 + d - 1] +sso;

  //Serial.println("sr:" + String(sr));
  //Serial.println("ss:" + String(ss));

  summer = is_summer_clock(d, m, y);
  if (summer) {
    ss += 60;
    sr += 60;
  }

  sunset_h = floor(ss / 60);
  sunset_m = ss - sunset_h * 60;

  sunrise_h = floor(sr / 60) ;
  sunrise_m = sr - sunrise_h * 60;

 
  shabat_h = floor((ss + shabat_offset[ofek]) / 60);
  shabat_m = ss + shabat_offset[ofek] - shabat_h * 60;
  motsash_h = floor((ss + 40) / 60);
  motsash_m = (ss + 40) - motsash_h * 60;

  
  now4heb = now;


  setRGBled('B');
  if ((now.hour * 60 + now.minute) >= ((12 + sunset_h) * 60 + sunset_m)) {
    setRGBled('R');
    now4heb.add_day();
    d = now4heb.day;
  };

  y_ptr = y - now0.year;
  if (100 * m + d < 100 * Month[y_ptr] + Day[y_ptr]) {
    y_ptr--;
    Mptr0 = Month[y_ptr] - Month_buffer[0];
  } else
    Mptr0 = Month[y_ptr] - Month_buffer[0] + 12;
  Y4 = now0.year + y_ptr + 1;



  Month_len[6] = (((Y4 % 400) == 0) || (((Y4 % 4) == 0) && ((Y4 % 100) != 0))) ? 29 : 28;

  Mprt12 = (m + 4);
  days = d - Day[y_ptr];

  while (Mptr0 < Mprt12)
    days += Month_len[Mptr0++];

  Siman = YearSign[y_ptr];
  SHK = (Siman / 10) % 10;

  Meuberet = Meuberet_arr[y_ptr];

  MonLen = Meuberet ? HebMonthLen13 : HebMonthLen12;

  Nmonths = 12 + Meuberet;

  if (SHK == 3)
    MonLen[1] = 30;
  else if (SHK == 8)
    MonLen[2] = 29;

  day_ptr = (YearSign[y_ptr] % 10);
  rosh = day_ptr;

  for (mm = 0; mm < Nmonths; mm++) {

    for (dd = 1; dd <= MonLen[mm]; dd++) {

      if (debug_p)
        Calendar[week_ptr][day_ptr - 1] = dd;




      if (day_ptr == 7) {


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
              Serial.println(" חול המועד");
          }

        } else if ((week_ptr == 3) && (dd == 22)) {
          if (debug_p)
            Serial.println("שמחת תורה");
        }

        else {

          if (((dd == 1) && (mm == (5 + Meuberet))) || ((dd >= 25) && (mm == (4 + Meuberet)))) {  // א אדר שסמוך לניסן או בשבוע שלפני בשבט שבת שקלים
            SZFHflag = true;                                                                      // תחילת ארסע השבתות שזפה +הפסקה + שבת הגדול

            if ((dd == 27) || (dd == 29))  // בו או דד
              SZFHrow = 0;
            else if (dd == 25)
              SZFHrow = 1;
            else
              SZFHrow = 2;  // ז-טו הפסקה בשבת שלישית  שקלים זכור הפסקה
          }

          Haber = is_Meuberet(Meuberet, week_ptr_parasha, Siman);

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
            stradd(PP, P1, '+', 1);

            P2 = Haftara[week_ptr_haftara];
            strcat(PP, P2);
          } else if ((mm == (6 + Meuberet)) && ((dd <= 21) && (dd >= 15))) {  // Nisan
            pesach_haft(dd, week_ptr_parasha, PP);
            week_ptr_parasha--;
          } else if (SZFHflag) {  // Nisan


            if (SZFHarray[SZFHrow][SZFHindex]) {
              // Serial.println("SZFHflag " + String(SZFHflag) + " SZFHindex2 " + String(SZFHindex2) + " SZFHindex " + SZFHindex + " SZFHrow " + String(SZFHrow) + " ZZ" + String(SZFHarray[SZFHrow][SZFHindex]) );
              SZFHindex2 = szfh_haft(Haber, week_ptr_parasha, PP, SZFHindex2);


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
            stradd(PP, P1, ' ', 1);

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


          if (save_porosho) {
            strcpy(Line3, Parasha[week_ptr_parasha]);
            stradd(Line3, Haftara[week_ptr_parasha], ' ', 2);
            strcpy(Line5, PP);
            save_porosho = false;
          }

          //if (debug_p)
          //  Serial.println(String(P1).c_str());

          week_ptr_parasha++;
          week_ptr_haftara = week_ptr_parasha;
        }
        week_ptr++;

        if (debug_p)
          Serial.println(PP);
      }

      if (Ner_chanuka)
          Ner_chanuka++;

      if ((mm==2)&&(dd==25))
         Ner_chanuka++;

      if (Ner_chanuka > Chanuka_Days)
          Ner_chanuka = 0;
      
      if (Omer)
          Omer++;

      if ((mm==(6+Meuberet))&&(dd==16))
         Omer++;

      if (Omer > Omer_Days)
          Omer = 0;

     if ( (Avot>-1) && (day_ptr==7))
          Avot++;

      if ((mm==(6+Meuberet))&&(dd>16)&&(day_ptr==7)&&(Avot<0))
         Avot++;

      if (Avot > 6)
          Avot = -1;


          
      
      if (days_count == days) {      

        Hyear = day_info_str(dd, mm, day_ptr, Meuberet,Ner_chanuka,Omer,Avot);
        strcpy(Line6, Hyear.c_str());        
        //strcpy(Line6, " * "); 
        if (day_ptr < 7)
          save_porosho = true;
        else {
          strcpy(Line3, Parasha[week_ptr_parasha - 1]);
          stradd(Line3, Haftara[week_ptr_parasha - 1], ' ', 2);
          strcpy(Line5, PP);
        }
        setRGBled('G');

        strcpy(Line1, Yom[day_ptr - 1]);
        stradd(Line1, hebrew_numbers[dd - 1], ' ', 1);
        stradd(Line1, Meuberet ? Hodesh13[mm] : Hodesh12[mm], ' ', 1);

        Hyear = Convert_year2letters(y_ptr + 5785);
        stradd(Line1, Hyear.c_str(), ' ', 1);

        Hyear = Convert_year2letters(y_ptr + 2336);
        stradd(Line1, Hyear.c_str(), ' ', 1);

        //stradd(Line1, shana[y_ptr], ' ', 1);

        stradd(Line1, String(now.day).c_str(), ' ', 2);
        stradd(Line1, String(now.month).c_str(), '.', 1);
        stradd(Line1, String(now.year).c_str(), '.', 1);

        strcpy(Line2, " Time - ");

        stradd2(Line2, String(now.hour).c_str(), (now.hour < 10) ? "0" : "", 1);
        stradd2(Line2, String(now.minute).c_str(), (now.minute < 10) ? ":0" : ":", 1);
        stradd2(Line2, String(now.second).c_str(), (now.second < 10) ? ":0" : ":", 1);

        if ((day_ptr == 6) || (day_ptr == 7)){
          strcpy(Line4, " כניסת שבת ");
          stradd(Line4, String(shabat_h).c_str());
          stradd2(Line4, String(shabat_m).c_str(), (shabat_m < 10) ? ":0" : ":", 1);
          stradd(Line4, " מוצאי שבת ");
          stradd(Line4, String(motsash_h).c_str());
          stradd2(Line4, String(motsash_m).c_str(), (motsash_m < 10) ? ":0" : ":", 1);          
        } else{
          strcpy(Line4, " זריחה ");
          stradd(Line4, String(sunset_h).c_str());
          stradd2(Line4, String(sunset_m).c_str(), (sunset_m < 10) ? ":0" : ":", 1);
          stradd(Line4, " שקיעה ");
          stradd(Line4, String(sunrise_h).c_str());
          stradd2(Line4, String(sunrise_m).c_str(), (sunrise_m < 10) ? ":0" : ":", 1);               
        }       
      }
      
      day_ptr++;
      if (day_ptr == 8)
        day_ptr = 1;

      days_count++;
    }
  }



  Serial.println("Day Info");
  Serial.println("+-----------------+");
  Serial.println(Line1);
  Serial.println(Line2);
  Serial.println(Line3);
  Serial.println(Line4);
  Serial.println(Line5);
  Serial.println(Line6);
  Serial.println("+-----------------+");

  return days;
}



bool is_Meuberet(short Meuberet, short week_ptr_parasha, short Siman) {
  bool Haber;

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
  return Haber;
}

void pesach_haft(short dd, short week_ptr_parasha, char *PP) {
  const char *P1, *P2;

  // Ensure PP has enough space to hold the result, assuming max size.
  PP[0] = '\0';  // Clear PP initially

  if (dd == 15) {  // Peshach 1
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
}


short szfh_haft(bool Haber, short week_ptr_parasha, char *PP, short SZFHindex2) {
  const char *P1, *P2;

  // Ensure PP has enough space to hold the result, assuming max size.
  PP[0] = '\0';  // Clear PP initially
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

  stradd(PP, P1, ' ', 1);
  stradd(PP, P2, ' ', 1);
  return SZFHindex2;
}