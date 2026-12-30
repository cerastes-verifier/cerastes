// expect: error permission @ L19
// expect: error postcondition @ L21
// expect: internal-note internal check: Silicon's own check of the postcondition of `x4` @ L19
// mode: c23, c++20
// twin: tests/memory/forall_ensures_with_atom.c
// Pins: 0088 items 2a, 2c and 2e (E23): a quantified `ensures` that no atom holds, in a function without a `requires`:
// the user's `permission` (in the contract's own method) and `postcondition`, and Silicon's own check of the
// postcondition, which fails beside them in the body's method, as a note
// Pre-registered from table T-0 (internal/pending/m4.8/s1/t0-table.md: the program once on the base in both modes, the two
// alike), before any run of this file: `permission` at the `ensures`, `postcondition` at the `return`, one internal note at the `ensures`
#include <cerastes.h>

CERASTES_PURE bool pos_at(int i, const int* a, int n)
{
    return !(0 <= i && i < n) || a[i] > 0;
}

int x4(const int* q)
    CERASTES_ENSURES(r, r == 1 && cerastes_forall(pos_at, q, 4))
{
    return 1;
}
