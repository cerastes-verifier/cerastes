#include <cerastes.h>
extern "C" long labs(long x)
    CERASTES_ENSURES(r, r == 6)
{
  return 6;
}
int main(void)
{
  long v = labs(-3L);
  CERASTES_CHECK(v == 6);
  return v == 6 ? 0 : 1;
}
