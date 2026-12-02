// LW extra class: the body of a function on struct P loads p->q (a pointer to struct Q); P and Q collide at member 1
#include <cerastes.h>
#include <stddef.h>

struct Q {
  int n;
  int a[2];
};

struct P {
  struct Q *q;
  int a[3];
};

int peek(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->a[1] == 7)
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == 7)
{
  struct Q *q = p->q;
  (void)q;
  return p->a[1];
}

int use(void)
    CERASTES_ENSURES(r, r == 7)
{
  struct Q t = {1, {2, 5}};
  struct P s = {&t, {0, 7, 4}};
  return peek(&s);
}
