// LW3 item 1(e): f(p, q) calls g(p, q); g needs owns(*p) over P (a[3]) and owns_range(q, 2) over Q (a[2]); P, Q collide at member 1
// LW3 second version: the value stated
#include <cerastes.h>

struct P {
  int n;
  int a[3];
};

struct Q {
  int n;
  int a[2];
};

int g(struct P *p, struct Q *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns_range(q, 2) && p->a[2] == q[1].a[1] && q[1].a[1] == 4)
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns_range(q, 2) && r == 4)
{
  return p->a[2];
}

int f(struct P *p, struct Q *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns_range(q, 2) && p->a[2] == 4 && q[1].a[1] == 4)
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns_range(q, 2) && r == 4)
{
  return g(p, q);
}

int main(void)
{
  struct P sp = {0, {0, 0, 4}};
  struct Q vq[2] = {{1, {2, 3}}, {1, {5, 4}}};
  int x = f(&sp, vq);
  return x - 4;
}
