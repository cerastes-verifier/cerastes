// LW2 item 2 (fix 2 for false refusals): a cell-only structure T that is never a scalar local (only a local ARRAY of T: alloc_arr_struct_T, no alloc_struct_T), a range function and an owns function on T *
#include <cerastes.h>

struct T {
  int x;
  int y;
};

int fr(struct T *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[1].y == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == 4)
{
  return p[1].y;
}

int fo(struct T *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->y == 4)
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == 4)
{
  return p->y;
}

int main(void)
{
  struct T va[2] = {{1, 2}, {3, 4}};
  struct T vb[2] = {{1, 2}, {3, 4}};
  int a = fr(va);
  int b = fo(&vb[1]);
  return a + b - 8;
}
