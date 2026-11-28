#ifndef PROCESSING_H
#define PROCESSING_H

#include "marathon_result.h"

int to_seconds(day_time t);

int get_duration(marathon_result* element);

int process(marathon_result* array[], int size);

#endif

