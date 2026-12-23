#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
static unop **launder(unop *const *pp)
{
  return pp;
}
static void redirect(unop *const *pp) CERASTES_REQUIRES(cerastes_owns(*pp)) CERASTES_ENSURES(cerastes_owns(*pp))
{
  unop **w = launder(pp);
  *w = &c2; // undefined when `*pp` is a const object
}
int main(void)
{
  unop *const cp = &c1;
  redirect(&cp);
  return (*cp)(1);
}
