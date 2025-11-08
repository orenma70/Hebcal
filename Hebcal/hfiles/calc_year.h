#ifndef CALC_YEAR_H
#define CALC_YEAR_H

short calc_year(DateTime now);
short szfh_haft(bool Haber, short week_ptr_parasha, char *PP, short SZFHindex2);
void pesach_haft(short dd, short week_ptr_parasha, char *PP);
bool is_Meuberet(short Meuberet, short week_ptr_parasha, short Siman);

#endif
