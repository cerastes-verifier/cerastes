#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; };
static int *gp = NULL;
int *getp(void)
    CERASTES_REQUIRES(cerastes_reads(gp))
    CERASTES_ENSURES(r, cerastes_reads(gp) && r == gp);
int use(int *w, int k)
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
  int r = use(getp(), (free(p), 0));
  gp = NULL;
  return r;
}
