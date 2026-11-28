#ifndef FILTER_H
#define FILTER_H

#include "marathon_result.h"

marathon_result** filter(marathon_result* array[], int size, bool(*check)(marathon_result* element), int& result_size);

bool check_marathon_result_by_club(marathon_result* element);

bool check_marathon_result_by_time(marathon_result* element);

#endif