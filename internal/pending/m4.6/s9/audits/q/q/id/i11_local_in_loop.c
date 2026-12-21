#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 7;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  char c = "abc"[0];
  (void)c;
  CERASTES_INVARIANT(0 <= k && k <= 2 && cerastes_owns(*p))
  for (int k = 0; k < 2; k++)
  {
    int *r = p;
    set(r);
  }
}

int main(void)
{
  return 0;
}
