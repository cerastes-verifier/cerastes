// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 2e (E10), its repaired twin: the range that the loop writes is owned, not read, beside a second range
// Pre-registered before any run (M4.8 session 1, test-mutator-H-2): verifies
#include <cerastes.h>

void f(int* p, int n, int* q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_reads_range(q, m) && n > 0 && m > 0)
{
    (void)n;
    (void)q;
    (void)m;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_DECREASES(1 - i) while (i < 1) {
        p[0] = 1;
        i = i + 1;
    }
}
