#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct ops { unop tab[2]; };
void fire(void) CERASTES_ENSURES(true);
int reset_and_use(int mode)
{
  static struct ops o;
  if (mode == 0)
  {
    o.tab[1] = NULL;
    return 0;
  }
  o.tab[1] = inc;
  fire();
  return o.tab[1](1); // wrong
}
int main(void) { return reset_and_use(1); }
