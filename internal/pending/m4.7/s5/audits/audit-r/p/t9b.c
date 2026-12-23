#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct tab { unop f[2]; };
typedef void visit_fn(const struct tab *s) CERASTES_REQUIRES(cerastes_reads(*s)) CERASTES_ENSURES(cerastes_reads(*s));
static int handler(int x);
static void drive(visit_fn *v) CERASTES_REQUIRES(v != NULL)
{
  struct tab o = {{handler, NULL}};
  v(&o);
}
static void nop(const struct tab *s) CERASTES_REQUIRES(cerastes_reads(*s)) CERASTES_ENSURES(cerastes_reads(*s)) { (void)s; }
static int handler(int x)
{
  drive(nop);
  return x;
}
int main(void) { return handler(1); }
