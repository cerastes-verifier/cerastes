// probe i6
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
static const int tab[2] = {1, 2};
static int rd(const int *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != 0;
}
static int holder(int i) CERASTES_REQUIRES(0 <= i && i < 2)
{
  return tab[i] != 0;
}
int main(void)
{
  int a = rd(tab);
  int b = rd(tab);
  int c = holder(1);
  return a == b && b == c;
}
