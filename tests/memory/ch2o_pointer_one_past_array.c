// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: CH2O p.103's program made defined: `a + 10`, one past the end of `int a[10]`, may be formed (twin of `a + 15`)
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2), from internal/differential.md: verifies
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int a[10] = {0};
    (void)(a + 10);
    return 0;
}
