#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct ent { int k; unop cb; };
CERASTES_PURE bool all_cb(int i, struct ent *e, int n) { return !(0 <= i && i < n) || e[i].cb != NULL; }
static int run(struct ent *e, int n) CERASTES_REQUIRES(n > 1 && cerastes_reads_range(e, n) && cerastes_forall(all_cb, e, n)) CERASTES_ENSURES(cerastes_reads_range(e, n))
{
  return e[1].cb(1);
}
int main(void)
{
  struct ent a[2] = {{1, NULL}, {2, NULL}};
  a[0].cb = inc;
  return run(a, 2); // wrong: a[1].cb is null
}
