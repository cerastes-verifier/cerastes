#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
void fire(void) CERASTES_ENSURES(true);
static int reset_and_use(int mode, int pad)
{
  static unop tab[2];
  (void)pad;
  if (mode == 0)
  {
    tab[0] = NULL;
    return 0;
  }
  tab[0] = inc;
  fire();
  return tab[0](1);
}
int main(void) { return reset_and_use(1, 0); }
