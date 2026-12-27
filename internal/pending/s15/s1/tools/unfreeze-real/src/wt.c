// expect: verified
// mode: c23, c++20
// a `reads` invariant over a pointer on no automatic place (the parameter it came from is assigned), through which the body writes, in a function with a frozen local
#include <cerastes.h>

int f(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && 0 <= n && n < 10)
{
    const int k = 2;
    const int *x = &k;
    int *c = p;
    p = q;
    int i;
    CERASTES_INVARIANT(0 <= i && i <= n && cerastes_reads(*c))
    CERASTES_DECREASES(n - i)
    for (i = 0; i < n; i++)
    {
        *c = i;
    }
    return *x;
}
