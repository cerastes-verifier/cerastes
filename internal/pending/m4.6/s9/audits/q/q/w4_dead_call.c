#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

void f(int *p, int c)
    CERASTES_REQUIRES(c == 0 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  char ch = "abc"[0];
  (void)ch;
  if (c) {
    set(p);
  }
}

int main(void)
{
  return 0;
}
