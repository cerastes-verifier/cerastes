// expect: error lifetime @ L22
// mode: c23, c++20
// twin: tests/memory/ch2o_pointer_compared_before_free.c
// Pins: CH2O p.30 (2.5.7) and p.102, undefined: `p` is indeterminate after `free`, so `p == q` reads it
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): as internal/differential.md records
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int* p = (int*)malloc(sizeof(int));
    if (p == NULL)
    {
        return 0;
    }
    free(p);
    int* q = (int*)malloc(sizeof(int));
    if (q == NULL)
    {
        return 0;
    }
    if (p == q)
    {
        *q = 10;
        *p = 14;
    }
    free(q);
    return 0;
}
