// expect: error pointer-comparison @ L13
// mode: c23, c++20
// twin: tests/memory/ch2o_eq_two_objects.c
// Pins: CH2O p.31 (2.5.8) and p.101, undefined: `==` with a one-past pointer of another object
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): as internal/differential.md records
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int x = 0;
    int y = 0;
    if (&x + 1 == &y)
    {
        return 1;
    }
    return 0;
}
