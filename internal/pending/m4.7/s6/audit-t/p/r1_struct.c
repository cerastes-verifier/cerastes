#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct s { unop_fn *tab[2]; int n; };
typedef void vs_fn(struct s **o) CERASTES_REQUIRES(cerastes_reads(*o)) ;
typedef void vt_fn(struct s *o, unop_fn **t) CERASTES_REQUIRES(cerastes_reads(*o)) CERASTES_ENSURES(cerastes_reads(*o));
static vt_fn *gp; void keep(vt_fn *p) { gp = p; }
int again(int x) { struct s o = {{again, inc}, 1}; vt_fn *v = gp; if (v != NULL) { v(&o, NULL); } return x; }
