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
  int **pp = &p;
  (void)pp;
  set(p);
}

int main(void)
{
  return 0;
}
