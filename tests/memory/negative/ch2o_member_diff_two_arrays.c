// expect: error pointer-comparison @ L20
// mode: c23, c++20
// twin: tests/memory/ch2o_member_diff_one_array.c
// Pins: CH2O p.102, undefined: `s.a - s.b` subtracts pointers into two array objects (pointer locals: the folded form is refused)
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
    struct S s = {{0}, {0}};
    int* x = s.a;
    int* y = s.b;
    return (int)(x - y);
}
