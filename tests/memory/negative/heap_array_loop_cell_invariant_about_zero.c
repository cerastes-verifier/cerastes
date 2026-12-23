// expect: error invariant-entry @ L20
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_cell_callee_read.c
// Pins: 0065 item 19, "Amended by S11" (19a): as the twin but the invariant says `*r == 0`, false about the cell and true about 0, the value a read chain yields when none of its arms is on; a pointer a declared function hands back (`ensures(r, cerastes_owns(*r) && *r == 1)`), so `f` holds no block token for it: `invariant-entry` at the clause, one error
// Shown (c23, on the Viper the Part A binary emits for this file; the shape is the lint-owner's probe, report 3): with `!tk` turned into `tk` in the value arms, Silicon verifies it; unmodified it reports this one error
// Pre-registered from lint-owner report 3 (item 1) and its probe arm-twin2/twin2.c, before any run of this file
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int *cell(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 1);

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *r = cell();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*r == 0)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return r == NULL ? -1 : 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
