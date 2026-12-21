#include <cerastes.h>
#include <stddef.h>

void keep(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  (void)p;
}

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  char c = "abc"[0];
  (void)c;
  int *r = p;
  keep(p);
  set(r);
}

int main(void)
{
  return 0;
}
