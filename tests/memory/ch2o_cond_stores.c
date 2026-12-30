// expect: verified
// expect: native-ok
// expect: frontend-warning assign_where_compare_meant @ L13
// mode: c23, c++20
// Pins: CH2O p.33 (2.5.9), defined: a sequence point stands after the condition of `?:`, so the two writes of `x` are ordered
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): verifies
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int x = 0;
    int y = ((x = 3) ? (x = 4) : (x = 5));
    CERASTES_CHECK(y == 4);
    CERASTES_CHECK(x == 4);
    return (x + y == 8) ? 0 : 1;
}
