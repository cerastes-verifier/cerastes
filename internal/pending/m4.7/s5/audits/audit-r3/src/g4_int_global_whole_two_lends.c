// probe g4
#include <cerastes.h>
static int gi[2] = {1, 2};
static int rdg(void)
    CERASTES_REQUIRES(cerastes_reads(gi))
    CERASTES_ENSURES(cerastes_reads(gi))
{
  return gi[0] != 0;
}
int main(void)
{
  int r = (rdg() == 1) == (rdg() == 2);
  CERASTES_CHECK(gi[1] == 2);
  return r;
}
