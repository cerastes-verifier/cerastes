#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
typedef int (*unop)(int);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
struct ops { unop tab[2]; };
static struct ops mk(int k) { struct ops o = {{zero, NULL}}; if (k > 0) { o.tab[1] = zero; } return o; }
int main(void)
{
  struct ops a = mk(0);
  return a.tab[1](1); // wrong: null
}
