#ifndef SORTING_H
#define SORTING_H

#include "marathon_result.h"

void bubble_sort(marathon_result* array[], int size, int (*compare)(marathon_result*, marathon_result*));
void quick_sort(marathon_result* array[], int size, int (*compare)(marathon_result*, marathon_result*));

int compare_by_time(marathon_result* a, marathon_result* b);

int compare_by_club_and_name(marathon_result* a, marathon_result* b);

#endif