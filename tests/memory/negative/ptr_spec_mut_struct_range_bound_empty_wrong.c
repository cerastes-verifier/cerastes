// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/ptr_spec_offset_struct.c
// Pins: record 0067 item 10: closes the S55 survivor group "conjunct-dropped of the bounds row of an offset range of structures at a call site" (ptr_spec_offset_struct_range_short_wrong.c's row 315): the caller lends ZERO structures at the end of an array to a callee that wants a range from element 1: `a + 4` plus 1 is past the end, so the bounds row fails ALONE (the permission rows of an empty range hold), and dropping its last conjunct verifies
// Pre-registered from record 0067 item 10, before any run: one error at the call in both modes (the category is the bounds row's, `permission`, as in ptr_spec_mut_range_offset_bound_empty_wrong.c)
#include <cerastes.h>

struct P {
  int x;
  int y;
};

void touch(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(&p[1], n))
    CERASTES_ENSURES(cerastes_owns_range(&p[1], n))
{
  (void)p;
  (void)n;
}

void lend_nothing_past_the_end(void)
{
  struct P a[4] = {{0, 0}, {1, 1}, {2, 2}, {3, 3}};
  touch(a + 4, 0);  // <- here
}
