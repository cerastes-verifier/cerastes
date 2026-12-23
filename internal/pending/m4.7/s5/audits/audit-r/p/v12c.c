#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
typedef int (*binop)(int, int);
static unop const table[2] = {inc, NULL};
static int apply(int i, int x) CERASTES_REQUIRES(0 <= i && i < 2)
{
  if (table[i] != NULL) { return table[i](x); }
  return x;
}
int main(void)
{
  binop b = apply;
  int r = b(1, 5);
  unop u = table[0];
  int s = u(r);
  CERASTES_CHECK(0); // vacuity
  return s;
}
