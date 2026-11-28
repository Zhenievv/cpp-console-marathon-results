#include <iostream>
using namespace std;

#include "marathon_result.h"
#include "file_reader.h"
#include "constants.h"

int main()
{
    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №1. Результаты марафона\n";
    cout << "Автор: Евгений Солодухин\n\n";
    marathon_result* results[MAX_FILE_ROWS_COUNT];

    int size;

    try
    {
        read("data.txt", results, size);
        for(int i = 0; i < size; i++)
        {
            cout << results[i]->number << "\n";
            cout << results[i]->participant.last_name << "\n";
            cout << results[i]->participant.first_name << "\n";
            cout << results[i]->participant.middle_name << "\n";
            cout << results[i]->start.hours << "\t" << results[i]->start.minutes << "\t" << results[i]->start.seconds << "\n";
            cout << results[i]->finish.hours << "\t" << results[i]->finish.minutes << "\t" << results[i]->finish.seconds << "\n";
            cout << "\n";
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
