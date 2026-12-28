#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; };
struct V { struct T *t; int k; int n; struct V *w; };
struct T gt;
struct T gv[3];
CERASTES_PURE bool x_pos(int i, const struct T *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }

int g_guard(const struct T *p, int n, const struct V *v)
    CERASTES_REQUIRES(cerastes_reads(*v) && (v->w == NULL || cerastes_reads(*v->w)) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int g_guardc(const struct T *p, int n, struct T *q, int f)
    CERASTES_REQUIRES((f == 0 || cerastes_reads(*q)) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int g_guard3(const struct T *p, int n, const struct V *v, struct T *q)
    CERASTES_REQUIRES(cerastes_reads(*v) && (v->k > 0 || v->t != NULL || cerastes_reads(*q)) && ((v->n != 1 && v->k == 2) || cerastes_owns(*v->t)) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int g_guard2(const struct T *p, int n, int m)
    CERASTES_REQUIRES((n <= 0 && m <= 0) || cerastes_reads_range(p, n))
    CERASTES_REQUIRES(n > 0 && m > 0 && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int g_load(const struct T *p, int n, struct V *v)
    CERASTES_REQUIRES(cerastes_reads(*v) && v->t != NULL && cerastes_reads(*v->t) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int g_load2(const struct T *p, int n, struct T **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && *pp != NULL && cerastes_reads(**pp) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int g_load3(const struct T *p, int n, struct V *v)
    CERASTES_REQUIRES(cerastes_owns(*v) && v->w != NULL && cerastes_owns(*v->w) && v->w->t != NULL && cerastes_owns(*v->w->t) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, cerastes_owns(*v) && cerastes_owns(*v->w) && cerastes_owns(*v->w->t) && cerastes_reads_range(p, n) && cerastes_forall(x_pos, p, n) && r == 1) { return 1; }
int g_off(const struct T *p, int n, int m)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(p + 1, n - 1) && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int g_elem(const struct T *p, int n)
    CERASTES_REQUIRES(cerastes_reads(p[1]) && cerastes_forall(x_pos, p, 3))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int g_glob(const struct T *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_owns(gt) && cerastes_owns(gv) && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_owns(gt) && cerastes_owns(gv) && cerastes_forall(x_pos, p, n) && 0 < r)
{ (void)n; gt.y = 1; return p[0].x; }
int g_glob2(const struct T *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_reads(gt.x) && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, 0 < r) { (void)n; return 1; }
