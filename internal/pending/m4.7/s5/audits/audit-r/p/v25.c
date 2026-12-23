#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, NULL};
unop ext_pick(int i) CERASTES_REQUIRES(0 <= i && i < 2) CERASTES_ENSURES(r, r == table[i]);
int main(void)
{
  unop p = ext_pick(0);
  return p(1);
}
