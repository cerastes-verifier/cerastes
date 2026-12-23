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
  return tab[0](1); // wrong once the function escapes through the table below
}
typedef int (*modefn)(int, int);
static modefn const reg[1] = {reset_and_use};
int main(void) { return reg[0](1, 0); }
