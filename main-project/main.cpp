#include <iostream>
#include <iomanip>
using namespace std;

#include "marathon_result.h"
#include "file_reader.h"
#include "constants.h"
#include "filter.h"
#include "processing.h"
#include "sorting.h"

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
        cout << "4)Сортировка данных\n";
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
            case 4:
            {
                void (*sort_methods[])(marathon_result*[], int, int (*)(marathon_result*, marathon_result*)) = { bubble_sort, quick_sort };
			    int (*compare_functions[])(marathon_result*, marathon_result*) = { compare_by_time, compare_by_club_and_name };

                cout << "\nВыберите способ сортировки\n";
                cout << "1)Обменом (buble sort)\n";
                cout << "2)Быстрая (quick sort)\n";
                cout << "\nВведите номер выбранного пункта: ";
                int digit_1;
                cin >> digit_1;

                cout << "\nВыберите критерий сортировки\n";
                cout << "1)По возрастанию времени забега\n";
                cout << "2)По возрастанию клуба, затем фамилии";
                cout << "\nВведите номер выбранного пункта: ";
                int digit_2;
                cin >> digit_2;
                cout << "\n";
                if (digit_1 < 1 || digit_1 > 2 || digit_2 < 1 || digit_2 > 2)
			    {
				    throw "Некорректный выбор метода или критерия";
			    }
                void (*sort_function)(marathon_result*[], int, int (*)(marathon_result*, marathon_result*)) = sort_methods[digit_1 - 1];
			    int (*compare_function)(marathon_result*, marathon_result*) = compare_functions[digit_2 - 1];
			    sort_function(results, size, compare_function);
			    cout << "***** Отсортированные данные *****\n\n";
			    for (int j = 0; j < size; j++)
			    {
				    output(results[j]);
			    }
			    break;
            }

            default:
                throw "Такого номера нет";
        }
        if(check_func)
        {
            int new_size;
			marathon_result** filtered = filter(results, size, check_func, new_size);
			for (int k = 0; k < new_size; k++)
			{
				output(filtered[k]);
			}
			delete[] filtered;
        }

        for(int u = 0; u < size; u++)
        {
            delete results[u];
        }
    }
    catch(const char* error)    
    {
        cout << error << "\n";
    }
    return 0;
}
