// audit B2 item 2 probe k16_cond_member (WRONG TWIN, r == 5): a whole-structure copy (array member) whose source is formed by arithmetic under another wrapper
#include <cerastes.h>
#include <stddef.h>
struct Q { int a[2]; int k; };
struct O { struct Q in; int z; };
int f(int c)
    CERASTES_ENSURES(r, r == 5)
{
  struct O w[2] = {{{{1, 2}, 3}, 4}, {{{5, 6}, 7}, 8}};
  struct O *o = w + 1;
  struct Q t = (c ? o - 1 : &w[0])->in;
  return t.a[1];
}
