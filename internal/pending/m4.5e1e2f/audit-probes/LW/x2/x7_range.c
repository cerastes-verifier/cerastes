// LW extra class: a range over struct P (pointer to struct Q, int[3] at member 1) whose contract loads p[0].q; struct Q has int[2] at member 1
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
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[1].a[2] == 4 && p[0].q == NULL)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == 4)
{
  return p[1].a[2];
}

int use(void)
    CERASTES_ENSURES(r, r == 4)
{
  struct Q t = {1, {2, 5}};
  struct P v[2] = {{NULL, {0, 0, 0}}, {&t, {0, 0, 4}}};
  return peek(v);
}
