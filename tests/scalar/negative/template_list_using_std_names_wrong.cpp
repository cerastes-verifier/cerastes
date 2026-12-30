// expect: error postcondition @ L20
// expect: error postcondition @ L30
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_using_std_names.cpp
// Pins: record 0084 C9 (i): the comparisons beside the using-directive are comparisons, and each claims one bound less.
#include <cerastes.h>
#include <chrono>
#include <ranges>
#include <string>

using namespace std;

int of_a_duration(int duration, int n)
    CERASTES_ENSURES(r, r == (duration < 10 ? 1 : 0))
{
    if (duration < 10 && n > 0)
    {
        return 1;
    }
    return 0;  // <- here
}

int of_a_range(int range, int view, int type, int n)
    CERASTES_ENSURES(r, r == (range < n && view < n && type < n ? 1 : 0))
{
    if (range < n && view < n && type < n && n > 0)
    {
        return 1;
    }
    return 0;  // <- here
}
