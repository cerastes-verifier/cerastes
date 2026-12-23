#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
static int inc(int x) { return x < 100 ? x + 1 : x; }
struct pt { pos_fn *t[2]; };
int rej(void)
{
  unop u = inc;
  struct pt a[2] = {{{u, NULL}}}; /* L10: a value of another K */
  return a[0].t[0](1) > 0;
}
