#ifndef __PROGTEST__
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
typedef struct TDate
{
  unsigned       m_Year;
  unsigned short m_Month;
  unsigned short m_Day;
} TDATE;
TDATE makeDate ( unsigned       y,
                 unsigned short m,
                 unsigned short d )
{
  TDATE res = { y, m, d };
  return res;
}
bool  equalDate ( TDATE a,
                  TDATE b )
{
  return a . m_Year == b . m_Year
         && a . m_Month == b . m_Month
         && a . m_Day == b . m_Day;
}
#endif /* __PROGTEST__ */

// Returns number of days in a given month and year
// Returns -1 if given month is invalid
int countDaysMonth(TDATE date)
{
  bool isLeap = (date.m_Year % 4000 != 0) 
  && ((date.m_Year % 400 == 0) || ((date.m_Year % 4 == 0) 
  && (date.m_Year % 100 != 0)));

  switch (date.m_Month)
    {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return isLeap ? 29 : 28;
        default:
            return -1;
    }
}

// Function to validate a given month
bool validDate(TDATE date)
{
  unsigned short daysInMonth = countDaysMonth(date);

  return date.m_Year >= 1900 
  && date.m_Month >= 1 
  && date.m_Month <= 12
  && date.m_Day >= 1
  && date.m_Day <= daysInMonth;
}

// Returns 0 if same, -1 if a is after b, 1 if b is after a
int compareDates(TDATE a, TDATE b)
{
  if (a.m_Year > b.m_Year)
    return -1;
  if (a.m_Year < b.m_Year)
    return 1;
    // years are equal
  if (a.m_Month > b.m_Month)
    return -1;
  if (a.m_Month < b.m_Month)
    return 1;
  // months are equal
  if (a.m_Day > b.m_Day)
      return -1;
  if (a.m_Day < b.m_Day)
    return 1;
  // days are equal
  return 0;
}

// Function to calculate the day in week based of the given date
int dayInWeek(TDATE date) {
    static const int magic[] = {0,3,2,5,0,3,5,1,4,6,2,4};
    if (date.m_Month < 3) date.m_Year--;
    return (date.m_Year + date.m_Year/4 - date.m_Year/100 + date.m_Year/400 - date.m_Year/4000 + magic[date.m_Month-1] + date.m_Day) % 7;
}

// Func to help increase month when the last month is reached
void increaseMonth(int *month, int *year)
{
  if(++(*month) > 12)
  {
    *month = 1;
    (*year)++;
  }
}

// Func to help decrease month when the first month is reached
void decreaseMonth(int *month, int *year)
{
  if(--(*month) < 1)
  {
    *month = 12;
    (*year)--;
  }
}

bool countFriday13 ( TDATE from, TDATE to, long long int * cnt )
{
  // Check if cnt is a valid pointer and set it to zero
  if(!cnt) return false;
  *cnt = 0;

  // If either from or to is invalid or from is later than to, return false
  if(!validDate(from) || !validDate(to) || compareDates(from, to) == -1)
    return false;

  int currentYear = from.m_Year, currentMonth = from.m_Month;

  // If the 13th of the month already happened, just move to the next month
  if(from.m_Day > 13) 
    increaseMonth(&currentMonth, &currentYear);

  while(true)
  {
    TDATE temp = makeDate(currentYear, currentMonth, 13);
    //printf("Temp Y:%d | M:%d | D:%d", currentYear, currentMonth, 13);
    // If we are pass the to date, end the loop
    if(compareDates(temp, to) == -1)
      break;
    // If we are between from and to and the given day is friday, increase the count
    if(compareDates(temp, from) <= 0 && dayInWeek(temp) == 5) 
      (*cnt)++;
    increaseMonth(&currentMonth, &currentYear);
  }
  //printf("Friday Count: %lld\n", *cnt);
  return true;
}

bool prevFriday13 ( TDATE * date )
{
  if(!date || !validDate(*date)) 
    return false;

  int currentYear = date->m_Year, currentMonth = date->m_Month;

  // Friday 13th already happened, lets look to the previous month
  if(date->m_Day <= 13)
    decreaseMonth(&currentMonth, &currentYear);

  while(true)
  {
    // Previous friday 13th was before 1.1.1900
    if(currentYear < 1900)
      return false;
    if(dayInWeek(makeDate(currentYear, currentMonth, 13)) == 5)
    {
      date->m_Year = currentYear, date->m_Month = currentMonth, date->m_Day = 13;
      return true;
    }
    decreaseMonth(&currentMonth, &currentYear);
  }
  return false;
}

bool nextFriday13 ( TDATE * date )
{
  if(!date || !validDate(*date)) 
    return false;
  
  int currentYear = date->m_Year, currentMonth = date->m_Month;

  if(date->m_Day >= 13)
    increaseMonth(&currentMonth, &currentYear);  

  while(true)
  {
    if(dayInWeek(makeDate(currentYear, currentMonth, 13)) == 5)
    {
      date->m_Year = currentYear, date->m_Month = currentMonth, date->m_Day = 13;
      return true;
    }
    increaseMonth(&currentMonth, &currentYear);
  }
  return false;
}

#ifndef __PROGTEST__
int main ()
{
  long long int cnt;
  TDATE x;
  // compareDates tests
  assert(compareDates(makeDate(1900, 1, 2), makeDate(1900, 1 ,1)) == -1);
  assert(compareDates(makeDate(1900, 1, 2), makeDate(1900, 1 ,2)) == 0);
  assert(compareDates(makeDate(1900, 1, 1), makeDate(1900, 1 ,2)) == 1);

  // dayInWeek tests
  assert(dayInWeek(makeDate(2025, 11, 9)) == 0);

  assert(countFriday13 ( makeDate ( 3896, 1, 10 ), makeDate ( 4133, 2, 26 ), &cnt ) && cnt ==405LL);

  printf("Custom tests passed!.\n");
  printf("====================\n");

   assert ( countFriday13 ( makeDate ( 1900,  1,  1 ), makeDate ( 2025,  5,  1 ), &cnt )
            && cnt == 215LL );
   assert ( countFriday13 ( makeDate ( 1900,  1,  1 ), makeDate ( 2025,  6,  1 ), &cnt )
            && cnt == 215LL );
   assert ( countFriday13 ( makeDate ( 1900,  1,  1 ), makeDate ( 2025,  5, 13 ), &cnt )
            && cnt == 215LL );
   assert ( countFriday13 ( makeDate ( 1900,  1,  1 ), makeDate ( 2025,  6, 13 ), &cnt )
            && cnt == 216LL );
   assert ( countFriday13 ( makeDate ( 1904,  1,  1 ), makeDate ( 2025,  5,  1 ), &cnt )
            && cnt == 207LL );
   assert ( countFriday13 ( makeDate ( 1904,  1,  1 ), makeDate ( 2025,  6,  1 ), &cnt )
            && cnt == 207LL );
   assert ( countFriday13 ( makeDate ( 1904,  1,  1 ), makeDate ( 2025,  5, 13 ), &cnt )
            && cnt == 207LL );
   assert ( countFriday13 ( makeDate ( 1904,  1,  1 ), makeDate ( 2025,  6, 13 ), &cnt )
            && cnt == 208LL );
   assert ( countFriday13 ( makeDate ( 1905,  2, 13 ), makeDate ( 2025,  5,  1 ), &cnt )
            && cnt == 205LL );
   assert ( countFriday13 ( makeDate ( 1905,  2, 13 ), makeDate ( 2025,  6,  1 ), &cnt )
            && cnt == 205LL );
   assert ( countFriday13 ( makeDate ( 1905,  2, 13 ), makeDate ( 2025,  5, 13 ), &cnt )
            && cnt == 205LL );
   assert ( countFriday13 ( makeDate ( 1905,  2, 13 ), makeDate ( 2025,  6, 13 ), &cnt )
            && cnt == 206LL );
   assert ( countFriday13 ( makeDate ( 1905,  1, 13 ), makeDate ( 2025,  5,  1 ), &cnt )
            && cnt == 206LL );
   assert ( countFriday13 ( makeDate ( 1905,  1, 13 ), makeDate ( 2025,  6,  1 ), &cnt )
            && cnt == 206LL );
   assert ( countFriday13 ( makeDate ( 1905,  1, 13 ), makeDate ( 2025,  5, 13 ), &cnt )
            && cnt == 206LL );
   assert ( countFriday13 ( makeDate ( 1905,  1, 13 ), makeDate ( 2025,  6, 13 ), &cnt )
            && cnt == 207LL );
   assert ( countFriday13 ( makeDate ( 2025,  5, 13 ), makeDate ( 2025,  5, 13 ), &cnt )
            && cnt == 0LL );
   assert ( countFriday13 ( makeDate ( 2025,  6, 13 ), makeDate ( 2025,  6, 13 ), &cnt )
            && cnt == 1LL );
   assert ( ! countFriday13 ( makeDate ( 2025, 11,  1 ), makeDate ( 2025, 10,  1 ), &cnt ) );
   assert ( ! countFriday13 ( makeDate ( 2025, 10, 32 ), makeDate ( 2025, 11, 10 ), &cnt ) );
   assert ( ! countFriday13 ( makeDate ( 2090,  2, 29 ), makeDate ( 2090,  2, 29 ), &cnt ) );
   assert ( countFriday13 ( makeDate ( 2096,  2, 29 ), makeDate ( 2096,  2, 29 ), &cnt )
            && cnt == 0LL );
   assert ( ! countFriday13 ( makeDate ( 2100,  2, 29 ), makeDate ( 2100,  2, 29 ), &cnt ) );
   assert ( countFriday13 ( makeDate ( 2000,  2, 29 ), makeDate ( 2000,  2, 29 ), &cnt )
            && cnt == 0LL );
   x = makeDate ( 2025, 6, 12 );
   assert ( prevFriday13 ( &x )
            && equalDate ( x, makeDate ( 2024, 12, 13 ) ) );
   x = makeDate ( 2025, 6, 12 );
   assert ( nextFriday13 ( &x )
            && equalDate ( x, makeDate ( 2025, 6, 13 ) ) );
   x = makeDate ( 2025, 6, 13 );
   assert ( prevFriday13 ( &x )
            && equalDate ( x, makeDate ( 2024, 12, 13 ) ) );
   x = makeDate ( 2025, 6, 13 );
   assert ( nextFriday13 ( &x )
            && equalDate ( x, makeDate ( 2026, 2, 13 ) ) );
   x = makeDate ( 2025, 6, 14 );
   assert ( prevFriday13 ( &x )
            && equalDate ( x, makeDate ( 2025, 6, 13 ) ) );
   x = makeDate ( 2025, 6, 14 );
   assert ( nextFriday13 ( &x )
            && equalDate ( x, makeDate ( 2026, 2, 13 ) ) );
   x = makeDate ( 2025, 2, 29 );
   assert ( ! prevFriday13 ( &x ) );
   x = makeDate ( 2025, 2, 29 );
   assert ( ! nextFriday13 ( &x ) );
   x = makeDate ( 1900, 3, 18 );
   assert ( ! prevFriday13 ( &x ) );
   x = makeDate ( 1900, 3, 18 );
   assert ( nextFriday13 ( &x )
            && equalDate ( x, makeDate ( 1900, 4, 13 ) ) );
  return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */
