#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct s;
typedef int b_live(struct s *o);
struct s;
typedef int a_fn(struct s *o);
typedef int b_fn(a_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
struct s { b_fn **slot; };
typedef int c_fn(struct s *o) CERASTES_REQUIRES(cerastes_reads(*o) && cerastes_reads(*o->slot)) CERASTES_ENSURES(cerastes_reads(*o) && cerastes_reads(*o->slot));
typedef int d_fn(c_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
static d_fn *gp;
void keep(d_fn *p) { gp = p; }
static int bimpl(a_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1))
{ c_fn *h[1] = {NULL}; d_fn *p = gp; if (p != NULL) { return p(h); } return 0; }
int use(void) { a_fn *h[1] = {NULL}; b_fn *p = bimpl; return p(h); }
