// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/lit_overlap.c
// Pins: p = "abc", q = "bc": CERASTES_CHECK(p + 1 == q) fails (s61_b_overlap_eq_fail)
// Pre-registered from record 0075 item 8 (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int pq(void)
{
  const char *p = "abc";
  const char *q = "bc";
  CERASTES_CHECK(p + 1 == q);  // <- here
  return p[1] + q[0];
}
