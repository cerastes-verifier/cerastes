#include <cerastes.h>
#include <stddef.h>
struct B { int n; int buf[4]; };
int push(int *slot, int *n)
    CERASTES_REQUIRES(cerastes_owns(*slot) && cerastes_owns(*n) && 0 <= *n && *n < 4)
    CERASTES_ENSURES(r, cerastes_owns(*slot) && cerastes_owns(*n) && *slot == 1 && *n == cerastes_old(*n) + 1 && r == 1)
{
  *slot = 1;
  *n = *n + 1;
  return 1;
}
int use(struct B *b)
    CERASTES_REQUIRES(cerastes_owns(*b) && b->n == 0 && b->buf[0] == 0)
    CERASTES_ENSURES(r, cerastes_owns(*b) && r == 10)
{
  return 10 * (b->n < 4 ? push(&b->buf[b->n], &b->n) : 0) + b->buf[0];
}
int main(void)
{
  struct B b = {0, {0, 0, 0, 0}};
  int v = use(&b);
  CERASTES_CHECK(v == 10);
  return v - 10;
}
