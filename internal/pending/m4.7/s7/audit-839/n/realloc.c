#include <cerastes.h>
static int g = 0;
static int cell = 5;
int* realloc(int* p, unsigned long n)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == 1)
{
  g = 1;
  (void)n;
  return p;
}
int main(void)
{
  g = 0;
  int* q = realloc(nullptr, 4UL);
  (void)q;
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}
