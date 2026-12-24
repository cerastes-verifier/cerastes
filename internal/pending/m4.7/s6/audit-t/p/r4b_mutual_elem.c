#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct e;
typedef int a_fn(struct e *t, int n);
typedef int b_fn(a_fn **t, struct e *u) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && cerastes_live(u)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
struct e { b_fn *f; };
typedef int g_fn(struct e *t) CERASTES_REQUIRES(cerastes_reads_range(t, 2)) CERASTES_ENSURES(cerastes_reads_range(t, 2));
typedef int h_fn(g_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
static int bimpl(a_fn **t, struct e *u) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && cerastes_live(u)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
static h_fn *gp; void keep(h_fn *p) { gp = p; }
static int bimpl(a_fn **t, struct e *u) { g_fn *h[1] = {NULL}; h_fn *p = gp; if (p != NULL) { return p(h); } return 0; }
int use(void) { struct e u = {bimpl}; a_fn *h[1] = {NULL}; return u.f(h, &u); }
