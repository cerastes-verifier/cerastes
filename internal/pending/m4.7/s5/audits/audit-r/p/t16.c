#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int f(int x)
{
  static unop tab[2];
  if (tab[0] == NULL) { tab[0] = f; return x; }
  return tab[0](x);
}
int main(void) { return f(1); }
