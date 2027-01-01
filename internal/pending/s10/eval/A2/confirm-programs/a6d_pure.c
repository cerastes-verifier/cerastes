#include <cerastes.h>
#include <stdlib.h>
struct node { int v; struct node *next; };
CERASTES_PREDICATE bool cell(struct node *c) { return cerastes_owns_block(c); }
CERASTES_PURE int cell_v(struct node *c) CERASTES_REQUIRES(cell(c)) { return cerastes_unfolding(cell(c), c->v); }
CERASTES_PURE int val(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) { return *p; }
CERASTES_PURE int first(const int *p, int n) CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(p, n)) { return n > 0 ? p[0] : 7; }
void p1(int *p, int z)
CERASTES_REQUIRES(cerastes_owns(*p))
CERASTES_ENSURES(cerastes_owns(*p) && (val(p) == cerastes_old(*p) || 1 / z == 0)) // BAD 1
{ }
void p2(int *p, int *q, int z)
CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && (val(p) != val(q) || 1 / z == 0)) // BAD 2
{ }
void p3(int *p, int n, int z)
CERASTES_REQUIRES(n > 0 && cerastes_owns_range(p, n))
CERASTES_ENSURES(cerastes_owns_range(p, n) && (first(p, n) == cerastes_old(p[0]) || 1 / z == 0)) // BAD 3
{ }
void p4(const int *p, int n, int z)
CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(p, n) && (first(p, n) == 7 || n > 1 || 1 / z == 0)) // BAD 4
{ }
void p5(struct node *c, int z)
CERASTES_REQUIRES(cell(c))
CERASTES_ENSURES(cell(c) && (cell_v(c) == cerastes_old_value(cell_v(c)) || 1 / z == 0)) // BAD 5
{ }
void p6(struct node *c, struct node *d, int z)
CERASTES_REQUIRES(cell(c) && cell(d) && (cell_v(c) == cell_v(d) || 1 / z == 0)) // BAD 6
{ }
void ok(const int *p, int z)
CERASTES_REQUIRES(cerastes_reads(*p))
CERASTES_ENSURES(cerastes_reads(*p) && (val(p) == cerastes_old(*p) || 1 / z == 0))
{ }
