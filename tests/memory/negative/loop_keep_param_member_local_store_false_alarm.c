// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/loop_keep_param_member_local_store.c
// Pins: record 0085 "Not built" (question 2261): a FALSE ALARM: p->k is held through a pointer and the loop writes a local's s.n of another structure type, so p->k is lost
#include <cerastes.h>
#include <stddef.h>

struct T {
  int k;
};

struct S {
  int n;
};

int f(struct T *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->k = 7;
  struct S s = {0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    i = i + 1;
  }
  CERASTES_CHECK(p->k == 7);  // <- here
  return s.n * 0;
}
