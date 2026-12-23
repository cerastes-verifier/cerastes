#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
struct pp { unop *q[2]; };
int rej(void)
{
  pos_fn *g = one;
  struct pp a[2] = {{{&g, NULL}}}; /* L10: a pointer to a cell of another K */
  return (*a[0].q[0])(1);
}
