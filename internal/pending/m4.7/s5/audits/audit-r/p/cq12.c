#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
static int use(unop *const *pp) CERASTES_REQUIRES(cerastes_reads(*pp)) CERASTES_ENSURES(cerastes_reads(*pp))
{
  return *pp != NULL;
}
int main(void)
{
  unop *const cp = &c1;
  return use(&cp);
}
