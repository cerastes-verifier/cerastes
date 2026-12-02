// LW shape B: x4's types; a struct P *p formal under owns(*p) in a function whose contract COMPARES p->q without dereferencing it (requires p->q == NULL, ensures p->q == old(p->q)); the body reads p->a[1]; main calls it on a local P whose q is NULL; a struct Q local makes the two types collide at member 1
#include <stddef.h>
#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

struct P {
  struct Q *q;
  int a[3];
};

int peek(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL && p->a[1] == 7)
    CERASTES_ENSURES(r, cerastes_owns(*p) && p->q == cerastes_old(p->q) && p->a[1] == 7 && r == 7)
{
  return p->a[1];
}

int main(void)
{
  struct Q t = {1, {2, 5}};
  struct P v = {NULL, {0, 7, 4}};
  int r = peek(&v);
  CERASTES_CHECK(r == 7 && t.a[1] == 5);
  return (r - 7) + (t.a[1] - 5);
}
