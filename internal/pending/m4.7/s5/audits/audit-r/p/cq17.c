#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
static unop **launder(unop *const *pp) CERASTES_REQUIRES(cerastes_reads(*pp)) CERASTES_ENSURES(r, cerastes_reads(*pp) && cerastes_live(r))
{
  return pp; // C: warning #120 only; the const of `*pp` is gone
}
int main(void)
{
  unop *const cp = &c1; // a const object
  unop **w = launder(&cp);
  int hit = 0;
  if (w == &cp)
  {
    *w = &c2; // undefined: writes the const object `cp`; it runs, launder returns its argument
    hit = 1;
  }
  unop v = *cp;
  CERASTES_CHECK(hit == 0 || v == NULL); // holds only if the write to the const object took effect
  return hit == 1 && v != NULL;
}
