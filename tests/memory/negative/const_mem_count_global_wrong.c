// expect: error check @ L19
// expect: error postcondition @ L23
// expect: error check @ L27
// expect: error permission @ L29
// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/const_mem_count_global.c
// Pins: twin: over a global with a `const` member as the count: a count past the clause's, a negative element written, `check(false)`, the count not held, the count plus one (record 0078 item 10 and record 0082 item 8)
// From S15's Audit K: its program e1w.c, run there on b6ab059196; its calls that lend the global are writes here (a gap of the lint, internal/notes/m4.8.md, lint_gcall.c) and its `main` is a function with a `requires` (auditor-report-k.md)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct s { const int n; int items[4]; };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
struct s g = {3, {1, 2, 3, -4}};
void wg_1(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g))
{ g.items[0] = 7; CERASTES_CHECK(cerastes_forall(nonneg, g.items, 4)); } // WRONG a
void wg_2(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n)) // WRONG b
{ g.items[2] = -1; }
void wg_3(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g))
{ g.items[0] = 7; CERASTES_CHECK(false); } // WRONG c
void wg_4(void)
    CERASTES_REQUIRES(cerastes_owns(g.items) && cerastes_forall(nonneg, g.items, g.n)) // WRONG d
    CERASTES_ENSURES(cerastes_owns(g.items))
{ g.items[0] = 1; }
void wg_5(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g))
{ CERASTES_CHECK(cerastes_forall(nonneg, g.items, g.n + 1)); } // WRONG e
