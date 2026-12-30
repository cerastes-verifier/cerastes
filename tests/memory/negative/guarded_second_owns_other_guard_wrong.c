// expect: error permission @ L17
// expect: error permission @ L19
// expect: error permission @ L19
// expect: error permission @ L19
// expect: internal-note internal check: a pointer parameter points into its block @ L19
// mode: c23, c++20
// twin: tests/memory/guarded_second_owns_same_guard.c
// Pins: 0088 items 2a, 2c and 2e (E11): an `ensures` atom under another guard than its `requires` partner's: four
// `permission` errors (one in the contract's own method, three at the return) and an internal row of the body's method as a
// note. The body is empty: a use of `q` in it hides the internal row
// Pre-registered from table T-0 (internal/pending/m4.8/s1/t0-table.md: the program once on the base in both modes, the two
// alike), before any run of this file: one `permission` at the `ensures`, three at the closing brace, and one internal note there
#include <cerastes.h>

void f(int* p, int* q, int c)
    CERASTES_REQUIRES(cerastes_owns(*p) && (c == 0 || cerastes_owns(*q)))
    CERASTES_ENSURES(cerastes_owns(*p) && (c != 0 || cerastes_owns(*q)))
{
}
