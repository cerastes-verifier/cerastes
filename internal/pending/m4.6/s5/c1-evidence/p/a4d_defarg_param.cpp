#include <cerastes.h>
int same(const char *a, const char *b)
    CERASTES_REQUIRES(a == b)
    CERASTES_ENSURES(r, r == 1)
{
  (void)a;
  (void)b;
  return 1;
}
const char *g(const char *p = "abc")
    CERASTES_ENSURES(r, r == p);
int f()
{
  return same(g(), g());
}
