// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/lit_overlap.c
// Pins: vacuity of the shares under an overlap (s61_b_overlap_vacuity_fail): CERASTES_CHECK(false) after the two reads fails
// Pre-registered from record 0075 items 8 and 9 (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int pq(void)
{
  const char *p = "abc";
  const char *q = "bc";
  int s = p[1] + q[0];
  (void)s;
  CERASTES_CHECK(false);  // <- here
  return s;
}
