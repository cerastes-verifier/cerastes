#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int f(int x)
{
  static unop const tab[2] = {f, NULL};
  return tab[x == 0](x);
}
int main(void) { return f(1); }
