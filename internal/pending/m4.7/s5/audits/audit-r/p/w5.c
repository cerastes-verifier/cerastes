#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
void fire(void) CERASTES_ENSURES(true);
int reset_and_use(int mode)
{
  static unop m[2][2];
  if (mode == 0)
  {
    m[1][1] = NULL;
    return 0;
  }
  m[1][1] = inc;
  fire();
  return m[1][1](1); // wrong
}
int main(void) { return reset_and_use(1); }
