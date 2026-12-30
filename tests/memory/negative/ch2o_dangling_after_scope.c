// expect: error lifetime @ L16
// mode: c23, c++20
// twin: tests/memory/ch2o_pointer_used_in_scope.c
// Pins: CH2O p.25 (2.5.1), undefined: the second test of `p` reads a dangling pointer (the thesis jumps back with a `goto`, which cerastes refuses: the block ends the lifetime here)
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): as internal/differential.md records
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int* p = NULL;
    {
        int j = 10;
        p = &j;
    }
    if (p)
    {
        return (*p);
    }
    return 0;
}
