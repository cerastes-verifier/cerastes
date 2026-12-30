// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: CH2O p.101 (6.3.1), defined: `s1.a == s2.b`, neither pointer one past the end of its array (locals in the place of the thesis's globals, and pointer locals: a comparison of two arrays is rejected in C++)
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
    struct S s1 = {{0}, {0}};
    struct S s2 = {{0}, {0}};
    int* x = s1.a;
    int* y = s2.b;
    int e = x == y;
    CERASTES_CHECK(e == 0);
    return e;
}
