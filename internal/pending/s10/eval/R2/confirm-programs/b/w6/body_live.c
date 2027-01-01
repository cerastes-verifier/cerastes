#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; };
static int *gp = NULL;
struct W getw(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && cerastes_live(gp))
    CERASTES_ENSURES(r, cerastes_reads(gp) && cerastes_live(gp) && r.p == gp)
{
  struct W w = {gp};
  return w;
}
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
