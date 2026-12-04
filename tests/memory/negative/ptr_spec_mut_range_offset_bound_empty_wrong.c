// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: record 0067 item 10: closes the S55 survivor groups "conjunct-dropped, assert-dropped, bound-widened of the bounds row" of an offset range at a call site (doc range_offset_error.c's row 125): the caller lends ZERO elements at the end of an array to a callee that reads from element 1: `a + 4` plus 1 is past the end, so the bounds row fails ALONE (the permission rows of an empty range hold), and dropping or weakening it verifies
// Pre-registered from record 0067 item 10, before any run: one error at the call, in both modes (the category is the bounds row's: the map names it `permission`, like doc/modules/ROOT/examples/memory/range_offset_error.c's)
#include <cerastes.h>

void take(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))
{
  (void)p;
  (void)n;
}

void lend_nothing_past_the_end(void)
{
  int a[4] = {0, 1, 2, 3};
  take(a + 4, 0);  // <- here
}
