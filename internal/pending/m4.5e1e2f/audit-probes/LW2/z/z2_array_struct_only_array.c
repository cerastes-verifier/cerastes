// LW2 item 2 (fix 2 for false refusals): z1 with an array member in T (only a local ARRAY of T)
#include <cerastes.h>

struct T {
  int n;
  int a[2];
};

int fr(struct T *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[1].a[1] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == 4)
{
  return p[1].a[1];
}

int fo(struct T *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->a[1] == 4)
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == 4)
{
  return p->a[1];
}

int main(void)
{
  struct T va[2] = {{1, {2, 3}}, {3, {5, 4}}};
  struct T vb[2] = {{1, {2, 3}}, {3, {5, 4}}};
  int a = fr(va);
  int b = fo(&vb[1]);
  return a + b - 8;
}
