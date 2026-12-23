#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
struct h { unop *const p; };
static struct h go = {&c1};
static unop **launder(struct h *ph) CERASTES_REQUIRES(cerastes_owns(*ph)) CERASTES_ENSURES(r, cerastes_owns(*r))
{
  return &ph->p; // `unop *const *` as `unop **`
}
int main(void)
{
  unop **w = launder(&go);
  *w = &c2; // undefined: writes the const member `go.p`
  return 0;
}
