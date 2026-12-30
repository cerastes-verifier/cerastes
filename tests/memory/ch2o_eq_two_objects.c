// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: CH2O p.31 and p.32's programs made defined: two pointers to two objects, neither one past the end, compare unequal (twin of the one-past comparisons). `compare` asks that both point at a value: with `cerastes_live` alone either may be one past the end, and the comparison is reported there (first written so, and corrected after a run on the base)
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2), from internal/differential.md: verifies
#include <cerastes.h>
#include <stdlib.h>

int compare(int* p, int* q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(*q))
{
    return p == q;
}

int main(void)
{
    int x = 0;
    int y = 0;
    if (&x == &y)
    {
        return 1;
    }
    return compare(&x, &y);
}
