// expect: error permission @ L25
// expect: error permission @ L25
// expect: internal-note internal check: Silicon's own check of the postcondition of `ok2` @ L22
// mode: c23, c++20
// twin: tests/memory/pass_through_tied.c
// Pins: 0088 items 2a, 2c and 2e (E12, question 2342): a pass-through without its tie. The two `permission` errors are
// the known cost of a lent share, whose way out, the tie `*pp == cerastes_old(*pp)`, is on the Memory page (twin); the
// internal row (Silicon's own check of the postcondition of `ok2`) fails beside them and is a note
// Pre-registered from table T-0 (internal/pending/m4.8/s1/t0-table.md: the program once on the base in both modes, the two
// alike), before any run of this file: two `permission` at the closing brace of `ok2` and one internal note at its `ensures`
#include <cerastes.h>

void f2(int** pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(**pp))
{
    (void)pp;
}

void ok2(int** pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(**pp))
{
    f2(pp);
}
