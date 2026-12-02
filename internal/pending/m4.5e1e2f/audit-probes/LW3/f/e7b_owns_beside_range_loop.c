// LW3 item 1(e): owns(*p) over P (a[3]) beside owns_range(q, 2) over Q (a[2]); P, Q collide at member 1; a read across them and a loop over q's range whose invariant names both
// LW3 second version: the values stated
#include <cerastes.h>

struct P {
  int n;
  int a[3];
};

struct Q {
  int n;
  int a[2];
};

int f(struct P *p, struct Q *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns_range(q, 2) && p->a[2] == q[1].a[1] && q[1].a[1] == 4 && q[0].n == 1 && q[1].n == 1)
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns_range(q, 2) && r == 6)
{
  int s = p->a[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && s == 4 + i && p->a[2] == 4 && q[0].n == 1 && q[1].n == 1)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    s = s + q[i].n;
    i++;
  }
  return s;
}

int main(void)
{
  struct P sp = {0, {0, 0, 4}};
  struct Q vq[2] = {{1, {2, 3}}, {1, {5, 4}}};
  int x = f(&sp, vq);
  return x - 6;
}
