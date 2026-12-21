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
  char c = "abc"[0];
  (void)c;
  switch (c0) {
    int *r = p;
  case 1:
    set(r);
    break;
  default:
    break;
  }
}

int main(void)
{
  return 0;
}
