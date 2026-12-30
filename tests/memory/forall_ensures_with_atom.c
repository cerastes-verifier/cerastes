// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 2e (E23), its repaired twin: the cells that the quantifier reads are held by a `reads_range` in the
// `requires` and the `ensures`, and the `requires` states the quantified fact
// Pre-registered before any run (M4.8 session 1, test-mutator-H-2): verifies
#include <cerastes.h>

CERASTES_PURE bool pos_at(int i, const int* a, int n)
{
    return !(0 <= i && i < n) || a[i] > 0;
}

int x4(const int* q)
    CERASTES_REQUIRES(cerastes_reads_range(q, 4) && cerastes_forall(pos_at, q, 4))
    CERASTES_ENSURES(r, r == 1 && cerastes_reads_range(q, 4) && cerastes_forall(pos_at, q, 4))
{
    (void)q;
    return 1;
}
