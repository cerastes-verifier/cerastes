#include <cerastes.h>
#include <stddef.h>

void swap(int *a, int *b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b))
{
  int t = *a;
  *a = *b;
  *b = t;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  char c = "abc"[0];
  (void)c;
  swap(p, p);
}

int main(void)
{
  return 0;
}
