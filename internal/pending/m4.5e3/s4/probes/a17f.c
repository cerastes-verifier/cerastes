#include <cerastes.h>
#include <stddef.h>
struct two { int a[4]; int b[4]; };
CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }
CERASTES_PURE bool div_ok(int i, const int *a, int n) { return !(0 <= i && i < n) || 100 / a[i] >= 0; }
int g[4];
struct two gs;
int a17f(const int *q)
    CERASTES_REQUIRES(cerastes_reads_range(q, 4) && cerastes_forall(pos_at, q, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(q, 4) && r == 1)
    CERASTES_ENSURES(100 / q[0] >= 0) /* L11 formal twin */
{ (void)q; return 1; }
int a17m(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(pos_at, p->a, 4))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == 1)
    CERASTES_ENSURES(100 / p->a[0] >= 0) /* L16 member */
{ (void)p; return 1; }
int a17g(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(r, cerastes_reads(g) && r == 1)
    CERASTES_ENSURES(100 / g[0] >= 0) /* L21 global array twin */
{ return 1; }
int a17q(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(pos_at, p->a, 4))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_forall(div_ok, p->a, 4) && r == 1) /* L25 quantified: verifies (keep fact d) */
{ (void)p; return 1; }
int a17w(struct two *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_forall(pos_at, p->a, 4))
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_forall(div_ok, p->a, 4) && r == 1) // <- L29 div in pos (owns: no keep fact)
{ (void)p; return 1; }
int a17x(struct two *p)
    CERASTES_REQUIRES(cerastes_reads(p->b) && cerastes_owns(p->a) && cerastes_forall(pos_at, p->a, 4))
    CERASTES_ENSURES(r, cerastes_reads(p->b) && cerastes_owns(p->a) && cerastes_forall(div_ok, p->a, 4) && r == 1) // <- L33 div (b kept, a owned)
{ (void)p; return 1; }
int a17y(const struct two *p, const struct two *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && cerastes_forall(pos_at, p->a, 4))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && cerastes_forall(div_ok, q->a, 4) && r == 1) // <- L37 div (q is not p)
{ (void)p; (void)q; return 1; }
int a17z(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(pos_at, p->a, 4))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_forall(div_ok, p->b, 4) && r == 1) // <- L41 div (b is not a)
{ (void)p; return 1; }
int a17v(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(gs) && cerastes_reads(*p) && cerastes_forall(pos_at, gs.a, 4))
    CERASTES_ENSURES(r, cerastes_reads(gs) && cerastes_reads(*p) && cerastes_forall(div_ok, p->a, 4) && r == 1) // <- L45 div (p is not gs)
{ (void)p; return 1; }
int a17u(const struct two *p, int c)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(pos_at, p->a, 4))
    CERASTES_ENSURES(r, (c != 0 ? cerastes_reads(*p) : true) && cerastes_forall(div_ok, p->a, 4) && r == 1) // <- L49 (returned under a guard: no keep outside it; permission/div)
{ (void)p; (void)c; return 1; }
