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
  struct triple lo = {4, 5, 6};
  int r = holder(&lo);
  return r - 1;
}
