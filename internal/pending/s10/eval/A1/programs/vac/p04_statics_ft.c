// H30 vacuity probe (gen.py): ft
#include <cerastes.h>
#include <stdlib.h>
int f(int k)
    CERASTES_REQUIRES(0 <= k && k < 3)
{
  static int sa[3] = {1, 2, 3};
  static int *sp = NULL;
  static int cnt = 0;
  CERASTES_CHECK(1 == 0);
  int *q = &sa[k];
  sp = q;
  cnt = (cnt < 100 && cnt >= 0) ? cnt + 1 : 0;
  return (q >= sa) + (sp == q);
}
int main(void)
{
  int r = f(0);
  int r2 = f(2);
  r = (r > 0) + (r2 > 0);
  CERASTES_CHECK(1 == 1);
  return r > 100;
}
