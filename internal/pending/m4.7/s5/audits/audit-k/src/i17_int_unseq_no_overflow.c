// probe i17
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
  return (rd(tab) == 1) == ((rd(tab) == 2) == (holder(1) == 3));
}
