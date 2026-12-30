// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: CH2O p.102 (6.3.2), defined: `(s.a + 3) - s.a` within one array member (a pointer local: the folded form is refused)
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2), from internal/differential.md: verifies
#include <cerastes.h>
#include <stdlib.h>

struct S
{
    int a[3];
    int b[3];
};

int main(void)
{
    struct S s = {{0}, {0}};
    int* x = s.a;
    int d = (int)((x + 3) - x);
    CERASTES_CHECK(d == 3);
    return d - 3;
}
