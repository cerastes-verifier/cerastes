#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
static unop *const gcp = &c1;
static unop **where(void) CERASTES_REQUIRES(cerastes_owns(gcp)) CERASTES_ENSURES(r, cerastes_owns(*r))
{
  return &gcp; // `unop *const *` as `unop **`
}
int main(void)
{
  unop **w = where();
  *w = &c2; // undefined: writes the const object `gcp`
  return 0;
}
