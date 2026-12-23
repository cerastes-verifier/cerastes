#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct tab { unop f[2]; };
typedef void visit_fn(const struct tab *s) CERASTES_REQUIRES(cerastes_reads(*s)) CERASTES_ENSURES(cerastes_reads(*s));
visit_fn *gv;
static int handler(int x) CERASTES_REQUIRES(cerastes_reads(gv)) CERASTES_ENSURES(cerastes_reads(gv))
{
  struct tab o = {{NULL, NULL}};
  o.f[0] = handler;
  if (gv != NULL) { gv(&o); }
  return x;
}
int main(void) { return 0; }
