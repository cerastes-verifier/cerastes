#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
char *g2(char *p, int i, int j)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && 0 <= i && i <= 2 && 0 <= j && j <= 2)
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == p + i && r == &p[j]);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char z[2] = {0, 0}; char *t = g2(z, 0, 1);
  return 1;
}
