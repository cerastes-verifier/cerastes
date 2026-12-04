// expect: error leak @ L29
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_block.c
// Pins: 0065 items 8 and 9 beside 0047 items 5 and 7 (the owned result of a function that also holds a range at an offset): the caller receives the block `mk` returns and neither frees it nor hands it back, so it leaks at the closing brace (heap_owning_caller_leak.c is the zero-offset form: "leak at the caller's closing brace"); the range at the offset comes back to the caller's array and is not the leak
// Pre-registered from record 0047 items 5 and 7 and record 0065 items 8 and 9, before any run (the audited build exits 3 on `mk`'s clauses, a fix is being built): one leak at the closing brace of `use_mk_leak`. UNSURE: nothing beyond the row's line
#include <cerastes.h>
#include <stdlib.h>

int *mk(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && cerastes_owns_block(r))
{
  int *m = (int *)malloc(sizeof(int));
  (void)p;
  (void)n;
  if (m == NULL) {
    abort();
  }
  *m = 0;
  return m;
}

int use_mk_leak(void)
{
  int a[4] = {1, 2, 3, 4};
  int *m = mk(a, 3);
  (void)m;
  return a[0];
}  // <- here
