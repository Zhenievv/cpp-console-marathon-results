#include "file_reader.h"
#include "constants.h"

#include <fstream>
#include <cstdio>

static day_time convert(char* str)
{
    day_time result;
    sscanf(str, "%d:%d:%d", &result.hours, &result.minutes, &result.seconds);
    return result;
}

void read(const char* file_name, marathon_result* array[], int& size)
{
    std::ifstream file(file_name);
    if(file.is_open())
    {
        size = 0;
        char tmp_buffer[MAX_STRING_SIZE];
        int number;
        while(file >> number)
        {
            marathon_result* item = new marathon_result;
            item->number = number;
            file >> item->participant.last_name;
            file >> item->participant.first_name;
            file >> item->participant.middle_name;
            file >> tmp_buffer;
            item->start = convert(tmp_buffer);
            file >> tmp_buffer;
            item->finish = convert(tmp_buffer);
            file.get();
            file.getline(item->club, MAX_STRING_SIZE);
            array[size++] = item;
        }
        file.close();
    }
    else
    {
        throw "Ошибка открытия файла";
    }
}       