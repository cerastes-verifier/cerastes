#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct s { unop_fn **slot; int n; };
typedef void vs_fn(struct s *o) CERASTES_REQUIRES(cerastes_reads(*o) && cerastes_reads(*o->slot)) CERASTES_ENSURES(cerastes_reads(*o) && cerastes_reads(*o->slot));
static vs_fn *gp; void keep(vs_fn *p) { gp = p; }
int again(int x) { unop_fn *h = again; struct s o = {&h, 1}; vs_fn *v = gp; if (v != NULL) { v(&o); } return x; }
