// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/ch2o_end_of_array_loop.c
// Pins: CH2O p.31's loop with a wrong claim: in the last round `p` is `a + 3`, so `p < a + 3` does not hold
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): one `check` error
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int a[4] = {0, 1, 2, 3};
    int* p = a;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 4 && p == a + i)
    CERASTES_DECREASES(4 - i)
    while (p < a + 4)
    {
        CERASTES_CHECK(p < a + 3);
        *p = 1;
        p += 1;
        i += 1;
    }
    return i - 4;
}
