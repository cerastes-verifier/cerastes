// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: CH2O (Krebbers, thesis, 2015) p.31 (2.5.8) and p.102, defined: `p < a + 4` runs over one array. The measure counts `i` (a difference of pointers in a `decreases` is M8)
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2), from internal/differential.md: verifies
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
        *p = 1;
        p += 1;
        i += 1;
    }
    return i - 4;
}
