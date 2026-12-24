#include <cerastes.h>
static int g = 0;
#ifdef __cplusplus
extern "C"
#endif
static int fegetround(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && g == 1 && r == 7)
{
  g = 1;
  return 7;
}
int main(void)
{
  g = 0;
  (void)fegetround();
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}
