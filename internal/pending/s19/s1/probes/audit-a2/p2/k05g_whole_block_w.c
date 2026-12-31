#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
int *pick(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void watchi(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));
void f(struct S *p, int *y)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_live(y))
{
  int *r = pick(y);
  *r = 1;
}
int main(void)
{
  struct big *b = (struct big *)malloc(sizeof(struct big));
  if (b == NULL) { return 1; }
  b->s.a = 1; b->s.b = 2; b->y = 3;
  f(&b->s, &b->y);
  free(b);
  return 0;
}
