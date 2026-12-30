// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 2e (E23), its repaired twin: the `ensures` gives the `reads_range` back with the quantified fact, which
// the `requires` states
// Pre-registered before any run (M4.8 session 1, test-mutator-H-2): verifies
#include <cerastes.h>

CERASTES_PURE bool from1(int i, const int* a, int n)
{
    return !(1 <= i && i < n) || a[i] > 0;
}

int g2(const int* q)
    CERASTES_REQUIRES(cerastes_reads_range(q, 4) && cerastes_forall(from1, q, 4))
    CERASTES_ENSURES(r, r == 1 && cerastes_reads_range(q, 4) && cerastes_forall(from1, q, 4))
{
    (void)q;
    return 1;
}
