#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 7;
}

void f(int &x)
    CERASTES_REQUIRES(cerastes_owns(x))
    CERASTES_ENSURES(cerastes_owns(x))
{
  char c = "abc"[0];
  (void)c;
  set(&x);
}

int main()
{
  return 0;
}
