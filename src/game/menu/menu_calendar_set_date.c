#include "game/display_groups.h"

/* The caller obtains the three calendar fields from func_001dc580. */
void func_001c2280(struct W6DisplayCollection *calendar, int year, int month, int day)
{
    calendar->year = year;
    calendar->month = month;
    calendar->day = day;
}
