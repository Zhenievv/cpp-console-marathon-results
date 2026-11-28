#include <iostream>
#include <iomanip>
using namespace std;

#include "marathon_result.h"
#include "file_reader.h"
#include "constants.h"
#include "filter.h"
#include "processing.h"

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

        bool (*check_func)(marathon_result*) = NULL;

        cout << "\nВыберите способ фильтрации:\n";
        cout << "1)Участники из клуба 'Спартак'\n";
        cout << "2)Участники, у которых время забега лучше 2:50:00\n";
        cout << "3)Лучшее время забега\n";
        cout << "\nВведите номер выбранного пункта: ";
        int digit;
        cin >> digit;
        cout << "\n";

        switch(digit)
        {
            case 1:
            {
                check_func = check_marathon_result_by_club;
                cout << "***** Участники из клуба 'Спартак' *****\n";
            break;
            }
            case 2:
            {
                check_func = check_marathon_result_by_time;
                cout << "***** Участники с результатом лучше 2:50:00 *****\n";
            break;
            }
            case 3:
            {
                int seconds = process(results, size);
                cout << "***** Лучшее время забега *****\n";
                output_time(seconds);
                cout << "\n";
            break;
            }
            default:
                throw "Такого номера нет";
        }
        if(check_func)
        {
            int new_size;
			marathon_result** filtered = filter(results, size, check_func, new_size);
			for (int j = 0; j < new_size; j++)
			{
				output(filtered[j]);
			}
			delete[] filtered;
        }

        for(int k = 0; k < size; k++)
        {
            delete results[k];
        }
    }
    catch(const char* error)    
    {
        cout << error << "\n";
    }
    return 0;
}
