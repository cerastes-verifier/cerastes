// H29: `!=` of two addresses in the ensures of a function with a body: identity in the model, false in C (the two addresses are equal)
#include <cerastes.h>
struct S { int x; int y; };
int differ(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(r, cerastes_owns(*s) && r == (&s->x + 1 != &s->y))
{
  return 1;
}
int main(void)
{
  struct S s = {1, 2};
  return differ(&s) - 1;
}
