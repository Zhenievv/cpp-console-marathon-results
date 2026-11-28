#include <iostream>
#include <iomanip>
using namespace std;

#include "marathon_result.h"
#include "file_reader.h"
#include "constants.h"

int to_seconds(day_time t)
{
    return t.hours * 3600 + t.minutes * 60 + t.seconds;
}

void output_time(int total)
{
    cout << setfill('0') << setw(2) << total / 3600 << ":"
         << setw(2) << total % 3600 / 60 << ":"
         << setw(2) << total % 60 << setfill(' ');
}

void output(marathon_result* r)
{
    cout << "Номер...........: " << r->number << "\n";
    cout << "Участник........: " << r->participant.last_name << "\t" 
         << r->participant.first_name << "\t" << r->participant.middle_name << "\n";
    cout << "Старт...........: ";
    output_time(to_seconds(r->start));
    cout << "\nФиниш...........: ";
    output_time(to_seconds(r->finish));
    cout << "\nРезультат.......: ";
    output_time(to_seconds(r->finish) - to_seconds(r->start));
    cout << "\nКлуб............: " << r->club << "\n\n";
}

int main()
{
    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №1. Результаты марафона\n";
    cout << "Автор: Евгений Солодухин\n";
    cout << "Группа: 26Пинж1д\n\n";
    marathon_result* results[MAX_FILE_ROWS_COUNT];

    int size;

    try
    {
        read("data.txt", results, size);
        cout << "***** Результаты марафона *****\n\n";
        for(int i = 0; i < size; i++)
        {
            output(results[i]);
        }
        for(int j = 0; j < size; j++)
        {
            delete results[j];
        }
    }
    catch(const char* error)    
    {
        cout << error << "\n";
    }
    return 0;
}
