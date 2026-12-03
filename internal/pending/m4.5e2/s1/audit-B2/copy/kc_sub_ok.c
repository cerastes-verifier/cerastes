// audit B2 item 2 control: a whole-structure copy from p[-1] (a Subscript source): built, lint clean expected
#include <cerastes.h>
#include <stddef.h>
struct Q { int a[2]; int k; };
int f(int c)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v + 1;
  struct Q t = p[-1];
  return t.a[1];
}
