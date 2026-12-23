#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
typedef int pos2_fn(int i, int x) CERASTES_REQUIRES(0 <= i && i < 2) CERASTES_ENSURES(r, r > 0);
static unop const table[2] = {inc, NULL};
static int apply(int i, int x) CERASTES_REQUIRES(0 <= i && i < 2)
{
  if (table[i] != NULL) { return table[i](x); }
  return x;
}
int main(void)
{
  pos2_fn *b = apply; // wrong: apply does not give r > 0
  return b(1, 5);
}
