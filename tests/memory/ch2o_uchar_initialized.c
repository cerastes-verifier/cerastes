// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: CH2O p.34's program made defined: the `unsigned char` is given a value before it is read (twin of the indeterminate one)
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2), from internal/differential.md: verifies
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    unsigned char i = 1;
    (void)&i;
    int r = i + 0;
    CERASTES_CHECK(r == 1);
    return r - 1;
}
