// expect: error pointer-comparison @ L13
// mode: c23, c++20
// twin: tests/memory/ch2o_eq_two_objects.c
// Pins: CH2O p.32 (2.5.8), undefined: the same comparison through a function
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): as internal/differential.md records
#include <cerastes.h>
#include <stdlib.h>

int compare(int* p, int* q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
    return p == q;
}

int main(void)
{
    int x = 0;
    int y = 0;
    return compare(&x + 1, &y);
}
