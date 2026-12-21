#include <cerastes.h>
#include <stddef.h>

struct S { int a; int b; };

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 7;
}

int f(struct S s)
{
  char c = "abc"[0];
  (void)c;
  set(&s.a);
  return s.a;
}

int main(void)
{
  return 0;
}
