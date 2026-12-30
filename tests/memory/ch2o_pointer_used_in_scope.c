// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: CH2O p.25's program made defined: `p` is read while `j` lives (twin of the dangling program)
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2), from internal/differential.md: verifies
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int* p = NULL;
    {
        int j = 10;
        p = &j;
        if (p)
        {
            return (*p);
        }
    }
    return 0;
}
