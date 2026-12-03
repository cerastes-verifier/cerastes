// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 item 8 (S52 (a)): a read at `p[0]`, just BELOW the range based at `p + 1`: with the room stated by the constant offset 1 (`offset_of(p) >= 0`) the bound row holds and only the permission row fails: ONE permission at the read (a read just outside an offset range draws two rows unless the test states room)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one permission at the read UNSURE: one error: if the bound row also fails the first run shows an `out-of-bounds` at the same line; question 160 then adds that row
#include <cerastes.h>

int below(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n))
{
  (void)n;
  return p[0];  // <- here
}
