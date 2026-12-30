// expect: error invariant-entry @ L19
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_do_once.c
// Pins: record 0088 item 1c: a negated ordering in a do-once invariant has C's order, so it is false for members in their declared order
// Pre-registered from record 0088 items 1c and 1d, before any run of the file (M4.8 session 1, test-mutator-H-3): one invariant-entry error at the invariant
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int once(void)
{
  struct S s = {1, 2};
  int *p = &s.x;
  int *q = &s.y;
  int n = 0;
  CERASTES_INVARIANT(!(p < q))  // <- here
  do {
    n += 1;
  } while (0);
  (void)!p;
  (void)!q;
  return n;
}
