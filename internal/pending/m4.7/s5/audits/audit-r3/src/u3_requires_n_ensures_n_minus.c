// probe u3_requires_n_ensures_n_minus.c
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[2] = {inc, dec};
static int part(unop const *t, int n)
    CERASTES_REQUIRES(n >= 1 && cerastes_reads_range(t, n))
    CERASTES_ENSURES(cerastes_reads_range(t, n - 1))
{
  return t[0] != NULL;
}
int main(void)
{
  unop a[2] = {inc, dec};
  int r = part(a, 2);
  return r;
}
