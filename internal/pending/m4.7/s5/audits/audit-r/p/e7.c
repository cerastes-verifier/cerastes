#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
typedef int (*unop)(int);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
struct ops { unop tab[2]; };
int main(void)
{
  struct ops a = {{zero, zero}};
  struct ops b;
  b = a;
  b.tab[1] = NULL;
  a = b;
  return a.tab[1](1); // wrong: null
}
