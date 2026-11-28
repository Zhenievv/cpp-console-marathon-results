#include "processing.h"

int to_seconds(day_time t)
{
    return t.hours * 3600 + t.minutes * 60 + t.seconds;
}

int get_duration(marathon_result* element)
{
    return to_seconds(element->finish) - to_seconds(element->start);
}

int process(marathon_result* array[], int size)
{
    int min = get_duration(array[0]);
    for(int i; i < size; i++)
    {
        int current = get_duration(array[i]);
        if(current < min)
        {
            min = current;
        }
    }
    return min;
}