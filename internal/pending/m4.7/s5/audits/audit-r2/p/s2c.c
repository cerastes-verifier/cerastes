#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
static int inc(int x) { return x < 100 ? x + 1 : x; }
static unop const ct[2] = {inc, NULL};
struct pt { pos_fn *t[2]; };
int rej(void)
{
  struct pt a[2] = {{{ct[0], NULL}}}; /* L10: a folded element of another K */
  int r = a[0].t[0](1);
  CERASTES_CHECK(r > 0);
  return r;
}
