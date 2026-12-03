// audit B2 item 2 control: round A2 c20 (a copy through a pointer local r = p - 1): accepted, lint-refused expected
#include <cerastes.h>
struct Q { int a[2]; int k; };
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v + 1;
  struct Q *r = p - 1;
  struct Q t = *r;
  return t.a[1];
}
