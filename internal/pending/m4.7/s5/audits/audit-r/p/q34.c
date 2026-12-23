#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
CERASTES_PURE bool all_set(int i, unop *t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
struct ops { int n; unop tab[2]; };
static int run(struct ops *o) CERASTES_REQUIRES(cerastes_reads(*o) && cerastes_forall(all_set, o->tab, 2)) CERASTES_ENSURES(cerastes_reads(*o))
{
  return o->tab[1](1);
}
int main(void)
{
  struct ops o = {0, {inc, NULL}};
  return run(&o); // wrong: tab[1] is null
}
