// expect: rejected cerastes-unsequenced_modification @ L12
// mode: c23, c++20
// twin: tests/memory/ch2o_cond_stores.c
// Pins: CH2O p.32 (2.5.9), undefined: `x` is modified twice between sequence points
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): rejected `unsequenced_modification`
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int x = 0;
    int y = (x = 3) + (x = 4);
    return x + y;
}
