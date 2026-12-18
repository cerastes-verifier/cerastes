// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/lit_equal_literals.c
// Pins: two literals of equal bytes may share storage: CERASTES_CHECK(p != q) fails
// Pre-registered from record 0075 item 8 (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  const char *p = "abc";
  const char *q = "abc";
  CERASTES_CHECK(p != q);  // <- here
  return p[0] - q[0];
}
