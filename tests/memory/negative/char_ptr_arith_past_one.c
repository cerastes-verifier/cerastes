// expect: error out-of-bounds @ L13
// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/char_ptr_arith.c
// Pins: 0065 item 3 (tests/memory/negative/ptr_arith_deref_add_one_past.c): *(p + n) is p[n]: the address one past the range is formed (the positive's e = p + n), reading it fails the bound row and the read permission at the same line
// Pre-registered from record 0075 item 1 (Part A), before any run: out-of-bounds at the marked line and permission at the marked line
#include <cerastes.h>
#include <stddef.h>
int past(char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  return *(p + n);  // <- here
}
