// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/loop_keep_member_steps.c
// Pins: record 0085 item 3 B: a FALSE ALARM that stays: a matrix's row step is not compared, so a store to p->m[i][1] loses p->n
#include <cerastes.h>
#include <stddef.h>

struct M {
  int m[2][2];
  int n;
};

void f(struct M *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->n = 7;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    p->m[i][1] = i;
    i = i + 1;
  }
  CERASTES_CHECK(p->n == 7);  // <- here
}
