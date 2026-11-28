#include "filter.h"
#include "processing.h"
#include <cstring>

marathon_result** filter(marathon_result* array[], int size, bool(*check)(marathon_result* element), int& result_size)
{
    marathon_result** result = new marathon_result*[size];
    result_size = 0;
    for(int i = 0; i < size; i++)
    {
        if(check(array[i]))
        {
            result[result_size++] = array[i];
        }
    }
    return result;
}

bool check_marathon_result_by_club(marathon_result* element)
{
    return strcmp(element->club, "Спартак") == 0;
}

bool check_marathon_result_by_time(marathon_result* element)
{
    return get_duration(element) < 2 * 3600 + 50 * 60;
}
