#include <stddef.h>
#include <cerastes.h>
struct S { int *p; int n; };
static const struct S s = {0, 1};
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return s.p == 0 ? 1 : 0;
}
