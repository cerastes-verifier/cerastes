// H36: the same with global pointers: the callee's live(gp), live(ge) name no argument at all
#include <cerastes.h>
#include <stdlib.h>
static int *gp = NULL;
static int *ge = NULL;
int ordered(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && cerastes_reads(ge) && cerastes_live(gp) && cerastes_live(ge) && gp <= ge)
    CERASTES_ENSURES(r, cerastes_reads(gp) && cerastes_reads(ge) && cerastes_live(gp) && cerastes_live(ge) && 0 <= r && r <= 1)
{
  return gp < ge;
}
int main(void)
{
  int a[2] = {0, 0};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  gp = p;
  ge = p + 1;
  a[ordered()] = (free(p), 7);
  gp = NULL;
  ge = NULL;
  return a[0] + a[1] - 7;
}
