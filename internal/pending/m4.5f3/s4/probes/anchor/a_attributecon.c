#include <cerastes.h>
static int g = 3;
__attribute__((constructor)) static_assert(1, "cerastes lemma"); [[cerastes::ghost(void lem(int n) CERASTES_ENSURES(n <= 2147483647) { })]];
void init(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g = 5;
}
int main(void)
    CERASTES_ENSURES(r, r == 0)
{
  CERASTES_GHOST(lem(g));
  CERASTES_CHECK(g == 3);
  return g - 3;
}
