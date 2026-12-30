// expect: error check @ L15
// expect: frontend-warning assign_where_compare_meant @ L13
// mode: c23, c++20
// twin: tests/memory/ch2o_cond_stores.c
// Pins: CH2O p.33 with a wrong claim: after the true arm `x` is 4, not the 3 that the condition wrote
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): one `check` error
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int x = 0;
    int y = ((x = 3) ? (x = 4) : (x = 5));
    CERASTES_CHECK(y == 4);
    CERASTES_CHECK(x == 3);
    return (x + y == 8) ? 0 : 1;
}
