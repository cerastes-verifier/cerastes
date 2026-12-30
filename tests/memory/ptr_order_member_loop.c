// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1c: a loop invariant's positive ordering says 'one array' beside a check with C's order of two members; a negated ordering in an invariant has C's order
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: verifies
#include <cerastes.h>
struct S {
  int x;
  int y;
};

void walk(void)
{
  struct S s = {1, 2};
  int *p = &s.x;
  int *q = &s.y;
  int a[3] = {1, 2, 3};
  int *w = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a <= w && w <= a + 3 && w - a == i)
  CERASTES_INVARIANT(!(q < p))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    CERASTES_CHECK(p < q);
    w = w + 1;
    i += 1;
  }
  (void)!p;
  (void)!q;
}
