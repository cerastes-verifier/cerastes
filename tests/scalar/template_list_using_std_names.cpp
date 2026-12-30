// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// Pins: record 0084 C9 (i): a using-directive for `std` does not find a template that is nested in a namespace of `std`, so that `duration < 10`, `range < n` and `view < n` over the program's own variables compare. The twin claims other values.
#include <cerastes.h>
#include <chrono>
#include <ranges>
#include <string>

using namespace std;

int of_a_duration(int duration, int n)
    CERASTES_ENSURES(r, r == (duration < 10 && n > 0 ? 1 : 0))
{
    if (duration < 10 && n > 0)
    {
        return 1;
    }
    return 0;
}

int of_a_range(int range, int view, int type, int n)
    CERASTES_ENSURES(r, r == (range < n && view < n && type < n && n > 0 ? 1 : 0))
{
    if (range < n && view < n && type < n && n > 0)
    {
        return 1;
    }
    return 0;
}
