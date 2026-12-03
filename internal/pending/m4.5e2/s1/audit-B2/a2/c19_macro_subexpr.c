#include <cerastes.h>
struct Q { int a[2]; int k; };
#define BACK(p) ((p) - 1)
int f(void)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v + 1;
  struct Q t = *BACK(p);
  return t.a[1];
}
