// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 3, rule B: stores through pointers to different members of one structure type leave each other: p->a[i] keeps p->n, p->n keeps p->a[1], p->in.x keeps q->in.y
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a[4];
  int n;
};

struct T {
  int x;
  int y;
};

struct U {
  struct T in;
  int k;
};

void array_keeps_scalar(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->n == 7)
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == 7)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->a[i] = i;
    i = i + 1;
  }
}

void scalar_keeps_array(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->a[1] == 7)
    CERASTES_ENSURES(cerastes_owns(*p) && p->a[1] == 7)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->n = i;
    i = i + 1;
  }
}

void inner_member(struct U *p, struct U *q)
    CERASTES_REQUIRES(cerastes_owns(p->in.x) && cerastes_owns(q->in.y) && q->in.y == 7)
    CERASTES_ENSURES(cerastes_owns(p->in.x) && cerastes_owns(q->in.y) && q->in.y == 7)
{
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->in.x = i;
    i = i + 1;
  }
}
