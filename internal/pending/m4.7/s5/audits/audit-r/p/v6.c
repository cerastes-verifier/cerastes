#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
int main(void)
{
  unop m[2][2] = {{inc, inc}, {inc, inc}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2)
  {
    m[i][1] = NULL;
    i++;
  }
  return m[1][1](1); // wrong
}
