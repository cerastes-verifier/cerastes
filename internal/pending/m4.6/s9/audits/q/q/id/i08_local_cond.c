#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 7;
}

void f(int *p, int *q, int c0)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q))
{
  char c = "abc"[0]; int cc = c0;
  (void)c;
  int *r = cc ? p : q;
  set(r);
}

int main(void)
{
  return 0;
}
