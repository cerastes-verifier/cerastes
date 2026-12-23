#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
struct s { unop cb; };
static unop *launder(const struct s *ps) CERASTES_ENSURES(r, r == &ps->cb)
{
  return &ps->cb; // `unop const *` as `unop *`
}
int main(void)
{
  struct s o = {inc};
  unop *w = launder(&o);
  *w = NULL;
  return o.cb(1); // null at run time
}
