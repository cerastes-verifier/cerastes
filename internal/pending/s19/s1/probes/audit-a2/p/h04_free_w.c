#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct triple { int m0; int m1; int m2; };
static const struct triple A = {1, 2, 3};
void watch(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p));
int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
{
  int v = A.m0;
  watch(p);
  return v;
}
int main(void)
{
  struct triple *t = (struct triple *)malloc(sizeof(struct triple));
  if (t == NULL) { return 1; }
  t->m0 = 1; t->m1 = 2; t->m2 = 3;
  int r = holder(t);
  free(t);
  return 0 * r;
}
