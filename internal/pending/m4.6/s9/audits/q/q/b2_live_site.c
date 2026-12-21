#include <cerastes.h>
#include <stddef.h>

int same(const int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r == 0)
{
  (void)p;
  return 0;
}

int f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  char c = "abc"[0];
  (void)c;
  return same(p);
}

int main(void)
{
  return 0;
}
