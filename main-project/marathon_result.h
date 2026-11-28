#ifndef MARATHON_RESULT_H
#define MARATHON_RESULT_H

#include "constants.h"

struct day_time
{
    int hours;
    int minutes;
    int seconds;
};

struct person
{
    char first_name[MAX_STRING_SIZE];
    char middle_name[MAX_STRING_SIZE];
    char last_name[MAX_STRING_SIZE];
};

struct marathon_result
{
    int number;
    person participant;
    day_time start;
    day_time finish;
    char club[MAX_STRING_SIZE];
};

#endif