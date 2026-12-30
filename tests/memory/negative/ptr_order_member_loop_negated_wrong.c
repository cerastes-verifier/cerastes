// expect: error invariant-entry @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_loop.c
// Pins: 0088 item 1c: a negated ordering in an invariant has C's order (it verified before Part P)
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one invariant-entry error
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
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(!(p < q))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i += 1;
  }
  (void)!p;
  (void)!q;
}
