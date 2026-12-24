#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct s;
typedef int a_fn(struct s *o) CERASTES_REQUIRES(cerastes_live(o)) CERASTES_ENSURES(r, r >= 0);
typedef int b_fn(a_fn **t, struct s *o) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && r >= 0);
struct s { b_fn *cb; a_fn *ca; int k; };
static int bi(a_fn **t, struct s *o) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && r >= 0) { return 3; }
int use(struct s *o) CERASTES_REQUIRES(cerastes_owns(*o)) CERASTES_ENSURES(cerastes_owns(*o)) { a_fn *h[1] = {NULL}; o->cb = bi; int r = o->cb(h, o); CERASTES_CHECK(r >= 0); CERASTES_CHECK(r == 3); return r; }
