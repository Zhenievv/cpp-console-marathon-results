#include "sorting.h"
#include "processing.h"
#include <cstring>

void bubble_sort(marathon_result* array[], int size, int (*compare)(marathon_result*, marathon_result*))
{
    for(int i = 0; i < size - 1; i++)
    {
        for(int j = 0; j < size - 1 - i; j++)
        {
            if(compare(array[j], array[j + 1]) > 0)
            {
                marathon_result* tmp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = tmp;
            }
        }
    }
}

static void quick_sort_range(marathon_result* array[], int left, int right, int (*compare)(marathon_result*, marathon_result*))
{
    int i = left;
    int j = right;
    marathon_result* mid = array[(left + right) / 2];
    while(i <= j)
    {
        while (compare(array[i], mid) < 0) i++;
        while (compare(array[j], mid) > 0) j--;
        if(i <= j)
        {
            marathon_result* tmp = array[i];
            array[i] = array[j];
            array[j] = tmp;
            i++;
            j--;
        }
    }
}

void quick_sort(marathon_result* array[], int size, int (*compare)(marathon_result*, marathon_result*))
{
    if(size > 1)
    {
        quick_sort_range(array, 0, size - 1, compare);
    }
}

int compare_by_time(marathon_result* a, marathon_result* b)
{
    return get_duration(a) - get_duration(b);
}

int compare_by_club_and_name(marathon_result* a, marathon_result* b)
{
    int result = strcmp(a->club, b->club);
    if(result != 0)
    {
        return result;
    }
    return strcmp(a->participant.last_name, b->participant.last_name);
}