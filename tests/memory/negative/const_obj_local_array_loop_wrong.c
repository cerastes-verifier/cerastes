// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/const_obj_local_array_loop.c
// Pins: a loop over a frozen array keeps its values: a wrong one claimed after the loop fails
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

int f(void)
{
    const int a[3] = {1, 2, 3};
    int s = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 3 * i)
    CERASTES_DECREASES(3 - i)
    for (; i < 3; i++)
    {
        s += a[i];
    }
    CERASTES_CHECK(a[1] == 3);  // <- here
    return s;
}
