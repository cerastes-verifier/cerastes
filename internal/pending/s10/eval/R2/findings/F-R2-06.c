// H06 (counsel 1): a structure from a callee without a body, its leaf equal to a global pointer, passed on beside free
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; };
static int *gp = NULL;
struct W getw(void)
    CERASTES_REQUIRES(cerastes_reads(gp))
    CERASTES_ENSURES(r, cerastes_reads(gp) && r.p == gp);
int use(struct W w, int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  gp = p;
  int r = use(getw(), (free(p), 0));
  gp = NULL;
  return r;
}
