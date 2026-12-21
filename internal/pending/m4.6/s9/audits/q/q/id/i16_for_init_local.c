#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 7;
}

void f(int *p, int c0)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  char c = "abc"[0];
  (void)c; int cc = c0;
  CERASTES_INVARIANT(cerastes_owns(*p))
  for (int *r = p; cc != 0; cc = 0)
  {
    set(r);
  }
}

int main(void)
{
  return 0;
}
