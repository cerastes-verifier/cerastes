// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: CH2O p.30's program made defined: `p == q` is asked while both blocks live (twin of the freed pointer)
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2), from internal/differential.md: verifies
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int* p = (int*)malloc(sizeof(int));
    if (p == NULL)
    {
        return 0;
    }
    int* q = (int*)malloc(sizeof(int));
    if (q == NULL)
    {
        free(p);
        return 0;
    }
    if (p == q)
    {
        *q = 10;
        *p = 14;
    }
    free(p);
    free(q);
    return 0;
}
