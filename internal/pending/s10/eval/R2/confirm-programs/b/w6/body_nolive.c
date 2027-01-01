#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; };
static int *gp = NULL;
struct W getw(void)
    CERASTES_REQUIRES(cerastes_reads(gp))
    CERASTES_ENSURES(r, cerastes_reads(gp) && r.p == gp)
{
  struct W w = {gp};
  return w;
}
int main(void)
{
  return 0;
}
