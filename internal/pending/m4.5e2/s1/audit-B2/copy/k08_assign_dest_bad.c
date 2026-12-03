// audit B2 item 2 probe k08_assign_dest (WRONG TWIN, r == 5): a whole-structure copy (array member) whose source is formed by arithmetic under another wrapper
#include <cerastes.h>
#include <stddef.h>
struct Q { int a[2]; int k; };
struct O { struct Q in; int z; };
int f(int c)
    CERASTES_ENSURES(r, r == 5)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v + 1;
  struct Q t = v[2];
  t = *(c ? p - 1 : &v[0]);
  return t.a[1];
}
