#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[3] = {inc, NULL, inc};
int main(void)
{
  unop p = *table; // element 0 by another tree
  unop q = 0[table];
  unop r = table[0U];
  unop s = table[(0)];
  unop t = table[1 - 1];
  return p == q && r == s && s == t;
}
