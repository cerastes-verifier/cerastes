// expect: error pointer-comparison @ L21
// mode: c23, c++20
// twin: tests/memory/ch2o_member_eq_two_structs.c
// Pins: CH2O p.101, undefined: `s1.a == s2.b + 3`, the one-past pointer of another object against a pointer
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): as internal/differential.md records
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
    int e = x == y + 3;
    return e;
}
