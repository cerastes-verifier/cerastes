// expect: error permission @ L19
// expect: error postcondition @ L22
// expect: internal-note internal check: Silicon's own check of the postcondition of `g2` @ L19
// mode: c23, c++20
// twin: tests/memory/forall_ensures_on_range.c
// Pins: 0088 items 2a, 2c and 2e (E23): a quantified `ensures` that no atom holds, beside a `reads_range` in the
// `requires`: the user's `permission` and `postcondition`, and Silicon's own check of the postcondition as a note
// Pre-registered from table T-0 (internal/pending/m4.8/s1/t0-table.md: the program once on the base in both modes, the two
// alike), before any run of this file: `permission` at the `ensures`, `postcondition` at the `return`, one internal note at the `ensures`
#include <cerastes.h>

CERASTES_PURE bool from1(int i, const int* a, int n)
{
    return !(1 <= i && i < n) || a[i] > 0;
}

int g2(const int* q)
    CERASTES_REQUIRES(cerastes_reads_range(q, 4))
    CERASTES_ENSURES(r, r == 1 && cerastes_forall(from1, q, 4))
{
    (void)q;
    return 1;
}
