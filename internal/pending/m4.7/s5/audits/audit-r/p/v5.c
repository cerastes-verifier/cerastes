#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
struct ops { int n; unop tab[2]; };
int main(void)
{
  struct ops o = {0, {inc, dec}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2)
  {
    o.tab[i] = NULL;
    i++;
  }
  return o.tab[0](1); // wrong
}
