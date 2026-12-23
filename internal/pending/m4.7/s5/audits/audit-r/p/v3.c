#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
struct ops { int n; unop tab[2]; };
void reset(struct ops *o) CERASTES_REQUIRES(cerastes_owns(*o)) CERASTES_ENSURES(cerastes_owns(*o));
int main(void)
{
  struct ops o = {0, {inc, dec}};
  reset(&o);
  return o.tab[1](1); // wrong
}
