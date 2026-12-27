// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2 and the plan's acceptance: a `const` scalar and a `const` array are frozen, a loop reads the array (its permission invariants state the const share), a `reads_range` callee and a `reads` callee are lent them, and the values are kept across the loop
// Pre-registered from record 0078 item 2 and the planning's spikes/cl_frozen.vpr (Part L), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
    return *p;
}

int sum(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n));

int f(void)
    CERASTES_ENSURES(r, r >= 7)
{
    const int k = 7;
    const int *q = &k;
    const int a[3] = {1, 2, 3};
    int s = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 3 * i)
    CERASTES_DECREASES(3 - i)
    for (; i < 3; i++)
    {
        s += a[i];
    }
    CERASTES_CHECK(a[1] == 2 && a[2] == 3 && k == 7);
    (void)sum(a, 3);
    return get(q) + s;
}
