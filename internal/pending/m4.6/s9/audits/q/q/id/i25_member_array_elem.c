#include <cerastes.h>
#include <stddef.h>

struct S { int a; int v[3]; };

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 7;
}

void f(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  char c = "abc"[0];
  (void)c;
  set(&s->v[1]);
  set(&s->a);
}

int main(void)
{
  return 0;
}
