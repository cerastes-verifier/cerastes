// audit B2 item 2 probe k15_paren_member: a whole-structure copy (array member) whose source is formed by arithmetic under another wrapper
#include <cerastes.h>
#include <stddef.h>
struct Q { int a[2]; int k; };
struct O { struct Q in; int z; };
#define BACKO(o) ((o) - 1)
int f(int c)
    CERASTES_ENSURES(r, r == 2)
{
  struct O w[2] = {{{{1, 2}, 3}, 4}, {{{5, 6}, 7}, 8}};
  struct O *o = w + 1;
  struct Q t = BACKO(o)->in;
  return t.a[1];
}
