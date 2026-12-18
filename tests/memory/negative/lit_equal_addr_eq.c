// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/lit_equal_literals.c
// Pins: two literals of equal bytes may or may not share storage (C23 6.4.5p7): CERASTES_CHECK(p == q) fails. Settled by record 0075 item 10 (a) (one block per occurrence, not per byte content): two occurrences are two unconstrained blocks, so neither p == q nor p != q is provable (lit_equal_addr_ne.c is the other half); the first run on frozen/c1 confirmed it: both fail
// Pre-registered from record 0075 item 8 (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  const char *p = "abc";
  const char *q = "abc";
  CERASTES_CHECK(p == q);  // <- here
  return p[0] - q[0];
}
