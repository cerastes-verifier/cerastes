#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[3] = {inc, dec, inc};
static int sum(int x)
{
  int i = 0;
  int s = x;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    s = table[i](s);
    CERASTES_CHECK(0); // vacuity
    i++;
  }
  return s;
}
int main(void) { return sum(1); }
