// LW extra class: a witnessed formal of struct P loads a pointer to struct Q; P and Q collide at member 1 (3 cells vs 2)
#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

struct P {
  struct Q *q;
  int a[3];
};

int both(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*p->q) && p->a[2] == 4 && p->q->a[1] == 5)
    CERASTES_ENSURES(r, cerastes_owns(*p) && p->q == cerastes_old(p->q) && cerastes_owns(*p->q) && r == 9)
{
  return p->a[2] + p->q->a[1];
}

int use(void)
    CERASTES_ENSURES(r, r == 9)
{
  struct Q t = {1, {2, 5}};
  struct P s = {&t, {0, 0, 4}};
  return both(&s);
}
