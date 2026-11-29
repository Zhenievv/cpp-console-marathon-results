#include <iostream>

#include "../main-project/marathon_result.h"
#include "../main-project/processing.h"

using namespace std;

static int total = 0;
static int failed = 0;

void check(const char* test_name, int expected, int actual)
{
    total++;
    if(expected == actual)
    {
        cout << "Пройден: " << test_name << "\n";
    }
    else
    {
        failed++;
        cout << "Провален: " << test_name << ": ожидалось " << expected << ", получено " << actual << "\n";
    }
}

marathon_result make_result(int start_h, int start_m, int start_s, int finish_h, int finish_m, int finish_s)
{
    marathon_result r = {};
    r.start.hours = start_h;
	r.start.minutes = start_m;
	r.start.seconds = start_s;
	r.finish.hours = finish_h;
	r.finish.minutes = finish_m;
	r.finish.seconds = finish_s;
	return r;
}

void test_1()
{
    marathon_result a = make_result(9, 0, 0, 11, 0, 0);    // 7200 с
	marathon_result b = make_result(10, 0, 0, 12, 0, 0);   // 7200 с
	marathon_result* array[] = {&a, &b};
	check("одинаковые результаты", 7200, process(array, 2));
}

void test_2()
{
    marathon_result a = make_result(9, 0, 0, 11, 45, 12); // 9912 с
	marathon_result* array[] = {&a};
	check("один участник", 9999, process(array, 1));
}

void test_3()
{
    marathon_result a = make_result(9, 0, 0, 11, 30, 0);   // 9000 с
	marathon_result b = make_result(9, 0, 0, 12, 0, 0);    // 10800 с
	marathon_result* array[] = {&a, &b};
	check("лучший результат первый", 9000, process(array, 2));
}

int main()
{
    test_1();
    test_2();
    test_3();
}