#include <cerastes.h>
#include <stddef.h>

struct S {
  int a;
  int v[3];
};

void clr(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->a = 0;
}

void f(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  char c = "abc"[0];
  (void)c;
  clr(s);
}

int main(void)
{
  return 0;
}
