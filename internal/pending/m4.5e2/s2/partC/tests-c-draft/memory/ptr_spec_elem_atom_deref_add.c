// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 9: the spellings `owns(*(p + 1))` and `reads(*(p + 1))` (the dereference of an offset pointer) are the element atom at offset 1; the reads atom of a `const` pointee; the element read `p[1]` in the same clause
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies
#include <cerastes.h>

void put(int *p, int v)
    CERASTES_REQUIRES(cerastes_owns(*(p + 1)))
    CERASTES_ENSURES(cerastes_owns(*(p + 1)) && p[1] == v)
{
  p[1] = v;
}

int peek(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*(p + 1)))
    CERASTES_ENSURES(r, cerastes_reads(*(p + 1)) && r == p[1])
{
  return p[1];
}

int use(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n) && r == 4)
{
  (void)n;
  put(q, 4);
  return peek(q);
}
