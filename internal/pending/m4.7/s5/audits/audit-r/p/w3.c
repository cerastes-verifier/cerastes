#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void (*hook)(void);
int reset_and_use(int mode, hook h) CERASTES_REQUIRES(h != NULL)
{
  static unop tab[2];
  if (mode == 0)
  {
    tab[0] = NULL;
    return 0;
  }
  tab[0] = inc;
  h(); // another unit's function may call reset_and_use(0, ..)
  return tab[0](1); // wrong
}
int main(void) { return 0; }
