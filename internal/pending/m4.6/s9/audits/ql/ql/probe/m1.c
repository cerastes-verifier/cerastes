#include <cerastes.h>
#include <stddef.h>

int g;

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  char d = "abc"[0];
  (void)d;
  g = 1;
  set(p);
}

int main(void)
{
  return 0;
}
