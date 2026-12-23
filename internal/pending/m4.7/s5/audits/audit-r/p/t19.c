#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int g(unop *t, int x) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(cerastes_reads_range(t, 1))
{
  return t[0](x);
}
static int f(int x)
{
  unop t[1] = {f};
  return g(t, x);
}
int main(void) { return f(1); }
