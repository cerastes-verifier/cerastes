#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
static unop **launder(unop *const *pp) CERASTES_REQUIRES(cerastes_reads(*pp)) CERASTES_ENSURES(r, cerastes_reads(*r))
{
  return pp;
}
static int use(unop *const cp) CERASTES_REQUIRES(cerastes_reads(*cp)) CERASTES_ENSURES(cerastes_reads(*cp))
{
  unop **w = launder(&cp);
  return *w != NULL;
}
int main(void) { return use(&c1); }
