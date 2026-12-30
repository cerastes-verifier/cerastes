// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: CH2O p.101, defined: `s1.a <= s1.b`, two members of one structure, which C orders as declared (record 0088 item 1b; until M4.8 reported `pointer-comparison`). Pointer locals: a comparison of two arrays is rejected in C++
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
    int* x = s1.a;
    int* y = s1.b;
    int e = x <= y;
    CERASTES_CHECK(e == 1);
    return !e;
}
