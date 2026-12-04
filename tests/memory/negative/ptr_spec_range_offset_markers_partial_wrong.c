// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_markers.c
// Pins: 0065 item 8 with record 0060 item 12 (S44 (h) filler_fail at an offset): the `must_init` filler leaves p[3] unwritten: it returns without initializing every element of [1, 4), which must_init promises: postcondition at the closing brace (the caller trusts the contract and is fine)
// Pre-registered from record 0065 item 8 and record 0060 item 12, before any run: one postcondition at the closing brace. UNSURE: the message names the first element not initialized (the zero form's text "returns without initializing ..."); one error, not one per element
#include <cerastes.h>

void fill3_at_one(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 3))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, 3) && p[1] == 1)
{
  p[1] = 1;
  p[2] = 2;
}  // <- here

int use_fill(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_UNINIT int a[4];
  fill3_at_one(a);
  return a[1] + (a[3] - a[3]);
}
