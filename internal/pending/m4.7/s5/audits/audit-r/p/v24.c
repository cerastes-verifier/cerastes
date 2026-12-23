#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, NULL};
int main(void)
{
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && table[1] != NULL) // wrong: the folded element is null
  CERASTES_DECREASES(2 - i)
  while (i < 2)
  {
    i++;
  }
  return s;
}
