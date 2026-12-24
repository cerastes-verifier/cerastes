#include <cerastes.h>
static int g = 0;
extern "C" int* realloc(int* p, unsigned long n)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && g == 1 && r == nullptr)
{
  g = 1;
  (void)n;
  return nullptr;
}
int main()
{
  g = 0;
  int* q = realloc(nullptr, 4UL);
  CERASTES_CHECK(g == 1);
  CERASTES_CHECK(q == nullptr);
  return g == 1 && q == nullptr ? 0 : 1;
}
