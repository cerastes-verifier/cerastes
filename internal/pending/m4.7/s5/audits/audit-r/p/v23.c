#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, NULL};
static unop pick(int i) CERASTES_REQUIRES(0 <= i && i < 2) CERASTES_ENSURES(r, r == table[i]) { return table[i]; }
int main(void)
{
  unop p = pick(0);
  CERASTES_CHECK(p == inc);
  return p(1);
}
