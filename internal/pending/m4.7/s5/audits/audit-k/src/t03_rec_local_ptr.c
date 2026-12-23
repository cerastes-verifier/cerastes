// probe t03_rec_local_ptr
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int rec(int x);
static unop const rtab[2] = {rec, inc};
static int run(unop const *t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  if (t[i] != NULL) { return t[i](x); }
  return x;
}
int ext(unop const *t, int n)
    CERASTES_REQUIRES(cerastes_reads_range(t, n))
    CERASTES_ENSURES(cerastes_reads_range(t, n));
int ext1(unop const *c)
    CERASTES_REQUIRES(cerastes_reads(*c))
    CERASTES_ENSURES(cerastes_reads(*c));
static int rec(int x) { unop const *p = rtab; (void)run; return p[0] != NULL ? p[0](x) : 0; }
int main(void) { (void)ext; (void)ext1; return rec(1); }
